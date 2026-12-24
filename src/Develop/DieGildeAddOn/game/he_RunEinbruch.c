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
OBJECT_INSTANCE* gm_SetupEntityQuery(char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_IsEntityAtBuilding(char*, char*);
int he_DetectNearbyPatrolAction(int*);
int gm_TryRecordCrime(int, int, int, int, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
void gm_AddTime(void*, int, int, int);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_GetScaledEntitySkill(char*, int);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
int gm_EvalEntityInventoryValue(char*, int*);
int gm_GetBuildingTechEffect(char*, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
unsigned short gm_RandomMod(int);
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
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x561cc0: loads at 0x561d7e..0x561f3b and 0x5627c6..0x562878 */
#define EINBRUCH_EMPTY_LOOT_TEXT (((int) txt_TextEntries + 0x67b0))
#else
#define EINBRUCH_EMPTY_LOOT_TEXT (((int) txt_TextEntries + 0x67b0))
#endif

/* Slot of the entity table by index. */
#define EINBRUCH_SLOT(index) ((ENTITY_SLOT*) &gm_EntitySlotTable[(index) * sizeof(ENTITY_SLOT)])

/* The callers pass the slot index third and the action last. */
#define ASSIGN_ACTION_SLOT(building, scene, slot, action)                                                              \
	((void (*)(char*, int, int, int)) he_AssignActionSlot)((char*) (building), scene, slot, (int) (action))

/* Finds a record other than the entity whose 0xac field matches the entity's,
 * flags that entity, then copies the current selection into it. */
/* ADDRESS: GOLD 0x00561c40 */
/* ADDRESS: GOLDDE 0x005619a0 */
/* ADDRESS: GOLDDETL 0x0054ffb0 */
/* ADDRESS: GOLDTL 0x00569f70 */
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
/* ADDRESS: GOLD 0x00561cc0 */
void he_RunEinbruch(char* aktions_rec)
{
	HE_ACTION_RECORD* aktion = (HE_ACTION_RECORD*) aktions_rec;
	OBJECT_INSTANCE* eingang;
	OBJECT_INSTANCE* versteck;
	ENTITY_SLOT* auftraggeber;
	int einbrecher_zahl;
	OBJECT_INSTANCE* loot_container;
	BUILDING_RECORD* gebaeude;
	BUILDING_RECORD* lager;
	ENTITY_SLOT* besitzer;
	ENTITY_SLOT* einbrecher;
	int* charakter_id_cursor;
	int anzahl;
	char nachricht_buf[0x200];

	eingang = 0;
	versteck = 0;
	auftraggeber = 0;
	einbrecher_zahl = 0;
	loot_container = 0;
	switch (aktion->action_state) {
	case 0:
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude == 0) {
			aktion->action_state = -1;
			break;
		}
		charakter_id_cursor = &aktion->first_actor_entity_id;
		for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					ASSIGN_ACTION_SLOT(gebaeude, 0, einbrecher->entity_index.u16, aktion);
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					ch_StartMovement(*charakter_id_cursor, gebaeude->entity_id.s32, -1, 0, 1, "Einbruch");
				}
			}
		}
		*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_GameTime;
		gm_AddTime(aktions_rec + 0x52, 0, 4, 0);
		aktion->action_state = 1;
		break;
	case 1:
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude == 0) {
			aktion->action_state = -1;
			break;
		}
		for (anzahl = 0, charakter_id_cursor = &aktion->first_actor_entity_id; anzahl < 8;
			 anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0 && einbrecher->character_instance.s32 != 0) {
					if (gm_IsEntityAtBuilding((char*) einbrecher, (char*) gebaeude) == 0) {
						*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_GameTime;
						gm_AddTime(aktions_rec + 0x52, 0, 4, 0);
						return;
					}
				}
			}
		}
		*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_GameTime;
		gm_AddTime(aktions_rec + 0x52, 0, 0, 1);
		aktion->action_state = 2;
		break;
	case 2:
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude != 0) {
			SEARCH patrol_search;
			HE_ACTION_RECORD* patrouille;

			besitzer = EINBRUCH_SLOT(gebaeude->slot_index.u16);
			patrol_search.obj = gebaeude;
			patrol_search.radius = 5000.0f;
			patrol_search.owner = aktion;
			patrol_search.found = 0;
			if (he_DetectNearbyPatrolAction((int*) &patrol_search) != 0) {
				patrouille = (HE_ACTION_RECORD*) patrol_search.found;
				aktion->f_b4.s32 = gm_TryRecordCrime(
					0x17,
					1,
					EINBRUCH_SLOT(aktion->house)->entity_id.s32,
					besitzer->entity_id.s32,
					gebaeude->entity_id.s32
				);
				aktion->f_b8 = patrouille->serial;
				aktion->f_bc = patrouille->f_b0;
				aktion->action_state = 3;
				*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_GameTime;
				break;
			}
		}
		aktion->action_state = 5;
		*(pos14_7f4c00*) (aktions_rec + 0x52) = gm_GameTime;
		gm_AddTime(aktions_rec + 0x52, 0, 0xf, 0);
		break;
	case 3: {
		HE_ACTION_RECORD* patrouille;
		int* beweis;

		if (aktion->f_b4.s32 != -1 && cm_GetCommandStatus(aktion->f_b4.s32) == 0) {
			break;
		}
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		patrouille = he_StartHandlungSearch(1, 1, aktion->f_b8);
		if (gebaeude == 0 || patrouille == 0 || patrouille->f_d4 != aktion->serial || aktion->f_b4.s32 == -1) {
			aktion->action_state = -1;
			break;
		}
		besitzer = EINBRUCH_SLOT(patrouille->house);
		beweis = (int*) cm_GetCommandResult(aktion->f_b4.s32);
		if (besitzer != 0 && beweis != 0) {
			cm_RequestLinkEvidence(*beweis, besitzer->entity_id.s32);
		}
		aktion->action_state = 4;
		gm_AddTime(aktions_rec + 0x52, 0, 0xa, 0);
		break;
	}
	case 4: {
		HE_ACTION_RECORD* patrouille;
		int betrag;

		patrouille = he_StartHandlungSearch(1, 1, aktion->f_b8);
		if (patrouille == 0) {
			aktion->action_state = -1;
			return;
		}
		if (patrouille->f_d4 == aktion->serial) {
			gm_AddTime(aktions_rec + 0x52, 0, 6, 0);
			break;
		}
		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		if (gebaeude != 0) {
			lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
			if (lager != 0) {
				auftraggeber = gm_LookupEntityRecordById(EINBRUCH_SLOT(lager->slot_index.u16)->entity_id.s32);
			}
			besitzer = EINBRUCH_SLOT(patrouille->house);
			if (besitzer != 0 && auftraggeber != 0) {
				betrag = gm_ConvertUnitsToAmount(gm_RandomMod(0xc8) + 0x226, gm_ActiveTownIndex);
				io_FormatTextBuffer(nachricht_buf, 0x19ea, gebaeude, betrag, besitzer->entity_index.u16);
				he_PostEntityMessage(
					auftraggeber->entity_id.s32,
					auftraggeber->entity_id.s32,
					nachricht_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_76"
				);
				io_FormatTextBuffer(nachricht_buf, 0x19eb, gebaeude, betrag);
				he_PostEntityMessage(
					besitzer->entity_id.s32,
					besitzer->entity_id.s32,
					nachricht_buf,
					1,
					0x5f0,
					"_NACHRICHTEN_HS_77"
				);
				cm_RequestTransferCurrencyNoKill(
					besitzer->entity_id.s32,
					auftraggeber->entity_id.s32,
					gm_ActiveTownIndex,
					betrag
				);
			}
			lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_bc);
			if (lager != 0) {
				cm_BeginPacketFieldDelta((char*) lager, lager->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, 0x65, &betrag);
				cm_RequestChangeAttribute();
			}
		}
		charakter_id_cursor = &aktion->first_actor_entity_id;
		for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					gm_ApplyEntityHealthDelta(einbrecher->entity_index.s16, -100 - gm_RandomMod(0x64));
				}
			}
		}
		lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
		if (lager != 0) {
			eingang = gm_SetupEntityQuery((char*) lager);
			charakter_id_cursor = &aktion->first_actor_entity_id;
			for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
				if (*charakter_id_cursor != -1) {
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					ch_StartMovement(
						*charakter_id_cursor,
						lager->entity_id.s32,
						eingang->entity_id.s32,
						0,
						0,
						"Entdeckt"
					);
				}
			}
		}
		aktion->action_state = -1;
		break;
	}
	case 5: {
		int beute;
		float chance;

		gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
		lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
		if (lager != 0) {
			auftraggeber = gm_LookupEntityRecordById(EINBRUCH_SLOT(lager->slot_index.u16)->entity_id.s32);
		}
		if (gebaeude == 0 || auftraggeber == 0) {
			aktion->action_state = -1;
			break;
		}
		besitzer = EINBRUCH_SLOT(gebaeude->slot_index.u16);
		if (besitzer == 0) {
			aktion->action_state = -1;
			break;
		}
		if (lager != 0) {
			eingang = gm_SetupEntityQuery((char*) lager);
			versteck = gm_QueryEntities(lager->object_list_head.s32, 2, 6, 0, 0x116);
			charakter_id_cursor = &aktion->first_actor_entity_id;
			for (anzahl = 0; anzahl < 8; anzahl++) {
				if (*charakter_id_cursor == -1) {
					charakter_id_cursor++;
					continue;
				}
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					ch_StartMovement(
						*charakter_id_cursor,
						lager->entity_id.s32,
						eingang->entity_id.s32,
						0,
						0,
						"Einbruch"
					);
					einbrecher_zahl++;
					gm_GetScaledEntitySkill((char*) einbrecher, 2);
					ASSIGN_ACTION_SLOT(lager, 0, einbrecher->entity_index.u16, 0);
				}
				charakter_id_cursor++;
			}
			loot_container = gm_QueryEntities(lager->object_list_head.s32, 1, 0, 0xca);
			while (loot_container != 0) {
				if (*(int*) ((char*) loot_container + 0x2a) == gebaeude->entity_id.s32) {
					break;
				}
				loot_container = gm_NextEntityQueryMatch();
			}
			if (loot_container != 0) {
				chance = loot_container->f_37 * 0.01;
			}
			else {
				chance = 0.0f;
			}
			if (0.001f > chance) {
				chance = 0.001f;
			}
			{
				float schutz;

				besitzer = EINBRUCH_SLOT(gebaeude->slot_index.u16);
				schutz = gm_GetBuildingTechEffect((char*) gebaeude, 7, 1) * 0.01f;
				beute = gm_RandomFloat01() < (chance = chance - schutz * 0.35);
			}
		}
		else {
			beute = 0;
		}
		if (he_HasNoActiveAction0x62((char*) gebaeude) == 0) {
			beute = 0;
		}
		gm_TryRecordCrime(
			0x17,
			1,
			EINBRUCH_SLOT(lager->slot_index.u16)->entity_id.s32,
			besitzer->entity_id.s32,
			gebaeude->entity_id.s32
		);
		if (beute != 0) {
			char beute_summe_buf[0x400] = "";
			char beute_zeile_buf[0x100];
			OBJECT_INSTANCE* truhe;
			OBJECT_INSTANCE* ware;
			ENTITY_TABLE_ENTRY* tabelle;
			int wert[4];

			gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
			truhe = gm_QueryEntities(gebaeude->object_list_head.s32, 2, 6, 0, 0x2a);
			gm_EvalEntityInventoryValue((char*) gebaeude, wert);
			beute = wert[0];
			beute = (gm_RandomMod(0x32) * 0.001f + 1.0) * beute;
			beute = (gm_GetBuildingTechEffect((char*) lager, 1, 1) * 0.0025f + 1.0f) * beute;
			beute = beute < 0 ? 0 : beute;
			io_FormatTextBuffer(beute_zeile_buf, (int) "$Z%T$A", beute);
			strcat(beute_summe_buf, beute_zeile_buf);
			cm_RequestTransferCurrencyNoKill(
				auftraggeber->entity_id.s32,
				besitzer->entity_id.s32,
				gm_ActiveTownIndex,
				beute
			);
			cm_BeginPacketFieldDelta((char*) lager, lager->entity_id.s32);
			cm_AppendPacketFieldValue(4, 1, 0x69, &beute);
			cm_RequestChangeAttribute();
			if (truhe != 0) {
				if (versteck != 0) {
					ware = gm_QueryEntities(truhe->children, 1, 5);
					while (ware != 0) {
						int menge;

						if (gm_RandomMod(0x64) <= 0x32 || ware->type.u16 == 0x1c7 || ware->type.u16 == 0x1c4 ||
							ware->type.u16 == 0x1c5 || ware->type.u16 == 0x1c6 || ware->type.u16 == 0x2af ||
							ware->type.u16 == 0x2b0 || ware->type.u16 == 0x1c1 || ware->type.u16 == 0x1c2 ||
							ware->type.u16 == 0x1c3) {
							ware = gm_NextEntityQueryMatch();
							continue;
						}
						menge = gm_GetMsgField((char*) truhe, (char*) ware) * (einbrecher_zahl * 0.1);
						if (menge < 1) {
							menge = 1;
						}
						sprintf(
							beute_zeile_buf,
							"%i %s$A",
							menge,
							*(char**) (ware->type.u16 * 8 + (int) &txt_TextEntries[TXT_OBJEKT_NAMES])
						);
						strcat(beute_summe_buf, beute_zeile_buf);
						cm_SendSellObjekt(
							versteck->entity_id.s32,
							truhe->entity_id.s32,
							ware->type.u16,
							menge,
							gm_ActiveTownIndex,
							0
						);
						beute = gm_GetSeasonPrice(ware->type.u16, gm_ActiveTownIndex) * menge + beute;
						ware = gm_NextEntityQueryMatch();
					}
				}
				else {
					strcpy(beute_summe_buf, *(char**) EINBRUCH_EMPTY_LOOT_TEXT);
				}
			}
			tabelle = gm_GetEntityTableEntry((char*) auftraggeber);
			if (tabelle != 0) {
				tabelle->f_14 += beute;
			}
			lager->round_activity_value += beute;
			if (auftraggeber->entity_state.c == 6 || auftraggeber->entity_state.c == 7) {
				io_FormatTextBuffer(nachricht_buf, 0x19e6, 0x19c1, besitzer->entity_index.u16, gebaeude);
				strcat(nachricht_buf, beute_summe_buf);
				he_MessageBoxQuickjump(
					auftraggeber->entity_id.s32,
					auftraggeber->entity_id.s32,
					nachricht_buf,
					1,
					0x5f0,
					gebaeude->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_74"
				);
			}
			if (besitzer->entity_state.c == 6 || besitzer->entity_state.c == 7) {
				io_FormatTextBuffer(nachricht_buf, 0x19e8, gebaeude, beute);
				he_MessageBoxQuickjump(
					besitzer->entity_id.s32,
					besitzer->entity_id.s32,
					nachricht_buf,
					0,
					0x5f0,
					gebaeude->entity_id.s32,
					-1,
					0,
					"_NACHRICHTEN_HS_27"
				);
			}
		}
		else {
			gebaeude = gm_StartFilteredEntitySearch(1, 1, aktion->f_ac.s32);
			if (gebaeude != 0) {
				if (auftraggeber->entity_state.c == 6 || auftraggeber->entity_state.c == 7) {
					io_FormatTextBuffer(nachricht_buf, 0x19e7, besitzer->entity_index.u16, gebaeude, 0x19c1);
					he_MessageBoxQuickjump(
						auftraggeber->entity_id.s32,
						auftraggeber->entity_id.s32,
						nachricht_buf,
						1,
						0x5f0,
						gebaeude->entity_id.s32,
						-1,
						0,
						"_NACHRICHTEN_HS_75"
					);
				}
				if (besitzer->entity_state.c == 6 || besitzer->entity_state.c == 7) {
					io_FormatTextBuffer(nachricht_buf, 0x19e9, gebaeude);
					he_MessageBoxQuickjump(
						besitzer->entity_id.s32,
						besitzer->entity_id.s32,
						nachricht_buf,
						1,
						0x5f0,
						gebaeude->entity_id.s32,
						-1,
						0,
						0
					);
				}
			}
		}
		if (loot_container != 0) {
			lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
			if (lager != 0) {
				cm_SendRemoveLinkedObject(lager->entity_id.s32, -1, loot_container->entity_id.s32);
			}
		}
		he_FreeAction(aktions_rec);
		break;
	}
	case -2:
	case -1:
		lager = gm_StartFilteredEntitySearch(1, 1, aktion->f_b0);
		if (lager != 0) {
			eingang = gm_SetupEntityQuery((char*) lager);
		}
		charakter_id_cursor = &aktion->first_actor_entity_id;
		for (anzahl = 0; anzahl < 8; anzahl++, charakter_id_cursor++) {
			if (*charakter_id_cursor != -1) {
				einbrecher = gm_LookupEntityRecordById(*charakter_id_cursor);
				if (einbrecher != 0) {
					cm_SendCancelCharacterActions(*charakter_id_cursor);
					if (lager != 0 && eingang != 0) {
						ch_StartMovement(
							*charakter_id_cursor,
							lager->entity_id.s32,
							eingang->entity_id.s32,
							0,
							0,
							"Einbruch"
						);
					}
					else {
						ch_StartMovement(*charakter_id_cursor, -1, -1, 0, 0, "Einbruch");
					}
					ASSIGN_ACTION_SLOT(0, 0, einbrecher->entity_index.u16, 0);
				}
			}
		}
		he_FreeAction(aktions_rec);
		break;
	}
}
