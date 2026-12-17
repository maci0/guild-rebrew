#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
extern char str_empty;
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern double dbl_0_35;
extern int d2_ObjektNameTable[];
extern int gm_GameTime;

/* Out-parameter block of the entity search helper at 0x55be70. */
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
void cm_SendSellObjekt(int, int, int, int, int);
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
int he_HasNoActiveAction0x62(char*);
float gm_GetSeasonPrice(int id, unsigned char a);
int gm_GetMsgField(char*, char*);

#if defined(REBREW_GOLDDETL)
#define EINBRUCH_AMOUNT_FORMAT (0x6364dc)
#define EINBRUCH_EMPTY_LOOT_TEXT (0x1450a30)
#define EINBRUCH_TIME_SLICE gm_GameTimeSliceDword
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x561cc0: loads at 0x561d7e..0x561f3b and 0x5627c6..0x562878 */
#define EINBRUCH_AMOUNT_FORMAT (0x60d224)
#define EINBRUCH_EMPTY_LOOT_TEXT (0x1440970)
#define EINBRUCH_TIME_SLICE (gm_GameTimeSliceDword)
#define flt_0_01 0.01f
#else
#define EINBRUCH_AMOUNT_FORMAT (0x68bea4)
#define EINBRUCH_EMPTY_LOOT_TEXT (0x14abad0)
#define EINBRUCH_TIME_SLICE (gm_GameTimeSliceDword)
#endif

/* The 14-byte message block published by the server at EINBRUCH_TIME_HEAD. */
#define MSG_COPY(dst)                                                                                                  \
	do {                                                                                                               \
		char* _msg = (dst);                                                                                            \
		*(int*) _msg = gm_GameTime;                                                                                    \
		*(int*) (_msg + 4) = *(int*) &gm_GameTimeHour;                                                                 \
		*(int*) (_msg + 8) = EINBRUCH_TIME_SLICE;                                                                      \
		*(unsigned short*) (_msg + 12) = *(unsigned short*) &gm_GameTimeTailWord;                                      \
	} while (0)

