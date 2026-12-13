#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

#include <string.h>
#pragma pack(push, 1)

/* SIZE 0x29 */
typedef struct {
	unsigned char office;
	int id;
	char pad5[0x22];
	unsigned short slot;
} Player;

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
void cm_SendCopyEntityData(Msg*);
int cm_SendSetGebBesitzer(int, int, int);
int cm_RequestAssignWorker(unsigned char*, int, int, int);
int cm_RequestCreateGeb(int, int, char*, float*);
void gm_UpdateEconomyStats(void);
int gm_FindNextFilteredEntity(void);
int gm_StartFilteredEntitySearch(int, ...);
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
#if defined(REBREW_GOLDDE)
#define ENTITY_SLOTS_END_ID 0x802142
#elif defined(REBREW_GOLD)
#define ENTITY_SLOTS_END_ID 0x7d5f82
#else
#define ENTITY_SLOTS_END_ID 0x85a0a2
#endif
/* ADDRESS: GOLDTL 0x00512ee0 */
/* ADDRESS: GOLDDE 0x004fda80 */
void gm_InitStartingEntitiesAndRelations(void)
{
	int i;
	int total = 0;
	int inner;
	char kinds[34] = {0, 0, 3, 0, 1, 1, 0, 1, 1, 1, 0, 2, 2, 2, 1, 0, 2,
					  1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 3, 3, 1, 0, 1, 1, 0};
	char* e;
	char* f;
	Player* p;
	BUILDING_PROTOTYPE* o;
	int j;
	int k;
	int h;
	int q;
	int res;
	int done;
	int outer;
	int count;
	unsigned int kind;
	unsigned short slot;
	{
		int counts[34];
		char path[16];
		int handles[16];
		int found[8];
		char name[96];
		int list[128];
		float pos3[3];

		memset(counts, 0, sizeof(counts));
		memset(found, 0, sizeof(found));
		memset(handles, 0, sizeof(handles));
		e = gm_EntitySlotTable + 2;
		while (1) {
			if (total >= 8) {
				break;
			}
			if (*(unsigned short*) (e - 2) != 0xffff && (*e == 6 || *e == 7 || *e == 5)) {
				found[total] = (int) (e - 2);
				total++;
			}
			e += sizeof(ENTITY_RECORD);
			if ((int) e >= ENTITY_SLOTS_END_ID) {
				break;
			}
		}
		for (count = 0; count < total; count++) {
			e = (char*) found[count];
			if (e == 0) {
				continue;
			}
			if (!(*(unsigned char*) (e + 2) == 6 || *(unsigned char*) (e + 2) == 7 || *(unsigned char*) (e + 2) == 5)) {
				continue;
			}
			done = 0;
			inner = 0;
			do {
				if (done) {
					break;
				}
				p = (Player*) (lpGebaeudeINST + inner);
				if (p->office != 0 && p->slot == 0xffff) {
					o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office];
					for (j = 0; j < 6; j++) {
						if (o->worker_kind[j] != 0 && o->worker_kind[j] == *(unsigned char*) (e + 0x164)) {
							h = cm_SendSetGebBesitzer(p->id, *(int*) (e + 4), *(int*) (e + 4));
							while (cm_GetCommandStatus(h) == 0) {
								cm_StepCommandQueue();
							}
							init_SetupBetriebWorkers((unsigned char*) p);
							done = 1;
							counts[o->category]++;
							break;
						}
					}
				}
				inner += 0xa9;
			} while (inner < 0xa900);
			if (!done) {
				kind = gm_JobToBuildingType(*(unsigned char*) (e + 0x164));
				if (lc_GetBauplatzPrefix(kind, name) &&
					(res = d3_CollectUnusedSceneObjects(name, (char**) list)) != 0) {
					for (j = 0; j < res; j++) {
						if (list[j]) {
							break;
						}
					}
					d3_TransformPoint((char*) list[j], (char*) (list[j] + 0x4c), path);
					d3_ComputeObjectYawToTarget(pos3, list[j]);
					h = cm_RequestCreateGeb(*(int*) (e + 4), kind, path, pos3);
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
		for (count = 0; count < total; count++) {
			e = (char*) found[count];
			if (e == 0) {
				continue;
			}
			h = gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) e);
			if (h && gm_CheckEntityType((unsigned char*) h)) {
				h = 0;
			}
			if (*(unsigned char*) (e + 2) != 5 && *(unsigned char*) (e + 2) != 4) {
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
					q = gm_StartFilteredEntitySearch(2, 0, 4, 4, 0xffff);
					if (!q) {
						q = gm_StartFilteredEntitySearch(2, 0, 5, 4, 0xffff);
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
				q = gm_StartFilteredEntitySearch(2, 0, 5, 4, 0xffff);
				if (!q) {
					q = gm_StartFilteredEntitySearch(2, 0, 4, 4, 0xffff);
					if (!q) {
						break;
					}
				}
			}
			cm_RequestSetWohnsitz(*(int*) (e + 4), *(int*) (q + 1));
			h = cm_SendSetGebBesitzer(*(int*) (q + 1), *(int*) (e + 4), *(int*) (e + 4));
			while (cm_GetCommandStatus(h) == 0) {
				cm_StepCommandQueue();
			}
		}

		d2_SetProgressPercent(0, 0x5a);
		for (k = 0xb; k <= 0xd; k++) {
			e = (char*) gm_StartFilteredEntitySearch(2, 4, 0xffff, 5, k);
			if (e == 0) {
				continue;
			}
			count = gm_CalculateGebaeudeValue((unsigned char*) e, 100);
			cm_BeginPacketFieldDelta(e, *(int*) (e + 1));
			cm_AppendPacketFieldDelta(4, 1, 0x65, (char*) &count);
			count = count * 2;
			cm_AppendPacketFieldDelta(4, 1, 0x69, (char*) &count);
			cm_RequestChangeAttribute();
			o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e];
			cm_SendSetGebBesitzer(*(int*) (e + 1), *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
			cm_RequestAssignWorker(
				(unsigned char*) e,
				1,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e].role_230,
				o->worker_kind[0]
			);
			cm_RequestAssignWorker(
				(unsigned char*) e,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e].role_22f,
				0
			);
			cm_RequestAssignWorker(
				(unsigned char*) e,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e].role_22f,
				0
			);
			cm_SendSellObjekt(*(int*) (e + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
			counts[k]++;
		}

		d2_SetProgressPercent(0, 0x5f);
		e = (char*) gm_StartFilteredEntitySearch(2, 4, 0xffff, 5, 0x10);
		if (e) {
			o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e];
			h = cm_RequestAssignWorker(
				(unsigned char*) e,
				2,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e].role_230,
				0x2d
			);
			while (cm_GetCommandStatus(h) == 0) {
				cm_StepCommandQueue();
			}
			h = *(int*) (cm_GetCommandResult(h) + 4);
			cm_SendSetGebBesitzer(*(int*) (e + 1), h, h);
			cm_RequestAssignWorker(
				(unsigned char*) e,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e].role_22f,
				0
			);
			cm_RequestAssignWorker(
				(unsigned char*) e,
				0,
				((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) e].role_230,
				0
			);
			cm_SendSellObjekt(*(int*) (e + 1), -1, 0x135, 1, gm_ActiveTownIndex, 0);
			counts[0x10]++;
		}

		if (gm_DebugSetupLogFlag) {
			outer = 0;
			for (count = 0; count < 0xa900; count += 0xa9) {
				p = (Player*) (lpGebaeudeINST + count);
				if (p->office == 0 || p->slot != 0xffff) {
					continue;
				}
				o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office];
				kind = o->category;
				if (kinds[kind] != 1 || counts[kind] >= 2) {
					continue;
				}
				res = 0;
				cm_BeginCommandSync();
				for (j = 5; j >= 0; j--) {
					if (o->worker_kind[j]) {
						res = o->worker_kind[j];
						break;
					}
				}
				h = cm_RequestAssignWorker(
					(unsigned char*) p,
					2,
					((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office].role_230,
					res
				);
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
				q = cm_GetCommandResult(h);
				cm_SendSetGebBesitzer(p->id, *(int*) (q + 4), *(int*) (q + 4));
				cm_RequestMoveCredits(
					*(int*) (q + 4),
					-1,
					gm_ActiveTownIndex,
					gm_ConvertUnitsToAmount(3000, gm_ActiveTownIndex)
				);
				if (outer < 0x10) {
					handles[outer] = q;
					outer++;
				}
				if (o->category != 9 && o->category != 5) {
					if (o->category != 4 && o->category != 0x10 && o->category != 0x13) {
						cm_RequestAssignWorker((unsigned char*) p, 0, o->role_22f, 0);
					}
					else {
						cm_RequestAssignWorker((unsigned char*) p, 0, o->role_22f, 0);
						cm_RequestAssignWorker((unsigned char*) p, 0, o->role_230, 0);
					}
				}
				cm_SendSellObjekt(p->id, -1, 0x135, 1, gm_ActiveTownIndex, 0);
				if (o->category == 5) {
					cm_RequestMoveCredits(
						*(int*) (q + 4),
						-1,
						gm_ActiveTownIndex,
						gm_ConvertUnitsToAmount(6000, gm_ActiveTownIndex)
					);
				}
				init_Betrieb((unsigned char*) p);
				cm_EndCommandSync();
				counts[kind]++;
			}
			while (cm_AreQueuedCommandsDone() == 0) {
				cm_FlushCommandQueue();
				cm_PollCommandQueue();
				cm_ExecCommand();
			}
			for (i = 0; i < outer; i++) {
				e = (char*) handles[i];
				if (e == 0) {
					continue;
				}
				h = gm_StartFilteredEntitySearch(1, 4, *(unsigned short*) e);
				if (h == 0 || gm_CheckEntityType((unsigned char*) h) != 0) {
					q = gm_StartFilteredEntitySearch(2, 0, 5, 4, 0xffff);
					if (!q) {
						q = gm_StartFilteredEntitySearch(2, 0, 4, 4, 0xffff);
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
				cm_RequestSetWohnsitz(*(int*) (e + 4), *(int*) (q + 1));
				h = cm_SendSetGebBesitzer(*(int*) (q + 1), *(int*) (e + 4), *(int*) (e + 4));
				while (cm_GetCommandStatus(h) == 0) {
					cm_StepCommandQueue();
				}
			}
			goto handles_done;
		release_handles:
			for (; i < outer; i++) {
				e = (char*) handles[i];
				if (e) {
					cm_RequestMoveCredits(*(int*) (e + 4), -1, gm_ActiveTownIndex, gm_GetTypeProductValue(4));
				}
			}
		handles_done:;
		}
	}
	{
		Msg msg;

		cm_BeginCommandSync();
		slot = 0xffff;
		for (inner = 0; inner < 0xa900; inner += 0xa9) {
			p = (Player*) (lpGebaeudeINST + inner);
			o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office];
			if (p->slot != slot) {
				kind = o->category;
				if (kinds[kind] == 2 || kinds[kind] == 1) {
					e = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[p->slot];
					if (*(unsigned char*) (e + 2) == 5 || *(unsigned char*) (e + 2) == 4) {
						if (gm_DebugSetupLogFlag) {
							if (o->category != 9 && o->category != 5) {
								if (o->category != 4 && o->category != 0x10 && o->category != 0x13) {
									cm_RequestAssignWorker((unsigned char*) p, 0, o->role_22f, 0);
								}
								else {
									cm_RequestAssignWorker((unsigned char*) p, 0, o->role_22f, 0);
									cm_RequestAssignWorker((unsigned char*) p, 0, o->role_230, 0);
								}
							}
							cm_RequestAssignWorker(
								(unsigned char*) p,
								1,
								((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office].role_230,
								((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office].worker_kind[0]
							);
							cm_SendSellObjekt(p->id, -1, 0x135, 1, gm_ActiveTownIndex, 0);
							init_Betrieb((unsigned char*) p);
						}
						continue;
					}
				}
			}
			if (kinds[o->category] == 0 && p->slot == slot) {
				cm_SendSetGebBesitzer(p->id, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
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
		e = (char*) gm_StartFilteredEntitySearch(1, 6);
		while (e) {
			if (*(short*) (e + 0x25) == (short) slot && *e != 'E' && *e != 'D' && *e != 'F') {
				msg.b4 = 0x1b;
				msg.f8 = *(int*) (gm_CityEntity + 4);
				msg.fc = slot;
				msg.b36 = 2;
				msg.f58 = *(int*) (e + 1);
				msg.f5c = gm_CalculateGebaeudeValue((unsigned char*) e, e[0x5c]);
				cm_SendSetGebBesitzer(*(int*) (e + 1), *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
				cm_SendCopyEntityData(&msg);
			}
			e = (char*) gm_FindNextFilteredEntity();
		}
		if (gm_SelectedMissionIndex == 5) {
			k = 0;
			e = gm_EntitySlotTable + 2;
			do {
				if (*e == 6) {
					break;
				}
				e += sizeof(ENTITY_RECORD);
				k++;
			} while ((int) e < ENTITY_SLOTS_END_ID);
			memset(&msg, 0, sizeof(msg));
			msg.b4 = 0x4c;
			msg.f8 = *(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[k].entity_id);
			msg.fc = msg.f8;
			msg.f10 = 0;
			msg.f14 = 0;
			msg.pos = gm_GameTime;
			msg.b36 = 1;
			cm_SendCopyEntityData(&msg);
		}
		he_EnsureAction0x6d();
		he_EnsureAction0x6b();
		he_EnsureAction0x7a();
		he_EnsureCityBuilding0x2bActions();
		outer = 0;
		e = gm_EntitySlotTable + 2;
		while ((int) e < ENTITY_SLOTS_END_ID - (int) sizeof(ENTITY_RECORD)) {
			if (*e == 6 || *e == 7 || *e == 5 || *e == 3 || *e == 4 || *e == 2) {
				total = 0;
				if (outer + 1 < 0x300) {
					f = e + sizeof(ENTITY_RECORD);
					do {
						if (*f == 6 || *f == 7 || *f == 5 || *f == 3 || *f == 4 || *f == 2) {
							cm_RequestCopyEntityData(
								*(int*) (e + 2),
								*(int*) (f + 2),
								(gm_RandomMod(0x40) & 0xffff) - 0x20,
								0
							);
							res = cm_RequestCopyEntityData(
								*(int*) (f + 2),
								*(int*) (e + 2),
								(gm_RandomMod(0x40) & 0xffff) - 0x20,
								0
							);
							total += 2;
							while (res != -1 && total % 10 == 0 && cm_GetCommandStatus(res) == 0) {
								cm_StepCommandQueue();
							}
						}
						f += sizeof(ENTITY_RECORD);
					} while ((int) f < ENTITY_SLOTS_END_ID);
				}
			}
			e += sizeof(ENTITY_RECORD);
			outer++;
		}
	}
}
