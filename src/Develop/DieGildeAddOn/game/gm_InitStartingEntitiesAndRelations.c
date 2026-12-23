#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <string.h>
#pragma pack(push, 1)

/* SIZE 0xa9 */
typedef struct {
	unsigned char office;
	int id;
	char pad5[0x20];
	unsigned short unk_25;
	unsigned short slot;
	char pad29[0x33];
	char condition;
	char pad5d[0x4c];
} Player;

/* SIZE 0xa9: the same record with the union-typed fields other files use */
typedef struct {
	unsigned char office;
	union {
		int s32;
		char* p;
	} id;
	char pad5[0x20];
	unsigned short unk_25;
	unsigned short slot;
	char pad29[0x33];
	union {
		char c;
		unsigned char u8;
	} condition;
	char pad5d[0x4c];
} Gebaeude;

/* SIZE 0x21c */
typedef struct {
	unsigned short slot;
	unsigned char type;
	char pad3;
	int id;
	char pad8[0x15c];
	unsigned char kind;
	char pad165[0xb7];
} Entity;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x222];
	unsigned char slots[6];
	char pad229[6];
	unsigned char f22f;
	unsigned char f230;
	char pad231[0x1c];
} Office;

/* SIZE 0xf8 */
typedef struct {
	int f0;
	unsigned char b4;
	char pad5[3];
	int f8;
	int fc;
	int f10;
	int f14;
	char pad18[0x10];
	pos14_7f4c00 pos;
	unsigned char b36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
} Msg;

#pragma pack(pop)

extern unsigned char* lpGebaeudePROT;
extern unsigned char* lpGebaeudeINST;
extern unsigned char* gm_CityEntity;
extern pos14_7f4c00 gm_GameTime;
extern unsigned char gm_ActiveTownIndex;
extern int gm_DebugSetupLogFlag;
extern signed char gm_SelectedMissionIndex;

int gm_RandomMod(int);
void d3_TransformPoint(char*, char*, char*);
int cm_GetCommandResult(int);
void cm_BeginPacketFieldDelta(char*, int);
int cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_PollCommandQueue(void);
int cm_ExecCommand(void);
void cm_RequestMoveCredits(int, int, char, int);
int cm_SendSellObjekt(int, int, short, int, char, int);
void cm_RequestChangeAttribute(void);
int cm_RequestCopyEntityData(int, int, int, int);
void cm_SendCopyEntityData(int packet);
int cm_SendSetGebBesitzer(int, int, int);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
int cm_RequestCreateGeb(int entity_id, int building_kind, char* position, float* rotation);
void gm_UpdateEconomyStats(void);
void* gm_FindNextFilteredEntity(void);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
int gm_FindNearestEligibleEntity(unsigned char*, int);
int gm_CheckEntityType(unsigned char*);
int gm_JobToBuildingType(int);
int gm_ConvertUnitsToAmount(int, char);
int gm_CalculateGebaeudeValue(unsigned char*, int);
int gm_GetTypeProductValue(int);
void amt_InitOfficeHolders(int);
void init_Betrieb(unsigned char*);
void init_SetupBetriebWorkers(unsigned char*);
void cm_StepCommandQueue(void);
void he_EnsureAction0x6d(void);
void he_EnsureAction0x6b(void);
void he_EnsureAction0x7a(void);
void he_EnsureCityBuilding0x2bActions(void);
int lc_GetBauplatzPrefix(int, char*);
int d3_CollectUnusedSceneObjects(char*, char**);
void d3_ComputeObjectYawToTarget(float*, int);

