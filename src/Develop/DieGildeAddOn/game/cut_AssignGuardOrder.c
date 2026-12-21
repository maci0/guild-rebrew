#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	int id;
	int f4;
	int f8;
	char fc;
	char padd[3];
	char name[0x10];
	int f20;
	int f24;
	int f28;
} ent2c;
/* SIZE 0x2c */

extern int d3_ActiveScene;

char d3sm_3D2SuperMap(int, float*, int*, int*, int*);
int gm_FindBestBalancedTile(char*, int, int, int, unsigned int*, unsigned int*);
ent2c* gm_FindOrCreateEntitySlot(char*, char*);
int cm_SendUpdateCutsceneEntitySlot(int, ent2c*);

/* ADDRESS: GOLDDETL 0x004be7a0 */
/* ADDRESS: GOLDDE 0x004d0460 */
int cut_AssignGuardOrder(char* rec, char* e)
{
	int a;
	int b;
	ent2c l;
	ent2c* r;
	int c;
	int h;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	if (d3sm_3D2SuperMap(
			h,
			(float*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x4c),
			&c,
			&a,
			&b
		) != 0 &&
		gm_FindBestBalancedTile(e, c, a, 8, (unsigned int*) &c, (unsigned int*) &a) != 0) {
		r = gm_FindOrCreateEntitySlot(rec, e);
		r->fc = 0;
		l = *r;
		l.id = ((ENTITY_SLOT*) e)->entity_id.s32;
		l.f4 = 7;
		*(int*) l.name = c;
		*(int*) (l.name + 4) = a;
		return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
	}
	return -1;
}
