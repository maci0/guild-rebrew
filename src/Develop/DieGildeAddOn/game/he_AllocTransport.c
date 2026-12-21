#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <math.h>
#include <stdio.h>
#if defined(REBREW_GOLD)
#define TRANSPORT_ENTITY_ID_BASE (gm_EntitySlotTable + 4)
#else
#define TRANSPORT_ENTITY_ID_BASE gm_EntityIdField
#endif

typedef struct TransportBuildingRow {
	unsigned char kind;
	char fields[0x24c];
} TransportBuildingRow;

typedef struct TransportStats {
	char fields[0xb0];
	int total;
	char* list;
} TransportStats;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_ResolveEntityById(void**, void**, void**, int);
int gm_CheckEntityType(unsigned char*);
char* gm_SearchTable67(int);
unsigned short gm_RandomMod(unsigned short);
void gm_AddTime(int*, int, int, int);
void d3_TransformPoint(char*, float*, float*);
void he_FreeAction(char*);
char* he_StartHandlungSearch(int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_RequestChangeBits(int, int, int, int, int);
int gm_GetBuildingTechEffect(unsigned char*, int, int);
int gm_CalcEntityInventoryStats(char*, void*);
void ReportClientMessage(const char*);

typedef struct Span14 {
	unsigned short x[2];
	unsigned short y[2];
	unsigned short z[2];
	unsigned short w;
} Span14;

/* ADDRESS: GOLD 0x00554f00 */
/* ADDRESS: GOLDDETL 0x005432e0 */
/* ADDRESS: GOLDTL 0x0055d0d0 */
/* ADDRESS: GOLDDE 0x00554cb0 */
void he_AllocTransport(char* action)
{
	OBJECT_INSTANCE* query;
	struct {
		BUILDING_RECORD* first;
		int found_second;
	} search;
	BUILDING_RECORD* second;
	BUILDING_RECORD* best;
	BUILDING_RECORD* p;
	char* rec;
	char* node;
	TransportStats stats;
	char nbuf[256];
	float f;
	float fbest;
	float distance;
	double dx, dy, dz;
	struct {
		float pnew[4];
		float pold[4];
	} points;
	int found_first;
	int i;
	int type;
	int v;
	int idx;

	found_first = 0;
	search.found_second = 0;
	((HE_ACTION_RECORD*) action)->f_e8 = -1;
	((HE_ACTION_RECORD*) action)->f_d4 = 0;
	*(Span14*) (action + 0x52) = *(Span14*) (action + 0x44);
	action[0xd0] = 0;
	*(Span14*) (action + 0x60) = *(Span14*) (action + 0x44);

	search.first = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
	if (search.first == 0) {
		he_FreeAction(action);
		return;
	}
	gm_ResolveEntityById(0, (void**) &query, 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (query == 0) {
		he_FreeAction(action);
		return;
	}
	second = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
	if (second == 0) {
		he_FreeAction(action);
		return;
	}

	idx = second->type.u8;
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx].category == 10 && query != 0 && (query->f_20.u8 & 1) != 0) {
		best = second;
		fbest = 1e8f;
		d3_TransformPoint(
			(char*) search.first->scene_object.s32,
			(float*) (search.first->scene_object.s32 + 0x4c),
			points.pold
		);
		p = gm_StartFilteredEntitySearch(1, 5, 10);
		if (p != 0) {
			do {
				d3_TransformPoint((char*) p->scene_object.s32, (float*) (p->scene_object.s32 + 0x4c), points.pnew);
				dx = (double) points.pnew[0] - points.pold[0];
				dy = (double) points.pnew[1] - points.pold[1];
				dz = (double) points.pnew[2] - points.pold[2];
				distance = sqrt(dz * dz + dy * dy + dx * dx);
				if (distance < fbest) {
					best = p;
					fbest = distance;
				}
				p = gm_FindNextFilteredEntity();
			} while (p != 0);
			if (best != second) {
				type = ((HE_ACTION_RECORD*) action)->f_f4;
				if (type != 0 && type != -1) {
					rec = he_StartHandlungSearch(1, 1, type);
					if (rec != 0) {
						for (i = 0; i < 3; i++) {
							node = rec + 0xb8 + i * 4;
							if (*(int*) (node + 0xc) == second->entity_id.s32) {
								*(int*) (node + 0xc) = best->entity_id.s32;
							}
							if (*(int*) node == second->entity_id.s32) {
								*(int*) node = best->entity_id.s32;
							}
						}
						if (*(int*) (rec + 0xb0) == second->entity_id.s32) {
							*(int*) (rec + 0xb0) = best->entity_id.s32;
						}
					}
				}
				((HE_ACTION_RECORD*) action)->f_b4.s32 = best->entity_id.s32;
				second = best;
			}
		}
	}

	if (gm_CheckEntityType((unsigned char*) search.first) != 0) {
		found_first = 1;
	}
	if (gm_CheckEntityType((unsigned char*) second) != 0) {
		search.found_second = 1;
	}

	if (found_first && !search.found_second) {
		((HE_ACTION_RECORD*) action)->f_c8.s32 = 2;
	}
	else if (!found_first) {
		if (search.found_second) {
			((HE_ACTION_RECORD*) action)->f_c8.s32 = 1;
		}
		else {
			((HE_ACTION_RECORD*) action)->f_c8.s32 = 3;
		}
	}
	else {
		((HE_ACTION_RECORD*) action)->f_c8.s32 = 4;
		if (search.first == second) {
			ReportClientMessage("he_AllocTransport(): Start and goal are the same!");
			he_FreeAction(action);
			return;
		}
	}

	((HE_ACTION_RECORD*) action)->f_b8 = second->f_30 + search.first->f_30;
	((HE_ACTION_RECORD*) action)->f_c4.s32 = search.first->entity_id.s32;
	action[0xd0] = 0;
	gm_AddTime((int*) (action + 0x52), 0, 0, 1);

	if (query != 0) {
		rec = gm_SearchTable67(query->f_1c.s32);
		idx = query->f_12.u8;
		node = query->scene_object;
		f = ((float) idx * 0.01f * 0.5 + 0.9);
		*(float*) (node + 0x1a0) = f;
		if (query->type.s16 == 0x136) {
			*(float*) (node + 0x1a0) = (f - 0.4);
		}
		else if (query->type.s16 == 0x135) {
			*(float*) (node + 0x1a0) = (f + 0.3);
		}
		if (rec != 0) {
			v = gm_GetBuildingTechEffect((unsigned char*) rec, 0x11, 1);
			f = (float) ((double) v * 0.01 + 1.0) * *(float*) (node + 0x1a0);
			*(float*) (node + 0x1a0) = f;
			*(float*) (action + 0xc0) = f;
		}
		query->f_13.u8 = query->f_13.u8 | 0x40;
		if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
			cm_RequestChangeBits(query->entity_id.s32, 0x13, 1, 0x40, 0);
		}
		*(int*) (((char*) query) + 0x24) = (int) action;
		((HE_ACTION_RECORD*) action)->f_10 = query->entity_id.s32;

		if ((query->f_20.u8 & 1) != 0) {
			gm_CalcEntityInventoryStats((char*) query, &stats);
			if (stats.total > 0) {
				((HE_ACTION_RECORD*) action)->f_cc.s32 = stats.total / 16000 + gm_RandomMod(2);
			}
			else {
				((HE_ACTION_RECORD*) action)->f_cc.s32 = 0;
			}
			((HE_ACTION_RECORD*) action)->f_cc.s32 =
				((HE_ACTION_RECORD*) action)->f_cc.s32 > 2 ? 2 : ((HE_ACTION_RECORD*) action)->f_cc.s32;
			if (((HE_ACTION_RECORD*) action)->f_cc.s32 != 0) {
				sprintf(
					nbuf,
					"he_AllocTransport(): master choose eskorte type %i",
					((HE_ACTION_RECORD*) action)->f_cc.s32
				);
				query->f_25.c[3] = action[0xcc];
				v = gm_CalcEscortCost(stats.total, query->f_25.c[3]);
				if ((((HE_ACTION_RECORD*) action)->flags.u8 & 2) != 0) {
					cm_RequestTransferCurrencyNoKill(
						-1,
						*(int*) (TRANSPORT_ENTITY_ID_BASE + ((HE_ACTION_RECORD*) action)->house * 0x21c),
						gm_ActiveTownIndex,
						v
					);
				}
			}
			else {
				query->f_25.c[3] = 0;
			}
		}

		((HE_ACTION_RECORD*) action)->pending_command_id = -1;
		((HE_ACTION_RECORD*) action)->f_ec = -1;
		return;
	}
	he_FreeAction(action);
}