/* gm_EntitySlotTable + 0x65402: native compares against the folded constant. */
#if defined(REBREW_GOLDDETL)
#define ENTITY_SLOTS_END_ID 0x802142
#elif defined(REBREW_GOLD)
#define ENTITY_SLOTS_END_ID 0x7d5f82
#else
#define ENTITY_SLOTS_END_ID 0x85a0a2
#endif
/* ADDRESS: GOLDTL 0x00512ee0 */
/* ADDRESS: GOLDDETL 0x004fda80 */
/* ADDRESS: GOLDDE 0x0050f910 */
void gm_InitStartingEntitiesAndRelations(void)
{
	int i;
	int gesamt = 0;
	char kategorie_modus[34] = {0, 0, 3, 0, 1, 1, 0, 1, 1, 1, 0, 2, 2, 2, 1, 0, 2,
								1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 1, 0, 1, 1, 0};
	char* entity_zeiger;
	char* favor_zeiger;
	Player* player_building;
	BUILDING_PROTOTYPE* building_prototype;
	int j;
	int k;
	int h;
	int q;
	int res;
	int done;
	int outer;
	int building_instance_offset;
	int worker_kind;
	unsigned int building_kind;
	unsigned short resident_slot;
	{
		int building_counts_by_category[34];
		int initial_entity_records[8];
		int debug_created_worker_records[16];
		char path[16];
		char building_lot_prefix[96];
		int scene_object_candidates[128];
		float building_rotation[3];

		memset(building_counts_by_category, 0, sizeof(building_counts_by_category));
		memset(initial_entity_records, 0, sizeof(initial_entity_records));
		memset(debug_created_worker_records, 0, sizeof(debug_created_worker_records));
		entity_zeiger = gm_EntitySlotTable + 2;
		do {
			if (gesamt >= 8) {
				break;
			}
			if (*(unsigned short*) (entity_zeiger - 2) != 0xffff &&
				(*entity_zeiger == 6 || *entity_zeiger == 7 || *entity_zeiger == 5)) {
				initial_entity_records[gesamt] = (int) (entity_zeiger - 2);
				gesamt++;
			}
			entity_zeiger += sizeof(ENTITY_RECORD);
		} while ((int) entity_zeiger < ENTITY_SLOTS_END_ID);
		for (i = 0; i < gesamt; i++) {
			entity_zeiger = (char*) initial_entity_records[i];
			if (entity_zeiger == 0) {
				continue;
			}
			if (!(*(unsigned char*) (entity_zeiger + 2) == 6 || *(unsigned char*) (entity_zeiger + 2) == 7 ||
				  *(unsigned char*) (entity_zeiger + 2) == 5)) {
				continue;
			}
			done = 0;
			building_instance_offset = 0;
			do {
				if (done) {
					break;
				}
				player_building = (Player*) (lpGebaeudeINST + building_instance_offset);
				if (player_building->office != 0 && player_building->slot == 0xffff) {
					building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office];
					for (j = 0; j < 6; j++) {
						if (building_prototype->worker_kind[j] != 0 &&
							building_prototype->worker_kind[j] == *(unsigned char*) (entity_zeiger + 0x164)) {
							done = cm_SendSetGebBesitzer(
								player_building->id,
								*(int*) (entity_zeiger + 4),
								*(int*) (entity_zeiger + 4)
							);
							while (cm_GetCommandStatus(done) == 0) {
								cm_StepCommandQueue();
							}
							init_SetupBetriebWorkers((unsigned char*) player_building);
							done = 1;
							building_counts_by_category[building_prototype->category]++;
							break;
						}
					}
				}
				building_instance_offset += 0xa9;
			} while (building_instance_offset < 0xa900);
			if (!done) {
				building_kind = gm_JobToBuildingType(*(unsigned char*) (entity_zeiger + 0x164));
				if (lc_GetBauplatzPrefix(building_kind, building_lot_prefix) &&
					(res = d3_CollectUnusedSceneObjects(building_lot_prefix, (char**) scene_object_candidates)) != 0) {
					j = 0;
					while (j < res) {
						if (scene_object_candidates[j]) {
							break;
						}
						j++;
					}
					d3_TransformPoint(
						(char*) scene_object_candidates[j],
						(char*) (scene_object_candidates[j] + 0x4c),
						path
					);
					d3_ComputeObjectYawToTarget(building_rotation, scene_object_candidates[j]);
					h = cm_RequestCreateGeb(*(int*) (entity_zeiger + 4), building_kind, path, building_rotation);
					while (h != -1 && cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					h = cm_GetCommandResult(h);
					if (h) {
						init_SetupBetriebWorkers((unsigned char*) h);
					}
				}
			}
		}

		d2_SetProgressPercent(0, 0x55);
		for (i = 0; i < gesamt; i++) {
			entity_zeiger = (char*) initial_entity_records[i];
			if (entity_zeiger == 0) {
				continue;
			}
			h = (int) gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) entity_zeiger);
			if (h && gm_CheckEntityType((unsigned char*) h)) {
				h = 0;
			}
			if (*(unsigned char*) (entity_zeiger + 2) != 5 && *(unsigned char*) (entity_zeiger + 2) != 4) {
				if (h) {
					q = gm_FindNearestEligibleEntity((unsigned char*) h, 4);
					if (!q) {
						q = gm_FindNearestEligibleEntity((unsigned char*) h, 5);
						if (!q) {
							break;
						}
					}
				}
				else {
					q = (int) gm_StartFilteredEntitySearch(2, 0, 4, 4, 0xffff);
					if (!q) {
						q = (int) gm_StartFilteredEntitySearch(2, 0, 5, 4, 0xffff);
						if (!q) {
							break;
						}
					}
				}
			}
			else if (h) {
				q = gm_FindNearestEligibleEntity((unsigned char*) h, 5);
				if (!q) {
					q = gm_FindNearestEligibleEntity((unsigned char*) h, 4);
					if (!q) {
						break;
					}
				}
			}
			else {
				q = (int) gm_StartFilteredEntitySearch(2, 0, 5, 4, 0xffff);
				if (!q) {
					q = (int) gm_StartFilteredEntitySearch(2, 0, 4, 4, 0xffff);
					if (!q) {
						break;
					}
				}
			}
			cm_RequestSetWohnsitz(*(int*) (entity_zeiger + 4), *(int*) (q + 1));
			h = cm_SendSetGebBesitzer(*(int*) (q + 1), *(int*) (entity_zeiger + 4), *(int*) (entity_zeiger + 4));
			while (cm_GetCommandStatus(h) == 0) {
				cm_StepCommandQueue();
			}
		}

		d2_SetProgressPercent(0, 0x5a);
		for (k = 0xb; k <= 0xd; k++) {
			int building_value;

			entity_zeiger = (char*) gm_StartFilteredEntitySearch(2, 4, 0xffff, 5, k);
			if (entity_zeiger == 0) {
				continue;
			}
			building_value = gm_CalculateGebaeudeValue((unsigned char*) entity_zeiger, 100);
			cm_BeginPacketFieldDelta(entity_zeiger, *(int*) (entity_zeiger + 1));
			cm_AppendPacketFieldDelta(4, 1, 0x65, (char*) &building_value);
			building_value = building_value * 2;
			cm_AppendPacketFieldDelta(4, 1, 0x69, (char*) &building_value);
			cm_RequestChangeAttribute();
			building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger];
			cm_SendSetGebBesitzer(
				*(int*) (entity_zeiger + 1),
				*(int*) (gm_CityEntity + 4),
				*(int*) (gm_CityEntity + 4)
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				1,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_230,
				building_prototype->worker_kind[0]
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_22f,
				0
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_22f,
				0
			);
			cm_SendSellObjekt(*(int*) (entity_zeiger + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
			building_counts_by_category[k]++;
		}

		d2_SetProgressPercent(0, 0x5f);
		entity_zeiger = (char*) gm_StartFilteredEntitySearch(2, 4, 0xffff, 5, 0x10);
		if (entity_zeiger) {
			h = cm_RequestAssignWorker(
				(int) entity_zeiger,
				2,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_230,
				0x2d
			);
			while (cm_GetCommandStatus(h) == 0) {
				cm_StepCommandQueue();
			}
			h = *(int*) (cm_GetCommandResult(h) + 4);
			cm_SendSetGebBesitzer(*(int*) (entity_zeiger + 1), h, h);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_22f,
				0
			);
			cm_RequestAssignWorker(
				(int) entity_zeiger,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) entity_zeiger].role_230,
				0
			);
			cm_SendSellObjekt(*(int*) (entity_zeiger + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
			building_counts_by_category[0x10]++;
		}

		if (gm_DebugSetupLogFlag) {
			BUILDING_PROTOTYPE* building_prototype;

			i = 0;
			for (k = 0; k < 0x100; k++) {
				player_building = &((Player*) lpGebaeudeINST)[k];
				if (player_building->office == 0 || player_building->slot != 0xffff) {
					continue;
				}
				building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office];
				building_kind = building_prototype->category;
				if (kategorie_modus[building_kind] != 1 || building_counts_by_category[building_kind] >= 2) {
					continue;
				}
				favor_zeiger = (char*) &building_counts_by_category[building_kind];
				worker_kind = 0;
				cm_BeginCommandSync();
				{
					int s;

					for (s = 5; s >= 0; s--) {
						if (building_prototype->worker_kind[s] != 0) {
							worker_kind = building_prototype->worker_kind[s];
							break;
						}
					}
				}
				h = cm_RequestAssignWorker(
					(int) player_building,
					2,
					((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office].role_230,
					worker_kind
				);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				q = cm_GetCommandResult(h);
				cm_SendSetGebBesitzer(player_building->id, *(int*) (q + 4), *(int*) (q + 4));
				cm_RequestMoveCredits(
					*(int*) (q + 4),
					-1,
					gm_ActiveTownIndex,
					gm_ConvertUnitsToAmount(3000, gm_ActiveTownIndex)
				);
				if (i < 0x10) {
					debug_created_worker_records[i] = q;
					i++;
				}
				if (building_prototype->category != 9 && building_prototype->category != 5) {
					if (building_prototype->category != 4 && building_prototype->category != 0x10 &&
						building_prototype->category != 0x13) {
						cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
					}
					else {
						cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
						cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_230, 0);
					}
				}
				cm_SendSellObjekt(player_building->id, -1, 0x135, 1, gm_ActiveTownIndex, 0);
				if (building_prototype->category == 5) {
					cm_RequestMoveCredits(
						*(int*) (q + 4),
						-1,
						gm_ActiveTownIndex,
						gm_ConvertUnitsToAmount(6000, gm_ActiveTownIndex)
					);
				}
				init_Betrieb((unsigned char*) player_building);
				cm_EndCommandSync();
				(*(int*) favor_zeiger)++;
			}
			while (cm_AreQueuedCommandsDone() == 0) {
				cm_FlushCommandQueue();
				cm_PollCommandQueue();
				cm_ExecCommand();
			}
			for (outer = 0; outer < i; outer++) {
				entity_zeiger = (char*) debug_created_worker_records[outer];
				if (entity_zeiger == 0) {
					continue;
				}
				h = (int) gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) entity_zeiger);
				if (h == 0 || gm_CheckEntityType((unsigned char*) h) != 0) {
					q = (int) gm_StartFilteredEntitySearch(2, 0, 5, 4, 0xffff);
					if (!q) {
						q = (int) gm_StartFilteredEntitySearch(2, 0, 4, 4, 0xffff);
						if (!q) {
							goto release_handles;
						}
					}
				}
				else {
					q = gm_FindNearestEligibleEntity((unsigned char*) h, 5);
					if (!q) {
						q = gm_FindNearestEligibleEntity((unsigned char*) h, 4);
						if (!q) {
							goto release_handles;
						}
					}
				}
				cm_RequestSetWohnsitz(*(int*) (entity_zeiger + 4), *(int*) (q + 1));
				h = cm_SendSetGebBesitzer(*(int*) (q + 1), *(int*) (entity_zeiger + 4), *(int*) (entity_zeiger + 4));
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
			}
			goto handles_done;
		release_handles:
			for (; outer < i; outer++) {
				entity_zeiger = (char*) debug_created_worker_records[outer];
				if (entity_zeiger) {
					cm_RequestMoveCredits(
						*(int*) (entity_zeiger + 4),
						-1,
						gm_ActiveTownIndex,
						gm_GetTypeProductValue(4)
					);
				}
			}
		handles_done:;
		}
	}
	{
		Gebaeude* gebaeude;
		int n;

		cm_BeginCommandSync();
		for (gesamt = 0; gesamt < 0xa900; gesamt += 0xa9) {
			player_building = (Player*) (lpGebaeudeINST + gesamt);
			building_prototype = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office];
			resident_slot = player_building->slot;
			if (resident_slot != 0xffff) {
				if (kategorie_modus[building_prototype->category] == 2 ||
					kategorie_modus[building_prototype->category] == 1) {
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[resident_slot].entity_state == 5 ||
						((ENTITY_RECORD*) gm_EntitySlotTable)[resident_slot].entity_state == 4) {
						if (gm_DebugSetupLogFlag) {
							if (building_prototype->category != 9 && building_prototype->category != 5) {
								if (building_prototype->category != 4 && building_prototype->category != 0x10 &&
									building_prototype->category != 0x13) {
									cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
								}
								else {
									cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_22f, 0);
									cm_RequestAssignWorker((int) player_building, 0, building_prototype->role_230, 0);
								}
							}
							cm_RequestAssignWorker(
								(int) player_building,
								1,
								((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office].role_230,
								((BUILDING_PROTOTYPE*) lpGebaeudePROT)[player_building->office].worker_kind[0]
							);
							cm_SendSellObjekt(player_building->id, -1, 0x135, 1, gm_ActiveTownIndex, 0);
							init_Betrieb((unsigned char*) player_building);
						}
						continue;
					}
				}
			}
			if (kategorie_modus[building_prototype->category] == 0 && resident_slot == 0xffff) {
				cm_SendSetGebBesitzer(player_building->id, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
			}
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
		}
		amt_InitOfficeHolders(0);
		gm_UpdateEconomyStats();
		gebaeude = (Gebaeude*) gm_StartFilteredEntitySearch(1, 6);
		while (gebaeude) {
			if (gebaeude->unk_25 == 0xffff && gebaeude->office != 'E' && gebaeude->office != 'D' &&
				gebaeude->office != 'F') {
				char msg[0xf8];

				msg[4] = 0x1b;
				*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				*(int*) (msg + 0xc) = -1;
				msg[0x36] = 2;
				*(int*) (msg + 0x58) = gebaeude->id.s32;
				*(int*) (msg + 0x5c) = gm_CalculateGebaeudeValue((unsigned char*) gebaeude, gebaeude->condition.c);
				cm_SendSetGebBesitzer(
					gebaeude->id.s32,
					*(int*) (gm_CityEntity + 4),
					*(int*) (gm_CityEntity + 4)
				);
				cm_SendCopyEntityData((int) msg);
			}
			gebaeude = (Gebaeude*) gm_FindNextFilteredEntity();
		}
		if (gm_SelectedMissionIndex == 5) {
			char msg[0xf8];

			k = 0;
			entity_zeiger = gm_EntitySlotTable + 2;
			do {
				if (*entity_zeiger == 6) {
					break;
				}
				entity_zeiger += sizeof(ENTITY_RECORD);
				k++;
			} while ((int) entity_zeiger < ENTITY_SLOTS_END_ID);
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x4c;
			*(int*) (msg + 8) = *(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[k].entity_id);
			*(int*) (msg + 0xc) = *(int*) (msg + 8);
			*(int*) (msg + 0x10) = 0;
			*(int*) (msg + 0x14) = 0;
			*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
			msg[0x36] = 1;
			cm_SendCopyEntityData((int) msg);
		}
		he_EnsureAction0x6d();
		he_EnsureAction0x6b();
		he_EnsureAction0x7a();
		he_EnsureCityBuilding0x2bActions();
		for (i = 0; i < 0x2ff; i++) {
			entity_zeiger = gm_EntitySlotTable + i * sizeof(ENTITY_RECORD) + 2;
			if (*entity_zeiger == 6 || *entity_zeiger == 7 || *entity_zeiger == 5 || *entity_zeiger == 3 ||
				*entity_zeiger == 4 || *entity_zeiger == 2) {
				gesamt = 0;
				for (j = i + 1; j < 0x300; j++) {
					favor_zeiger = gm_EntitySlotTable + j * sizeof(ENTITY_RECORD) + 2;
					{
						if (*favor_zeiger == 6 || *favor_zeiger == 7 || *favor_zeiger == 5 || *favor_zeiger == 3 ||
							*favor_zeiger == 4 || *favor_zeiger == 2) {
						cm_RequestCopyEntityData(
							*(int*) (entity_zeiger + 2),
							*(int*) (favor_zeiger + 2),
							(gm_RandomMod(0x40) & 0xffff) - 0x20,
							0
						);
						res = cm_RequestCopyEntityData(
							*(int*) (favor_zeiger + 2),
							*(int*) (entity_zeiger + 2),
							(gm_RandomMod(0x40) & 0xffff) - 0x20,
							0
						);
						gesamt += 2;
						while (res != -1 && gesamt % 10 == 0 && cm_GetCommandStatus(res) == 0) {
							cm_StepCommandQueue();
						}
						}
					}
				}
			}
		}
	}
}
