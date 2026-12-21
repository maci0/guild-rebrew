#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <math.h>
#include <string.h>
extern pos14_7f4c00 gm_GameTime;

BUILDING_RECORD* gm_StartFilteredEntitySearch();
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void gm_GenerateShuffledIndices(int, int*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x00533ce0 */
/* ADDRESS: GOLDDE 0x00545670 */
void he_InitStreife(char* e)
{
	int cand[8];
	int order[8];
	char buf[0x100];
	BUILDING_RECORD* me;
	BUILDING_RECORD* o;
	char* a;
	char* b;
	float dx;
	float dy;
	float dz;
	int n;
	int i;

	n = 0;
	if ((e[0x78] & 4) != 0) {
		return;
	}
	*(pos14_7f4c00*) (e + 0x44) = gm_GameTime;
	memset(cand, 0xff, sizeof(cand));
	me = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
	for (o = gm_StartFilteredEntitySearch(1, 6); o != 0; o = gm_FindNextFilteredEntity()) {
		if (n >= 8) {
			break;
		}
		a = o->scene_object.p;
		if (a != 0 && o->entity_id.s32 != me->entity_id.s32 && o->entity_id.s32 != ((HE_ACTION_RECORD*) e)->f_b0 &&
			o->type.c != 0x47) {
			b = me->scene_object.p;
			dx = *(float*) (a + 0x4c) - *(float*) (b + 0x4c);
			dy = *(float*) (a + 0x50) - *(float*) (b + 0x50);
			dz = *(float*) (a + 0x54) - *(float*) (b + 0x54);
			if ((float) sqrt(dz * dz + dy * dy + dx * dx) <= 950.0f) {
				cand[n++] = o->entity_id.s32;
			}
		}
	}
	if (n != 0) {
		memset(e + 0xb4, 0xff, 16);
		gm_GenerateShuffledIndices(n, order);
		for (i = 0; i < n; i++) {
			if (i >= 4) {
				break;
			}
			((int*) (e + 0xb4))[i] = cand[order[i]];
		}
	}
	sprintf(
		buf,
		"STREIFE_INIT: Target: %i, Way: %i, %i, %i, %i, Start: %i",
		((HE_ACTION_RECORD*) e)->f_ac.s32,
		((HE_ACTION_RECORD*) e)->f_b4.s32,
		((HE_ACTION_RECORD*) e)->f_b8,
		((HE_ACTION_RECORD*) e)->f_bc,
		((HE_ACTION_RECORD*) e)->f_c0,
		((HE_ACTION_RECORD*) e)->f_b0
	);
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 0, 1);
	((HE_ACTION_RECORD*) e)->f_d8 = 0;
	e[0xdc] = 0;
	((HE_ACTION_RECORD*) e)->f_d4 = -1;
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(0, e);
}
