/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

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

void gm_GetEquippedCombatGear(char*);
void d3_TransformPoint(char*, char*, float*);
char d3sm_3D2SuperMap(int, float*, int*, int*, int*);
ent2c* gm_FindOrCreateEntitySlot(char*, char*);
int cm_SendUpdateCutsceneEntitySlot(int, ent2c*);

/* ADDRESS: GOLDDETL 0x004be6c0 */
/* ADDRESS: GOLDDE 0x004d0380 */
int he_QueueTradeWareCommand(char* rec, char* e, char* obj)
{
	float v[4];
	ent2c l;
	ent2c* r;
	int h;
	int a;
	int b;
	int c;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	gm_GetEquippedCombatGear(e);
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (d3sm_3D2SuperMap(h, v, &c, &a, &b) == 0 || *(int*) (e + 0x1ac) != 0) {
		return -1;
	}
	r = gm_FindOrCreateEntitySlot(rec, e);
	r->fc = 0;
	l = *r;
	l.id = *(int*) (e + 4);
	l.f4 = 6;
	strcpy(l.name, obj);
	*(char*) &l.f20 = c;
	*((char*) &l.f20 + 1) = a;
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}
