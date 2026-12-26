/* AI: hourly decisions of a master thief: supplies, burglary, attack, kidnapping or pickpocketing. */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/goods_plan.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/aemter.h"
#endif

#include <stdio.h>
#include <string.h>
typedef struct AI_THIEF_ACTION_MSG {
	int f0;                     /* 0x00 */
	unsigned char message_type; /* 0x04 */
	char pad5[3];
	int owner_entity_id;         /* 0x08 */
	int home_building_entity_id; /* 0x0c */
	char pad10[0x18];
	int game_time;                      /* 0x28 */
	int game_time_hour;                 /* 0x2c */
	int game_time_slice;                /* 0x30 */
	unsigned short game_time_tail_word; /* 0x34 */
	unsigned char f36;                  /* 0x36 */
	char pad37[1];
	int candidate_entity_ids[8]; /* 0x38 */
	int f58;                     /* 0x58 */
	int f5c;                     /* 0x5c */
	int f60;                     /* 0x60 */
	char pad64[0x1c];
	int f80; /* 0x80 */
	char pad84[0x74];
} AI_THIEF_ACTION_MSG; /* SIZE 0xf8 */
extern pos14_7f4c00 gm_GameTime;
extern char* lpObjektePROT;
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned short* gm_CityEntity;

extern CRIME_GRID_CELL gm_CrimeGrid[9][8];

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_ResolveEntityById(int, OBJECT_INSTANCE**, int, int);
void ai_CollectGoodsResources(ENTITY_SLOT*, OBJECT_INSTANCE*);
void ai_PlanMeisterSupplies(ENTITY_SLOT*, OBJECT_INSTANCE*, int);
void ai_ArmMeisterWorkers(ENTITY_SLOT*, OBJECT_INSTANCE*);
void ai_MeisterCollectTrans(ENTITY_SLOT*);
int ai_MeisterTrade(ENTITY_SLOT*, OBJECT_INSTANCE*);
void ai_ManageMeisterWorkers(ENTITY_SLOT*);
void gm_TryAutoUpgradeBuildingSlots(OBJECT_INSTANCE*, ENTITY_SLOT*, int);
void ai_RequestAusbauUpgrade(OBJECT_INSTANCE*, ENTITY_SLOT*, int);
void ai_UpgradeMasterBuilding(ENTITY_SLOT*);
void ai_PickWorkersForTraining(ENTITY_SLOT*);
void ai_PostWorkerTraining(ENTITY_SLOT*);
void ai_CalcAngriff(ENTITY_SLOT*, int);
BUILDING_RECORD* gm_SearchTable67(int);
int gm_PosToStatsGrid(int, int*, int*);
int gm_CalcOwnerAndStockValue(BUILDING_RECORD*, int);
int gm_AccumulateTyped2(ENTITY_SLOT*);
int gm_CheckEntityType(BUILDING_RECORD*);
int gm_GetBuildingTypeCategory(unsigned int);
int he_HasNoActiveAction0x62(BUILDING_RECORD*);
void cm_SendCopyEntityData(AI_THIEF_ACTION_MSG*);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
unsigned short gm_RandomMod(int);
double gm_RandomFloat01(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
#define HOME ((BUILDING_RECORD*) meister->home_building.p)
#define MEISTER_NAME ((char*) &meister->f_30)

/* ADDRESS: GOLDTL 0x004813b0 */
/* ADDRESS: GOLDDETL 0x00470360 */
/* ADDRESS: GOLDDE 0x00481ef0 */
void ai_CalcMeisterDiebe(ENTITY_SLOT* meister)
{
	OBJECT_INSTANCE* objekt;
	OBJECT_INSTANCE* lager;
	OBJECT_INSTANCE* besitzer;
	BUILDING_RECORD* gebaeude;
	BUILDING_RECORD* ziel;
	BUILDING_PROTOTYPE* prototyp;
	HE_ACTION_RECORD* handlung;
	AI_THIEF_ACTION_MSG nachricht;
	char text_buf[0x400];
	float faktor;
	float max_faktor;
	float beste_wertung;
	float wert;
	int zentrum_x;
	int zentrum_y;
	int treffer;
	int summe;
	int auswahl;
	int ressourcen_zahl;
	int anzahl;
	int i;
	int j;

	lager = 0;
	for (objekt = gm_QueryEntities(HOME->object_list_head.s32, 2, 6, 0, 0x116); !lager && objekt;
		 objekt = gm_NextEntityQueryMatch()) {
		if (gm_ResolveEntityById(0, &besitzer, 0, objekt->parent_entity_id.s32) &&
			((OBJECT_PROTOTYPE*) lpObjektePROT)[besitzer->type.u16].kind == 2) {
			lager = objekt;
		}
	}
	if (lager) {
		ai_ProductionGoodsCount = 0;
		ai_ResourceRequestCount = 0;
		ai_CollectGoodsResources(meister, lager);
		ai_PlanMeisterSupplies(meister, lager, HOME->ai_budget_allowance);
		ai_ArmMeisterWorkers(meister, lager);
		if (ai_MeisterDebugState.owner == meister->home_building.p) {
			for (i = 0; ai_MeisterDebugState.tracked_count < 4 && i < ai_ResourceRequestCount; i++) {
				ai_MeisterDebugState.entries[ai_MeisterDebugState.tracked_count] = ai_ResourceRequests[i];
				ai_MeisterDebugState.tracked_count++;
			}
		}
		ai_MeisterCollectTrans(meister);
		ai_MeisterTrade(meister, lager);
	}
	ai_ManageMeisterWorkers(meister);
	gm_TryAutoUpgradeBuildingSlots(lager, meister, 10);
	ai_RequestAusbauUpgrade(lager, meister, 10);
	ai_UpgradeMasterBuilding(meister);
	if (gm_QueryEntities(HOME->object_list_head.s32, 2, 6, 0, 0x60)) {
		ai_PickWorkersForTraining(meister);
	}
	ai_PostWorkerTraining(meister);

	if ((unsigned short) gm_GameTime.b > 6 && ((unsigned short) gm_GameTime.b + meister->entity_id.u32) % 3 == 0) {
		if (meister->f_1b4.s32 & 0x20) {
			return;
		}
		meister->f_1b4.s32 |= 0x20;

		/* helpers at home, and those without a task */
		summe = 0;
		treffer = 0;
		for (i = 0; i < 768; i++) {
			if (ENTITIES[i].health.u8 > 0 && ENTITIES[i].entity_index.u16 != 0xffff &&
				ENTITIES[i].entity_state.u8 != 0xa && ENTITIES[i].home_building.p == meister->home_building.p &&
				ENTITIES[i].role_id.u8 && ENTITIES[i].character_instance.p &&
				*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
					((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
				summe++;
				if (!ENTITIES[i].f_17c.p) {
					treffer++;
				}
			}
		}
		if (ai_MeisterDebugState.owner == meister->home_building.p) {
			ai_MeisterHelperCount = treffer;
			if (meister->ai_target_entity_id != -1) {
				ai_MeisterAssignedEntityId = (int) gm_SearchTable67(meister->ai_target_entity_id);
			}
		}
		if (treffer < MIN(summe >> 1, summe - (summe >> 1))) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s hat gerade keine Leute...", MEISTER_NAME);
			return;
		}

		if (ENTITIES[HOME->slot_index.u16].entity_state.u8 != 6 &&
			ENTITIES[HOME->slot_index.u16].entity_state.u8 != 7) {
			if (gm_RandomFloat01() > 0.85 && treffer >= 3 && gm_GameTime.a >= 7 - gm_DifficultyLevel) {
				auswahl = 3;
			}
			else {
				auswahl = gm_RandomMod(3);
			}
		}
		else {
			auswahl = gm_RandomMod(2);
			if (auswahl && meister->ai_target_entity_id != -1 && gm_RandomMod(2)) {
				auswahl = 0;
			}
		}

		/* kidnapping is rare */
		if (auswahl == 1 && gm_RandomFloat01() < 0.95) {
			auswahl = 2;
		}

		/* burglary, or spying first */
		if (auswahl == 0) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte einbrechen", MEISTER_NAME);
			if (meister->ai_target_entity_id != -1) {
				ziel = gm_SearchTable67(meister->ai_target_entity_id);
				/* NOLINTBEGIN(bugprone-branch-clone): native clears target on null or same-town. */
				if (!ziel) {
					meister->ai_target_entity_id = -1;
				}
				else if (ziel->slot_index.u16 == HOME->slot_index.u16) {
					meister->ai_target_entity_id = -1;
				}
				/* NOLINTEND(bugprone-branch-clone) */
			}
			if (meister->ai_target_entity_id == -1) {
				max_faktor = 0.0f;
#if defined(REBREW_GOLD)
				zentrum_x = 0;
#endif
				for (zentrum_y = 0; zentrum_y < 8; zentrum_y++) {
					for (zentrum_x = 0; zentrum_x < 8; zentrum_x++) {
						wert = (unsigned short) gm_CrimeGrid[zentrum_x][zentrum_y].demand * 0.125f +
							   (unsigned short) gm_CrimeGrid[zentrum_x][zentrum_y].supply;
						if (!(max_faktor > wert)) {
							max_faktor = wert;
						}
					}
				}
				if (max_faktor == 0.0f) {
					max_faktor = 1.0f;
				}
				ziel = 0;
				for (i = 0, gebaeude = (BUILDING_RECORD*) lpGebaeudeINST; i < 256; i++, gebaeude++) {
					if (gebaeude->type.u8) {
						prototyp = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[gebaeude->type.u8];
						if (gebaeude->slot_index.u16 != HOME->slot_index.u16 && gebaeude->slot_index.u16 != 0xffff &&
							!(gebaeude->state_flags.u8[0] & 1) && gebaeude->slot_index.u16 != *gm_CityEntity &&
							!gm_CheckEntityType(gebaeude) && prototyp->category != 0x21 &&
							he_HasNoActiveAction0x62(gebaeude)) {
							if (gebaeude->scene_object.p &&
								gm_PosToStatsGrid(gebaeude->scene_object.s32 + 0x4c, &zentrum_x, &zentrum_y)) {
								faktor = 1.0f -
										 ((unsigned short) ((CRIME_GRID_CELL*) gm_CrimeGrid)[zentrum_y + zentrum_x * 8]
												  .demand *
											  0.125f +
										  (unsigned short) ((CRIME_GRID_CELL*) gm_CrimeGrid)[zentrum_y + zentrum_x * 8]
											  .supply) /
											 max_faktor;
							}
							else {
								faktor = 0.0f;
							}
							faktor = (8.0f - gm_GetBuildingProtLevel((unsigned char*) gebaeude)) * faktor * 0.5;
							faktor = gm_RandomMod(100) * faktor * 0.01;
							/* NOLINTNEXTLINE(bugprone-branch-clone): native keeps both stores. */
							if (!ziel) {
								beste_wertung = faktor;
								ziel = gebaeude;
							}
							else if (
								gm_CalcOwnerAndStockValue(gebaeude, lager != 0) * faktor >
								gm_CalcOwnerAndStockValue(ziel, lager != 0) * beste_wertung
							) {
								beste_wertung = faktor;
								ziel = gebaeude;
							}
						}
					}
				}
				if (ziel) {
					meister->ai_target_entity_id = ziel->entity_id.s32;
				}
				else {
					meister->ai_target_entity_id = -1;
				}
			}
			if (ziel) {
				for (objekt = gm_QueryEntities(HOME->object_list_head.s32, 1, 0, 0xca); objekt;
					 objekt = gm_NextEntityQueryMatch()) {
					if (*(int*) ((char*) objekt + 0x2a) == ziel->entity_id.s32) {
						break;
					}
				}
				if (objekt &&
					(objekt->f_37 >= 0x5f || !((float) objekt->f_37 < gm_RandomMod(20) + objekt->f_36.u8 * 2.0f))) {
					handlung = he_StartHandlungSearch(2, 0, 0x40, 3, HOME->entity_id.s32);
					while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
						handlung = he_fn_Handlung();
					}
					if (!handlung) {
						handlung = he_StartHandlungSearch(2, 0, 0x3f, 3, HOME->entity_id.s32);
						while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
							handlung = he_fn_Handlung();
						}
					}
					if (!handlung) {
						sprintf(
							text_buf,
							"ai_CalcMeisterDiebe(): Meister %s bricht bei '%s' ein",
							MEISTER_NAME,
							&ziel->name_first_byte
						);
						memset(&nachricht, 0, sizeof(nachricht));
						nachricht.message_type = 0x3f;
						nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
						nachricht.home_building_entity_id = HOME->entity_id.s32;
						nachricht.game_time = gm_GameTime.a;
						nachricht.game_time_hour = gm_GameTime.b;
						nachricht.game_time_slice = gm_GameTime.c;
						nachricht.game_time_tail_word = gm_GameTime.d;
						nachricht.f36 = 1;
						nachricht.f58 = ziel->entity_id.s32;
						nachricht.f5c = HOME->entity_id.s32;
						ressourcen_zahl = MIN(treffer, 8);
						anzahl = 0;
						for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
							if (ENTITIES[i].entity_index.u16 != 0xffff &&
								ENTITIES[i].home_building.p == meister->home_building.p && ENTITIES[i].role_id.u8 &&
								!ENTITIES[i].f_17c.p && ENTITIES[i].character_instance.p &&
								*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
									((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
								nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
								anzahl++;
							}
						}
						for (; anzahl < 8; anzahl++) {
							nachricht.candidate_entity_ids[anzahl] = -1;
						}
						if (nachricht.candidate_entity_ids[0] == -1) {
							return;
						}
						cm_SendCopyEntityData(&nachricht);
						meister->ai_target_entity_id = -1;
					}
					else {
						sprintf(
							text_buf,
							"ai_CalcMeisterDiebe(): Meister %s hat aber noch eine Spionage bei '%s' nicht beendet",
							MEISTER_NAME,
							&ziel->name_first_byte
						);
					}
					return;
				}
				handlung = he_StartHandlungSearch(2, 0, 0x40, 3, HOME->entity_id.s32);
				while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
					handlung = he_fn_Handlung();
				}
				if (!handlung) {
					handlung = he_StartHandlungSearch(2, 0, 0x3f, 3, HOME->entity_id.s32);
					while (handlung && handlung->f_ac.s32 != ziel->entity_id.s32) {
						handlung = he_fn_Handlung();
					}
				}
				if (!handlung) {
					sprintf(
						text_buf,
						"ai_CalcMeisterDiebe(): Meister %s spioniert bei '%s'",
						MEISTER_NAME,
						&ziel->name_first_byte
					);
					memset(&nachricht, 0, sizeof(nachricht));
					nachricht.message_type = 0x40;
					nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
					nachricht.home_building_entity_id = HOME->entity_id.s32;
					nachricht.game_time = gm_GameTime.a;
					nachricht.game_time_hour = gm_GameTime.b;
					nachricht.game_time_slice = gm_GameTime.c;
					nachricht.game_time_tail_word = gm_GameTime.d;
					nachricht.f36 = 1;
					nachricht.f58 = ziel->entity_id.s32;
					nachricht.f5c = HOME->entity_id.s32;
					ressourcen_zahl = MIN(treffer, 8);
					anzahl = 0;
					for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
						if (ENTITIES[i].entity_index.u16 != 0xffff &&
							ENTITIES[i].home_building.p == meister->home_building.p && ENTITIES[i].role_id.u8 &&
							!ENTITIES[i].f_17c.p && ENTITIES[i].character_instance.p &&
							*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
								((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
							nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
							anzahl++;
						}
					}
					for (; anzahl < 8; anzahl++) {
						nachricht.candidate_entity_ids[anzahl] = -1;
					}
					cm_SendCopyEntityData(&nachricht);
				}
				else {
					sprintf(
						text_buf,
						"ai_CalcMeisterDiebe(): Meister %s hat schon eine Spionage bei '%s' laufen",
						MEISTER_NAME,
						&ziel->name_first_byte
					);
				}
				return;
			}
			auswahl = 2;
		}

		/* attack */
		if (auswahl == 3) {
			ai_CalcAngriff(meister, treffer);
			auswahl = 2;
		}

		/* kidnapping */
		if (auswahl == 1) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte entf\374hren", MEISTER_NAME);
			max_faktor = 0.0f;
			for (zentrum_y = 0; zentrum_y < 8; zentrum_y++) {
				for (zentrum_x = 0; zentrum_x < 8; zentrum_x++) {
					wert = (unsigned short) gm_CrimeGrid[zentrum_x][zentrum_y].demand * 0.125f +
						   (unsigned short) gm_CrimeGrid[zentrum_x][zentrum_y].supply;
					if (!(max_faktor > wert)) {
						max_faktor = wert;
					}
				}
			}
			if (max_faktor == 0.0f) {
				max_faktor = 1.0f;
			}
			ziel = 0;
			for (i = 0, gebaeude = (BUILDING_RECORD*) lpGebaeudeINST; i < 256; i++, gebaeude++) {
				if (gebaeude->type.u8) {
					j = gm_GetBuildingTypeCategory(gebaeude->type.u8);
					if (gebaeude->slot_index.u16 != HOME->slot_index.u16 && gebaeude->slot_index.u16 != 0xffff &&
						!(gebaeude->state_flags.u8[0] & 1) && j != 3 && j != 5 && j != 0 &&
						(!ENTITIES[gebaeude->slot_index.u16].home_building.p ||
						 ((BUILDING_RECORD*) ENTITIES[gebaeude->slot_index.u16].home_building.p)->slot_index.u16 !=
							 HOME->slot_index.u16) &&
						ENTITIES[gebaeude->slot_index.u16].entity_state.u8 <= 7) {
						if (gebaeude->scene_object.p &&
							gm_PosToStatsGrid(gebaeude->scene_object.s32 + 0x4c, &zentrum_x, &zentrum_y)) {
							faktor = 1.0f - ((unsigned short) gm_CrimeGrid[zentrum_x][zentrum_y].demand * 0.125f +
											 (unsigned short) gm_CrimeGrid[zentrum_x][zentrum_y].supply) /
												max_faktor;
						}
						else {
							faktor = 0.0f;
						}
						faktor = gm_RandomMod(100) * faktor * 0.01;
						/* NOLINTNEXTLINE(bugprone-branch-clone): native keeps both stores. */
						if (!ziel) {
							beste_wertung = faktor;
							ziel = gebaeude;
						}
						else if (
							gm_AccumulateTyped2(&ENTITIES[gebaeude->slot_index.u16]) * faktor >
							gm_AccumulateTyped2(&ENTITIES[ziel->slot_index.u16]) * beste_wertung
						) {
							beste_wertung = faktor;
							ziel = gebaeude;
						}
					}
				}
			}
			if (gm_QueryEntities(HOME->object_list_head.s32, 1, 0, 0x65) && ziel && HOME->f_65.s32 == -1) {
				if (he_StartHandlungSearch(2, 0, 0x3c, 3, HOME->entity_id.s32)) {
					return;
				}
				sprintf(
					text_buf,
					"ai_CalcMeisterDiebe(): Meister %s entf\374hrt %s aus '%s'",
					MEISTER_NAME,
					(char*) &ENTITIES[ziel->slot_index.u16].f_30,
					&ziel->name_first_byte
				);
				memset(&nachricht, 0, sizeof(nachricht));
				nachricht.message_type = 0x3c;
				nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
				nachricht.home_building_entity_id = HOME->entity_id.s32;
				nachricht.game_time = gm_GameTime.a;
				nachricht.game_time_hour = gm_GameTime.b;
				nachricht.game_time_slice = gm_GameTime.c;
				nachricht.game_time_tail_word = gm_GameTime.d;
				nachricht.f36 = 1;
				nachricht.f58 = ENTITIES[ziel->slot_index.u16].entity_id.s32;
				nachricht.f5c = ziel->entity_id.s32;
				nachricht.f60 = HOME->entity_id.s32;
				ressourcen_zahl = MIN(treffer, gm_RandomMod(3) + 1);
				anzahl = 0;
				for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
					if (ENTITIES[i].entity_index.u16 != 0xffff &&
						ENTITIES[i].home_building.p == meister->home_building.p && ENTITIES[i].role_id.u8 &&
						!ENTITIES[i].f_17c.p && ENTITIES[i].character_instance.p &&
						*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
							((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
						nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
						anzahl++;
					}
				}
				for (; anzahl < 8; anzahl++) {
					nachricht.candidate_entity_ids[anzahl] = -1;
				}
				if (nachricht.candidate_entity_ids[0] == -1) {
					return;
				}
				cm_SendCopyEntityData(&nachricht);
				meister->ai_target_entity_id = -1;
				return;
			}
			auswahl = 2;
		}

		/* pickpocketing */
		if (auswahl > 1) {
			sprintf(text_buf, "ai_CalcMeisterDiebe(): Meister %s m\366chte Taschen dieben", MEISTER_NAME);
			memset(&nachricht, 0, sizeof(nachricht));
			nachricht.message_type = 0x61;
			nachricht.owner_entity_id = ENTITIES[HOME->slot_index.u16].entity_id.s32;
			nachricht.home_building_entity_id = HOME->entity_id.s32;
			nachricht.game_time = gm_GameTime.a;
			nachricht.game_time_hour = gm_GameTime.b;
			nachricht.game_time_slice = gm_GameTime.c;
			nachricht.game_time_tail_word = gm_GameTime.d;
			nachricht.f36 = 1;
			nachricht.f80 = ENTITIES[HOME->slot_index.u16].entity_id.s32;
			ressourcen_zahl = MIN(treffer, 8);
			anzahl = 0;
			for (i = 0; anzahl < ressourcen_zahl && i < 768; i++) {
				if (ENTITIES[i].entity_index.u16 != 0xffff && ENTITIES[i].home_building.p == meister->home_building.p &&
					ENTITIES[i].role_id.u8 && !ENTITIES[i].f_17c.p && ENTITIES[i].character_instance.p &&
					*(int*) (ENTITIES[i].character_instance.p + 0x2c) ==
						((BUILDING_RECORD*) ENTITIES[i].home_building.p)->entity_id.s32) {
					nachricht.candidate_entity_ids[anzahl] = ENTITIES[i].entity_id.s32;
					anzahl++;
				}
			}
			for (; anzahl < 8; anzahl++) {
				nachricht.candidate_entity_ids[anzahl] = -1;
			}
			if (nachricht.candidate_entity_ids[0] != -1) {
				cm_SendCopyEntityData(&nachricht);
			}
		}
	}
	else {
		meister->f_1b4.s32 &= ~0x20;
	}
}
