#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"

#include <string.h>
extern char str_empty;
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/Units/vfs/txt_text_ids.h"
extern pos14_7f4c00 gm_GameTime;

/* Out-parameter block of the einbrecher search helper at 0x55be70. */
typedef struct {
	void* obj;    /* +0x00 */
	float radius; /* +0x04 */
	void* owner;  /* +0x08 */
	void* found;  /* +0x0c */
} SEARCH;

int io_FormatTextBuffer(void*, int, ...);
void he_MessageBoxQuickjump(unsigned int, int, char*, int, int, int, int, int, char*);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void ch_StartMovement(int, int, int, int, int, char*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_SendSellObjekt(int, int, int, int, unsigned char, int);
char* cm_GetCommandResult(int);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
void cm_BeginPacketFieldDelta(char*, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
BUILDING_RECORD* gm_SetupEntityQuery(char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_IsEntityAtBuilding(char*, char*);
int he_DetectNearbyPatrolAction(int*);
int gm_TryRecordCrime(int, int, int, int, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
void gm_AddTime(void*, int, int, int);
int gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_GetScaledEntitySkill(char*, int);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
int gm_EvalEntityInventoryValue(char*, int*);
int gm_GetBuildingTechEffect(char*, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_RandomMod(int);
double gm_RandomFloat01(void);
int __ftol(void);
int sprintf(char*, const char*, ...);
void he_FreeAction(char*);
char* he_fn_Handlung(void);
int he_HasNoActiveAction0x62(char*);
float gm_GetSeasonPrice(int id, unsigned char a);
int gm_GetMsgField(char*, char*);

#if defined(REBREW_GOLDDETL)
#define EINBRUCH_EMPTY_LOOT_TEXT (((int) txt_TextEntries + 0x67b0))
#define EINBRUCH_TIME_SLICE gm_GameTimeSliceDword
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x561cc0: loads at 0x561d7e..0x561f3b and 0x5627c6..0x562878 */
#define EINBRUCH_EMPTY_LOOT_TEXT (((int) txt_TextEntries + 0x67b0))
#define EINBRUCH_TIME_SLICE (gm_GameTimeSliceDword)
#else
#define EINBRUCH_EMPTY_LOOT_TEXT (((int) txt_TextEntries + 0x67b0))
#define EINBRUCH_TIME_SLICE (gm_GameTimeSliceDword)
#endif

/* The 14-byte message block published by the server at EINBRUCH_TIME_HEAD. */
#define MSG_COPY(dst)                                                                                                  \
	do {                                                                                                               \
		char* _msg = (dst);                                                                                            \
		*(int*) _msg = *(int*) &gm_GameTime;                                                                           \
		*(int*) (_msg + 4) = *(int*) &gm_GameTimeHour;                                                                 \
		*(int*) (_msg + 8) = EINBRUCH_TIME_SLICE;                                                                      \
		*(unsigned short*) (_msg + 12) = *(unsigned short*) &gm_GameTimeTailWord;                                      \
	} while (0)

/* Finds a record other than the entity whose 0xac field matches the entity's,
 * flags that entity, then copies the current selection into it. */
void he_StartEinbruch(char* action)
{
	pos14_7f4c00* clockPtr;
	char* cur;

	cur = (char*) he_StartHandlungSearch(1, 0, 0x3f);
	if (cur != 0) {
		do {
			if (cur != action && ((HE_ACTION_RECORD*) cur)->f_ac.s32 == *(int*) (action + 0xac)) {
				break;
			}
			cur = (char*) he_fn_Handlung();
		} while (cur != 0);
		if (cur != 0) {
			*(int*) (action + 0x70) = -1;
		}
	}
	clockPtr = (pos14_7f4c00*) (action + 0x52);
	*clockPtr = gm_GameTime;
	gm_AddTime(clockPtr, 0, 0, 1);
}

/* Advances the active message of the player object through its states. */
/* ADDRESS: GOLDTL 0x00569ff0 */
/* ADDRESS: GOLDDETL 0x00550030 */
/* ADDRESS: GOLDDE 0x00561a20 */
void he_RunEinbruch(char* aktions_rec)
{
	int* charakter_id_cursor;
	int erfolg_flag;
	char* zeiger_x;
	OBJECT_INSTANCE* loot_container;
	int menge;
	char* zeiger_b;
	int treffer_zahl;
	int versteck;
	BUILDING_RECORD* durchsuchtes_gebaeude;
	char* zeiger_q;
	char* zeiger_c;
	float zufalls_float;
	int anzahl;
	ENTITY_SLOT* einbrecher;
	SEARCH patrol_search;
	char nachricht_buf[0x200];
	char beute_zeile_buf[0x100];
	char beute_summe_buf[0x400];

	erfolg_flag = 0;
	menge = 0;
	treffer_zahl = 0;
	loot_container = 0;
	zeiger_c = 0;
	versteck = 0;
	switch (((HE_ACTION_RECORD*) aktions_rec)->action_state) {
	case 0:
		durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
		if (durchsuchtes_gebaeude == 0) {
			((HE_ACTION_RECORD*) aktions_rec)->action_state = -1;
			return;
		}
		{
			int n;

			charakter_id_cursor = (int*) (aktions_rec + 0x8c);
			n = 8;
			do {
				if (*charakter_id_cursor != -1) {
					einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
					if (einbrecher != 0) {
						((void (*)(char*, int, int, int)) he_AssignActionSlot)(
							(char*) durchsuchtes_gebaeude,
							0,
							einbrecher->entity_index.u16,
							(int) aktions_rec
						);
						cm_SendCancelCharacterActions(*charakter_id_cursor);
						ch_StartMovement(
							*charakter_id_cursor,
							durchsuchtes_gebaeude->entity_id.s32,
							-1,
							0,
							1,
							"Einbruch"
						);
					}
				}
				charakter_id_cursor++;
			} while (--n);
		}
		MSG_COPY(aktions_rec + 0x52);
		gm_AddTime(aktions_rec + 0x52, 0, 4, 0);
		((HE_ACTION_RECORD*) aktions_rec)->action_state = 1;
		return;
	case 1:
		durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
		if (durchsuchtes_gebaeude == 0) {
			((HE_ACTION_RECORD*) aktions_rec)->action_state = -1;
			return;
		}
		{
			int* charakter_id_cursor;
			int c;

			charakter_id_cursor = (int*) (aktions_rec + 0x8c);
			for (c = 0; c < 8; c++, charakter_id_cursor++) {
				if (*charakter_id_cursor != -1) {
					einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
					if (einbrecher != 0 && einbrecher->character_instance.s32 != 0) {
						if (gm_IsEntityAtBuilding((char*) einbrecher, (char*) durchsuchtes_gebaeude) == 0) {
							aktions_rec += 0x52;
							MSG_COPY(aktions_rec);
							gm_AddTime(aktions_rec, 0, 4, 0);
							return;
						}
					}
				}
			}
		}
		MSG_COPY(aktions_rec + 0x52);
		gm_AddTime(aktions_rec + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) aktions_rec)->action_state = 2;
		return;
	case 2:
		durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
		if (durchsuchtes_gebaeude != 0) {
			zeiger_x = (char*) ((char*) &gm_EntitySlotTable + durchsuchtes_gebaeude->slot_index.u16 * 0x21c);
			patrol_search.obj = durchsuchtes_gebaeude;
			patrol_search.radius = 5000.0f;
			patrol_search.owner = aktions_rec;
			patrol_search.found = 0;
			if (he_DetectNearbyPatrolAction((int*) &patrol_search) != 0) {
				zeiger_q = (char*) patrol_search.found;
				((HE_ACTION_RECORD*) aktions_rec)->f_b4.s32 = gm_TryRecordCrime(
					0x17,
					1,
					*(int*) ((char*) &gm_EntityIdField + ((HE_ACTION_RECORD*) aktions_rec)->house * 0x21c),
					*(int*) (zeiger_x + 4),
					durchsuchtes_gebaeude->entity_id.s32
				);
				((HE_ACTION_RECORD*) aktions_rec)->f_b8 = *(int*) (zeiger_q + 4);
				((HE_ACTION_RECORD*) aktions_rec)->f_bc = *(int*) (zeiger_q + 0xb0);
				((HE_ACTION_RECORD*) aktions_rec)->action_state = 3;
				aktions_rec += 0x52;
				MSG_COPY(aktions_rec);
				return;
			}
		}
		((HE_ACTION_RECORD*) aktions_rec)->action_state = 5;
		MSG_COPY(aktions_rec + 0x52);
		gm_AddTime(aktions_rec + 0x52, 0, 0xf, 0);
		return;
	case 3:
		if (((HE_ACTION_RECORD*) aktions_rec)->f_b4.s32 != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) aktions_rec)->f_b4.s32) == 0) {
			return;
		}
		durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
		zeiger_b = (char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_b8);
		if (durchsuchtes_gebaeude == 0 || zeiger_b == 0) {
			goto fail;
		}
		if (*(int*) (zeiger_b + 0xd4) != ((HE_ACTION_RECORD*) aktions_rec)->serial) {
			goto fail;
		}
		if (((HE_ACTION_RECORD*) aktions_rec)->f_b4.s32 == -1) {
			goto fail;
		}
		zeiger_x = (char*) ((int) &gm_EntitySlotTable + *(unsigned short*) (zeiger_b + 8) * 0x21c);
		zeiger_q = cm_GetCommandResult(((HE_ACTION_RECORD*) aktions_rec)->f_b4.s32);
		if (zeiger_x != 0 && zeiger_q != 0) {
			cm_RequestLinkEvidence(*(int*) zeiger_q, *(int*) (zeiger_x + 4));
		}
		((HE_ACTION_RECORD*) aktions_rec)->action_state = 4;
		gm_AddTime(aktions_rec + 0x52, 0, 0xa, 0);
		return;
	case 4:
		zeiger_b = (char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_b8);
		if (zeiger_b == 0) {
			((HE_ACTION_RECORD*) aktions_rec)->action_state = -1;
			return;
		}
		if (*(int*) (zeiger_b + 0xd4) == ((HE_ACTION_RECORD*) aktions_rec)->serial) {
			gm_AddTime(aktions_rec + 0x52, 0, 6, 0);
			return;
		}
		durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
		if (durchsuchtes_gebaeude != 0) {
			zeiger_q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_b0);
			if (zeiger_q != 0) {
				zeiger_c = (char*) gm_LookupEntityRecordById(*(int*) ((char*) gm_EntityIdField +
																	  *(unsigned short*) (zeiger_q + 0x27) * 0x21c));
			}
			zeiger_x = (char*) ((char*) &gm_EntitySlotTable + *(unsigned short*) (zeiger_b + 8) * 0x21c);
			if (zeiger_x != 0 && zeiger_c != 0) {
				menge = gm_ConvertUnitsToAmount((gm_RandomMod(0xc8) & 0xffff) + 0x226, (char) gm_ActiveTownIndex);
				io_FormatTextBuffer(nachricht_buf, 0x19ea, durchsuchtes_gebaeude, menge, *(unsigned short*) zeiger_x);
				he_PostEntityMessage(
					*(int*) (zeiger_c + 4),
					*(int*) (zeiger_c + 4),
					nachricht_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_76"
				);
				io_FormatTextBuffer(nachricht_buf, 0x19eb, durchsuchtes_gebaeude, menge);
				he_PostEntityMessage(
					*(int*) (zeiger_x + 4),
					*(int*) (zeiger_x + 4),
					nachricht_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_77"
				);
				cm_RequestTransferCurrencyNoKill(
					*(int*) (zeiger_x + 4),
					*(int*) (zeiger_c + 4),
					gm_ActiveTownIndex,
					menge
				);
			}
			zeiger_q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_bc);
			if (zeiger_q != 0) {
				cm_BeginPacketFieldDelta(zeiger_q, *(int*) (zeiger_q + 1));
				cm_AppendPacketFieldValue(4, 1, 0x65, &menge);
				cm_RequestChangeAttribute();
			}
		}
		{
			int* charakter_id_cursor;

			charakter_id_cursor = (int*) (aktions_rec + 0x8c);
			anzahl = 8;
			do {
				if (*charakter_id_cursor != -1) {
					einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
					if (einbrecher != 0) {
						gm_ApplyEntityHealthDelta(einbrecher->entity_index.s16, -100 - (gm_RandomMod(0x64) & 0xffff));
					}
				}
				charakter_id_cursor++;
			} while (--anzahl);
		}
		zeiger_q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_b0);
		if (zeiger_q != 0) {
			zeiger_c = (char*) gm_SetupEntityQuery(zeiger_q);
			{
				int* charakter_id_cursor;

				charakter_id_cursor = (int*) (aktions_rec + 0x8c);
				anzahl = 8;
				do {
					if (*charakter_id_cursor != -1) {
						cm_SendCancelCharacterActions(*charakter_id_cursor);
						ch_StartMovement(
							*charakter_id_cursor,
							*(int*) (zeiger_q + 1),
							*(int*) (zeiger_c + 2),
							0,
							0,
							"Entdeckt"
						);
					}
					charakter_id_cursor++;
				} while (--anzahl);
			}
		}
		((HE_ACTION_RECORD*) aktions_rec)->action_state = -1;
		return;
	case 5:
		durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
		zeiger_b = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_b0);
		if (zeiger_b != 0) {
			zeiger_c = (char*) gm_LookupEntityRecordById(*(int*) ((char*) gm_EntityIdField +
																  *(unsigned short*) (zeiger_b + 0x27) * 0x21c));
		}
		if (durchsuchtes_gebaeude == 0 || zeiger_c == 0) {
			goto fail;
		}
		zeiger_x = (char*) ((char*) &gm_EntitySlotTable + durchsuchtes_gebaeude->slot_index.u16 * 0x21c);
		if (zeiger_x == 0) {
			((HE_ACTION_RECORD*) aktions_rec)->action_state = -1;
			return;
		}
		if (zeiger_b != 0) {
			zeiger_q = (char*) gm_SetupEntityQuery(zeiger_b);
			versteck = gm_QueryEntities(*(int*) (zeiger_b + 0x5d), 2, 6, 0, 0x116);
			{
				int* charakter_id_cursor;

				charakter_id_cursor = (int*) (aktions_rec + 0x8c);
				anzahl = 8;
				do {
					if (*charakter_id_cursor != -1) {
						einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
						if (einbrecher != 0) {
							cm_SendCancelCharacterActions(*charakter_id_cursor);
							ch_StartMovement(
								*charakter_id_cursor,
								*(int*) (zeiger_b + 1),
								*(int*) (zeiger_q + 2),
								0,
								0,
								"Einbruch"
							);
							treffer_zahl++;
							gm_GetScaledEntitySkill((char*) einbrecher, 2);
							((void (*)(char*, int, int, int))
								 he_AssignActionSlot)(zeiger_b, 0, einbrecher->entity_index.u16, 0);
						}
					}
					charakter_id_cursor++;
				} while (--anzahl);
			}
			loot_container = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (zeiger_b + 0x5d), 1, 0, 0xca);
			if (loot_container != 0) {
				OBJECT_INSTANCE* it;

				it = loot_container;
				do {
					if (*(int*) (((char*) it) + 0x2a) == durchsuchtes_gebaeude->entity_id.s32) {
						break;
					}
					it = gm_NextEntityQueryMatch();
					loot_container = it;
				} while (it != 0);
			}
			if (loot_container != 0) {
				anzahl = loot_container->f_37;
				zufalls_float = (float) anzahl * 0.01;
				if (0.001f > zufalls_float) {
					zufalls_float = 0.001f;
				}
			}
			else {
				zufalls_float = 0.001f;
			}
			zeiger_x = (char*) ((char*) &gm_EntitySlotTable + durchsuchtes_gebaeude->slot_index.u16 * 0x21c);
			menge = gm_GetBuildingTechEffect((char*) durchsuchtes_gebaeude, 7, 1);
			*(float*) &menge = (float) menge * 0.01f;
			erfolg_flag = gm_RandomFloat01() < (zufalls_float - *(float*) &menge * 0.35);
		}
		else {
			erfolg_flag = 0;
		}
		if (he_HasNoActiveAction0x62((char*) durchsuchtes_gebaeude) == 0) {
			erfolg_flag = 0;
		}
		gm_TryRecordCrime(
			0x17,
			1,
			*(int*) ((char*) gm_EntityIdField + *(unsigned short*) (zeiger_b + 0x27) * 0x21c),
			*(int*) (zeiger_x + 4),
			durchsuchtes_gebaeude->entity_id.s32
		);
		if (erfolg_flag != 0) {
			beute_summe_buf[0] = str_empty;
			memset(beute_summe_buf + 1, 0, 0x3ff);
			durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
			zeiger_q = (char*) gm_QueryEntities(durchsuchtes_gebaeude->object_list_head.s32, 2, 6, 0, 0x2a);
			gm_EvalEntityInventoryValue((char*) durchsuchtes_gebaeude, (int*) &patrol_search);
			erfolg_flag = *(int*) &patrol_search;
			menge = gm_RandomMod(0x32) & 0xffff;
			erfolg_flag = ((float) menge * 0.001f + 1.0) * (float) erfolg_flag;
			menge = gm_GetBuildingTechEffect(zeiger_b, 1, 1);
			erfolg_flag = ((float) menge * 0.0025f + 1.0f) * (float) erfolg_flag;
			erfolg_flag = erfolg_flag < 0 ? 0 : erfolg_flag;
			io_FormatTextBuffer(beute_zeile_buf, (int) "$Z%T$A", erfolg_flag);
			strcat(beute_summe_buf, beute_zeile_buf);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (zeiger_c + 4),
				*(int*) (zeiger_x + 4),
				gm_ActiveTownIndex,
				erfolg_flag
			);
			cm_BeginPacketFieldDelta(zeiger_b, *(int*) (zeiger_b + 1));
			cm_AppendPacketFieldValue(4, 1, 0x69, &erfolg_flag);
			cm_RequestChangeAttribute();
		}
		else {
			durchsuchtes_gebaeude = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_ac.s32);
			if (durchsuchtes_gebaeude == 0) {
				goto after;
			}
			if (zeiger_c[2] == 6 || zeiger_c[2] == 7) {
				io_FormatTextBuffer(nachricht_buf, 0x19e7, *(unsigned short*) zeiger_x, durchsuchtes_gebaeude, 0x19c1);
				he_MessageBoxQuickjump(
					*(int*) (zeiger_c + 4),
					*(int*) (zeiger_c + 4),
					nachricht_buf,
					1,
					0x5f0,
					durchsuchtes_gebaeude->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_75"
				);
			}
			if (zeiger_x[2] == 6 || zeiger_x[2] == 7) {
				io_FormatTextBuffer(nachricht_buf, 0x19e9, durchsuchtes_gebaeude);
				he_MessageBoxQuickjump(
					*(int*) (zeiger_x + 4),
					*(int*) (zeiger_x + 4),
					nachricht_buf,
					1,
					0x5f0,
					durchsuchtes_gebaeude->entity_id.s32,
					-1,
					0,
					0
				);
			}
			goto after;
		}
		if (zeiger_q != 0) {
			if (versteck != 0) {
				einbrecher = (ENTITY_SLOT*) gm_QueryEntities(((OBJECT_INSTANCE*) zeiger_q)->children, 1, 5);
				if (einbrecher != 0) {
					do {
						unsigned short r;

						r = gm_RandomMod(0x64) & 0xffff;
						if (r > 0x32 && ((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x1c7 &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x1c4 &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x1c5 &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x1c6 &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x2af &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x2b0 &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x1c1 &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x1c2 &&
							((OBJECT_INSTANCE*) einbrecher)->type.u16 != 0x1c3) {
							menge = (float) gm_GetMsgField(zeiger_q, (char*) einbrecher) * ((float) treffer_zahl * 0.1);
							if (menge < 1) {
								menge = 1;
							}
							sprintf(
								beute_zeile_buf,
								"%i %s$A",
								menge,
								*(char**) (((OBJECT_INSTANCE*) einbrecher)->type.u16 * 8 +
										   (int) &txt_TextEntries[TXT_OBJEKT_NAMES])
							);
							strcat(beute_summe_buf, beute_zeile_buf);
							cm_SendSellObjekt(
								*(int*) (versteck + 2),
								*(int*) (zeiger_q + 2),
								((OBJECT_INSTANCE*) einbrecher)->type.u16,
								menge,
								gm_ActiveTownIndex,
								0
							);
							erfolg_flag =
								(gm_GetSeasonPrice(
									 ((OBJECT_INSTANCE*) einbrecher)->type.u16,
									 (unsigned char) gm_ActiveTownIndex
								 ) * (float) menge +
								 (float) erfolg_flag);
						}
						einbrecher = (ENTITY_SLOT*) gm_NextEntityQueryMatch();
					} while (einbrecher != 0);
				}
			}
			else {
				strcpy(beute_summe_buf, *(char**) EINBRUCH_EMPTY_LOOT_TEXT);
			}
		}
		zeiger_q = (char*) gm_GetEntityTableEntry(zeiger_c);
		if (zeiger_q != 0) {
			*(int*) (zeiger_q + 0x14) += erfolg_flag;
		}
		*(int*) (zeiger_b + 0x4d) += erfolg_flag;
		if (zeiger_c[2] == 6 || zeiger_c[2] == 7) {
			io_FormatTextBuffer(nachricht_buf, 0x19e6, 0x19c1, *(unsigned short*) zeiger_x, durchsuchtes_gebaeude);
			strcat(nachricht_buf, beute_summe_buf);
			he_MessageBoxQuickjump(
				*(int*) (zeiger_c + 4),
				*(int*) (zeiger_c + 4),
				nachricht_buf,
				1,
				0x5f0,
				durchsuchtes_gebaeude->entity_id.s32,
				-1,
				0,
				"_NACHRICHTEN_HS_74"
			);
		}
		if (zeiger_x[2] == 6 || zeiger_x[2] == 7) {
			io_FormatTextBuffer(nachricht_buf, 0x19e8, durchsuchtes_gebaeude, erfolg_flag);
			he_MessageBoxQuickjump(
				*(int*) (zeiger_x + 4),
				*(int*) (zeiger_x + 4),
				nachricht_buf,
				0,
				0x5f0,
				durchsuchtes_gebaeude->entity_id.s32,
				-1,
				0,
				"_NACHRICHTEN_HS_27"
			);
		}
	after:
		if (loot_container != 0) {
			zeiger_q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_b0);
			if (zeiger_q != 0) {
				cm_SendRemoveLinkedObject(*(int*) (zeiger_q + 1), -1, loot_container->entity_id.s32);
				he_FreeAction(aktions_rec);
				return;
			}
		}
		he_FreeAction(aktions_rec);
		return;
	case -2:
	case -1:
		zeiger_b = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) aktions_rec)->f_b0);
		if (zeiger_b != 0) {
			zeiger_x = (char*) gm_SetupEntityQuery(zeiger_b);
		}
		{
			int* charakter_id_cursor;

			charakter_id_cursor = (int*) (aktions_rec + 0x8c);
			anzahl = 8;
			do {
				if (*charakter_id_cursor != -1) {
					einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
					if (einbrecher != 0) {
						cm_SendCancelCharacterActions(*charakter_id_cursor);
						if (zeiger_b != 0 && zeiger_x != 0) {
							ch_StartMovement(
								*charakter_id_cursor,
								*(int*) (zeiger_b + 1),
								*(int*) (zeiger_x + 2),
								0,
								0,
								"Einbruch"
							);
						}
						else {
							ch_StartMovement(*charakter_id_cursor, -1, -1, 0, 0, "Einbruch");
						}
						((void (*)(char*, int, int, int)) he_AssignActionSlot)(0, 0, einbrecher->entity_index.u16, 0);
					}
				}
				charakter_id_cursor++;
			} while (--anzahl);
		}
		he_FreeAction(aktions_rec);
		return;
	default:
		return;
	}
fail:
	((HE_ACTION_RECORD*) aktions_rec)->action_state = -1;
	return;
}