/* Advances the active message of the player object through its states. */
/* ADDRESS: GOLDTL 0x00569ff0 */
/* ADDRESS: GOLDDETL 0x00550030 */
void he_RunEinbruch(char* action_record)
{
	int* character_id_cursor;
	int flag;
	char* px;
	OBJECT_INSTANCE* loot_container;
	int num;
	char* pb;
	int hits;
	BUILDING_RECORD* searched_building;
	char* q;
	char* pc;
	float fv;
	int n;
	int c0;
	ENTITY_SLOT* entity;
	SEARCH patrol_search;
	char message_buffer[0x200];
	char loot_line_buffer[0x100];
	char loot_summary_buffer[0x400];

	pc = 0;
	num = 0;
	hits = 0;
	loot_container = 0;
	switch (((HE_ACTION_RECORD*) action_record)->action_state) {
	case 0:
		searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		if (searched_building == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		{
			character_id_cursor = (int*) (action_record + 0x8c);
			c0 = 8;
			do {
				if (*character_id_cursor != -1) {
					entity = gm_LookupEntityRecordById(*character_id_cursor);
					if (entity != 0) {
						((void (*)(char*, int, int, int)) he_AssignActionSlot)(
							(char*) searched_building,
							0,
							entity->entity_index.u16,
							(int) action_record
						);
						cm_SendCancelCharacterActions(*character_id_cursor);
						ch_StartMovement(*character_id_cursor, searched_building->entity_id.s32, -1, 0, 1, "Einbruch");
					}
				}
				character_id_cursor++;
			} while (--c0);
		}
		MSG_COPY(action_record + 0x52);
		gm_AddTime(action_record + 0x52, 0, 4, 0);
		((HE_ACTION_RECORD*) action_record)->action_state = 1;
		return;
	case 1:
		searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		if (searched_building == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		{
			int* character_id_cursor;
			int c;

			character_id_cursor = (int*) (action_record + 0x8c);
			for (c = 0; c < 8; c++, character_id_cursor++) {
				if (*character_id_cursor != -1) {
					entity = gm_LookupEntityRecordById(*character_id_cursor);
					if (entity != 0 && entity->character_instance.s32 != 0) {
						if (gm_IsEntityAtBuilding((char*) entity, (char*) searched_building) == 0) {
							action_record += 0x52;
							MSG_COPY(action_record);
							gm_AddTime(action_record, 0, 4, 0);
							return;
						}
					}
				}
			}
		}
		MSG_COPY(action_record + 0x52);
		gm_AddTime(action_record + 0x52, 0, 0, 1);
		((HE_ACTION_RECORD*) action_record)->action_state = 2;
		return;
	case 2:
		searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		if (searched_building != 0) {
			patrol_search.obj = searched_building;
			px = (char*) ((char*) &gm_EntitySlotTable + searched_building->slot_index.u16 * 0x21c);
			patrol_search.radius = 5000.0f;
			patrol_search.owner = action_record;
			patrol_search.found = 0;
			if (he_DetectNearbyPatrolAction((int*) &patrol_search) != 0) {
				q = (char*) patrol_search.found;
				((HE_ACTION_RECORD*) action_record)->f_b4.s32 = gm_TryRecordCrime(
					0x17,
					1,
					*(int*) ((char*) &gm_EntityIdField + ((HE_ACTION_RECORD*) action_record)->house * 0x21c),
					*(int*) (px + 4),
					searched_building->entity_id.s32
				);
				((HE_ACTION_RECORD*) action_record)->f_b8 = *(int*) (q + 4);
				((HE_ACTION_RECORD*) action_record)->f_bc = *(int*) (q + 0xb0);
				((HE_ACTION_RECORD*) action_record)->action_state = 3;
				action_record += 0x52;
				MSG_COPY(action_record);
				return;
			}
		}
		((HE_ACTION_RECORD*) action_record)->action_state = 5;
		MSG_COPY(action_record + 0x52);
		gm_AddTime(action_record + 0x52, 0, 0xf, 0);
		return;
	case 3:
		if (((HE_ACTION_RECORD*) action_record)->f_b4.s32 != -1 &&
			cm_GetCommandStatus(((HE_ACTION_RECORD*) action_record)->f_b4.s32) == 0) {
			return;
		}
		searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		pb = (char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b8);
		if (searched_building == 0 || pb == 0) {
			goto fail;
		}
		if (*(int*) (pb + 0xd4) != ((HE_ACTION_RECORD*) action_record)->serial) {
			goto fail;
		}
		if (((HE_ACTION_RECORD*) action_record)->f_b4.s32 == -1) {
			goto fail;
		}
		px = (char*) ((int) &gm_EntitySlotTable + *(unsigned short*) (pb + 8) * 0x21c);
		q = cm_GetCommandResult(((HE_ACTION_RECORD*) action_record)->f_b4.s32);
		if (px != 0 && q != 0) {
			cm_RequestLinkEvidence(*(int*) q, *(int*) (px + 4));
		}
		((HE_ACTION_RECORD*) action_record)->action_state = 4;
		gm_AddTime(action_record + 0x52, 0, 0xa, 0);
		return;
	case 4:
		pb = (char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b8);
		if (pb == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		if (*(int*) (pb + 0xd4) == ((HE_ACTION_RECORD*) action_record)->serial) {
			gm_AddTime(action_record + 0x52, 0, 6, 0);
			return;
		}
		searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		if (searched_building != 0) {
			q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b0);
			if (q != 0) {
				pc = (char*) gm_LookupEntityRecordById(*(int*) ((char*) gm_EntityIdField +
																*(unsigned short*) (q + 0x27) * 0x21c));
			}
			px = (char*) ((char*) &gm_EntitySlotTable + *(unsigned short*) (pb + 8) * 0x21c);
			if (px != 0 && pc != 0) {
				num = gm_ConvertUnitsToAmount((gm_RandomMod(0xc8) & 0xffff) + 0x226, (char) gm_ActiveTownIndex);
				io_FormatTextBuffer(message_buffer, 0x19ea, searched_building, num, *(unsigned short*) px);
				he_PostEntityMessage(
					*(int*) (pc + 4),
					*(int*) (pc + 4),
					message_buffer,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_76"
				);
				io_FormatTextBuffer(message_buffer, 0x19eb, searched_building, num);
				he_PostEntityMessage(
					*(int*) (px + 4),
					*(int*) (px + 4),
					message_buffer,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_77"
				);
				cm_RequestTransferCurrencyNoKill(*(int*) (px + 4), *(int*) (pc + 4), gm_ActiveTownIndex, num);
			}
			q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_bc);
			if (q != 0) {
				cm_BeginPacketFieldDelta(q, *(int*) (q + 1));
				cm_AppendPacketFieldValue(4, 1, 0x65, &num);
				cm_RequestChangeAttribute();
			}
		}
		{
			int* character_id_cursor;

			character_id_cursor = (int*) (action_record + 0x8c);
			n = 8;
			do {
				if (*character_id_cursor != -1) {
					entity = gm_LookupEntityRecordById(*character_id_cursor);
					if (entity != 0) {
						gm_ApplyEntityHealthDelta(entity->entity_index.s16, -100 - (gm_RandomMod(0x64) & 0xffff));
					}
				}
				character_id_cursor++;
			} while (--n);
		}
		q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b0);
		if (q != 0) {
			pc = (char*) gm_SetupEntityQuery(q);
			{
				int* character_id_cursor;

				character_id_cursor = (int*) (action_record + 0x8c);
				n = 8;
				do {
					if (*character_id_cursor != -1) {
						cm_SendCancelCharacterActions(*character_id_cursor);
						ch_StartMovement(*character_id_cursor, *(int*) (q + 1), *(int*) (pc + 2), 0, 0, "Entdeckt");
					}
					character_id_cursor++;
				} while (--n);
			}
		}
		((HE_ACTION_RECORD*) action_record)->action_state = -1;
		return;
	case 5:
		searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
		pb = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b0);
		if (pb != 0) {
			pc = (char*) gm_LookupEntityRecordById(*(int*) ((char*) gm_EntityIdField +
															*(unsigned short*) (pb + 0x27) * 0x21c));
		}
		if (searched_building == 0 || pc == 0) {
			goto fail;
		}
		px = (char*) ((char*) &gm_EntitySlotTable + searched_building->slot_index.u16 * 0x21c);
		if (px == 0) {
			((HE_ACTION_RECORD*) action_record)->action_state = -1;
			return;
		}
		if (pb != 0) {
			q = (char*) gm_SetupEntityQuery(pb);
			hits = gm_QueryEntities(*(int*) (pb + 0x5d), 2, 6, 0, 0x116);
			{
				int* character_id_cursor;

				character_id_cursor = (int*) (action_record + 0x8c);
				n = 8;
				do {
					if (*character_id_cursor != -1) {
						entity = gm_LookupEntityRecordById(*character_id_cursor);
						if (entity != 0) {
							cm_SendCancelCharacterActions(*character_id_cursor);
							ch_StartMovement(*character_id_cursor, *(int*) (pb + 1), *(int*) (q + 2), 0, 0, "Einbruch");
							hits++;
							gm_GetScaledEntitySkill((char*) entity, 2);
							((void (*)(char*, int, int, int)) he_AssignActionSlot)(pb, 0, entity->entity_index.u16, 0);
						}
					}
					character_id_cursor++;
				} while (--n);
			}
			loot_container = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (pb + 0x5d), 1, 0, 0xca);
			if (loot_container != 0) {
				OBJECT_INSTANCE* it;

				it = loot_container;
				do {
					if (*(int*) (((char*) it) + 0x2a) == searched_building->entity_id.s32) {
						break;
					}
					it = gm_NextEntityQueryMatch();
					loot_container = it;
				} while (it != 0);
			}
			if (loot_container != 0) {
				n = loot_container->f_37;
				fv = (float) n * 0.01;
				if (0.001f > fv) {
					fv = 0.001f;
				}
			}
			else {
				fv = 0.001f;
			}
			px = (char*) ((char*) &gm_EntitySlotTable + searched_building->slot_index.u16 * 0x21c);
			num = gm_GetBuildingTechEffect((char*) searched_building, 7, 1);
			*(float*) &num = (float) num * flt_0_01;
			flag = gm_RandomFloat01() < (fv - *(float*) &num * dbl_0_35);
		}
		else {
			flag = 0;
		}
		if (he_HasNoActiveAction0x62((char*) searched_building) == 0) {
			flag = 0;
		}
		gm_TryRecordCrime(
			0x17,
			1,
			*(int*) ((char*) gm_EntityIdField + *(unsigned short*) (pb + 0x27) * 0x21c),
			*(int*) (px + 4),
			searched_building->entity_id.s32
		);
		if (flag != 0) {
			loot_summary_buffer[0] = str_empty;
			memset(loot_summary_buffer + 1, 0, 0x3ff);
			searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
			if (searched_building == 0) {
				goto loot;
			}
			num = gm_QueryEntities(searched_building->object_list_head.s32, 2, 6, 0, 0x2a);
			gm_EvalEntityInventoryValue((char*) searched_building, &c0);
			hits = (((float) (gm_RandomMod(0x32) & 0xffff) * 0.001f + 1.0) * (float) c0);
			num =
				(((float) gm_GetBuildingTechEffect(
					  (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b0),
					  1,
					  1
				  ) * 0.0025f +
				  1.0f) *
				 (float) hits);
			num = num < 0 ? 0 : num;
			io_FormatTextBuffer(loot_summary_buffer, EINBRUCH_AMOUNT_FORMAT, num);
			strcat(loot_summary_buffer, loot_line_buffer);
			cm_RequestTransferCurrencyNoKill(*(int*) (pc + 4), *(int*) (px + 4), gm_ActiveTownIndex, num);
			cm_BeginPacketFieldDelta(pb, *(int*) (pb + 1));
			cm_AppendPacketFieldValue(4, 1, 0x69, &flag);
			cm_RequestChangeAttribute();
		}
		else {
			searched_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_ac.s32);
			if (searched_building == 0) {
				goto after;
			}
			if (pc[2] == 6 || pc[2] == 7) {
				io_FormatTextBuffer(message_buffer, 0x19e7, 0x19c1, *(unsigned short*) px, searched_building);
				he_MessageBoxQuickjump(
					*(int*) (pc + 4),
					*(int*) (pc + 4),
					message_buffer,
					1,
					0x5f0,
					searched_building->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_75"
				);
			}
			if (px[2] == 6 || px[2] == 7) {
				io_FormatTextBuffer(message_buffer, 0x19e9, searched_building);
				he_MessageBoxQuickjump(
					*(int*) (px + 4),
					*(int*) (px + 4),
					message_buffer,
					1,
					0x5f0,
					searched_building->entity_id.s32,
					-1,
					0,
					0
				);
			}
			goto after;
		}
	loot:
		if (loot_container != 0) {
			if (num != 0) {
				entity = (ENTITY_SLOT*) gm_QueryEntities(loot_container->children, 1, 5);
				if (entity != 0) {
					do {
						unsigned short r;

						r = gm_RandomMod(0x64) & 0xffff;
						if (r > 0x32 && ((OBJECT_INSTANCE*) entity)->type.u16 != 0x1c7 &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x1c4 &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x1c5 &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x1c6 &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x2af &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x2b0 &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x1c1 &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x1c2 &&
							((OBJECT_INSTANCE*) entity)->type.u16 != 0x1c3) {
							num = (int) ((float) hits * 0.1 *
										 (float) gm_GetMsgField((char*) searched_building, (char*) entity));
							if (num < 1) {
								num = 1;
							}
							sprintf(
								loot_line_buffer,
								"%i %s$A",
								num,
								*(char**) (((OBJECT_INSTANCE*) entity)->type.u16 * 8 + (int) d2_ObjektNameTable)
							);
							strcat(loot_summary_buffer, loot_line_buffer);
							cm_SendSellObjekt(
								*(int*) (pb + 2),
								*(int*) (q + 2),
								((OBJECT_INSTANCE*) entity)->type.u16,
								((OBJECT_INSTANCE*) entity)->entity_id.s32,
								(unsigned char) gm_ActiveTownIndex
							);
							flag =
								(gm_GetSeasonPrice(
									 ((OBJECT_INSTANCE*) entity)->type.u16,
									 (unsigned char) gm_ActiveTownIndex
								 ) * (float) num +
								 (float) flag);
						}
						entity = (ENTITY_SLOT*) gm_NextEntityQueryMatch();
					} while (entity != 0);
				}
			}
			else {
				strcpy(loot_summary_buffer, *(char**) EINBRUCH_EMPTY_LOOT_TEXT);
			}
		}
		q = (char*) gm_GetEntityTableEntry(q);
		if (q != 0) {
			*(int*) (q + 0x14) += flag;
		}
		*(int*) (pb + 0x4d) += flag;
		if (pc[2] == 6 || pc[2] == 7) {
			io_FormatTextBuffer(message_buffer, 0x19e6, 0x19c1, *(unsigned short*) px, searched_building);
			strcat(message_buffer, loot_summary_buffer);
			he_MessageBoxQuickjump(
				*(int*) (pc + 4),
				*(int*) (pc + 4),
				message_buffer,
				1,
				0x5f0,
				searched_building->entity_id.s32,
				-1,
				0,
				"_NACHRICHTEN_HS_74"
			);
		}
		if (px[2] == 6 || px[2] == 7) {
			io_FormatTextBuffer(message_buffer, 0x19e8, searched_building, flag);
			he_MessageBoxQuickjump(
				*(int*) (px + 4),
				*(int*) (px + 4),
				message_buffer,
				0,
				0x5f0,
				searched_building->entity_id.s32,
				-1,
				0,
				"_NACHRICHTEN_HS_27"
			);
		}
	after:
		if (loot_container != 0) {
			q = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b0);
			if (q != 0) {
				cm_SendRemoveLinkedObject(*(int*) (q + 1), -1, loot_container->entity_id.s32);
				he_FreeAction(action_record);
				return;
			}
		}
		he_FreeAction(action_record);
		return;
	case -2:
	case -1:
		pb = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action_record)->f_b0);
		if (pb != 0) {
			px = (char*) gm_SetupEntityQuery(pb);
		}
		{
			int* character_id_cursor;

			character_id_cursor = (int*) (action_record + 0x8c);
			n = 8;
			do {
				if (*character_id_cursor != -1) {
					entity = gm_LookupEntityRecordById(*character_id_cursor);
					if (entity != 0) {
						cm_SendCancelCharacterActions(*character_id_cursor);
						if (pb != 0 && px != 0) {
							ch_StartMovement(
								*character_id_cursor,
								*(int*) (pb + 1),
								*(int*) (px + 2),
								0,
								0,
								"Einbruch"
							);
						}
						else {
							ch_StartMovement(*character_id_cursor, -1, -1, 0, 0, "Einbruch");
						}
						((void (*)(char*, int, int, int)) he_AssignActionSlot)(0, 0, entity->entity_index.u16, 0);
					}
				}
				character_id_cursor++;
			} while (--n);
		}
		he_FreeAction(action_record);
		return;
	default:
		return;
	}
fail:
	((HE_ACTION_RECORD*) action_record)->action_state = -1;
	return;
}
