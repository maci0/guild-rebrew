#include <string.h>

/* SIZE 0x2c */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	int f18;
	unsigned char f1c;
	char pad[0xf];
} Msg2c;

extern int g_14a9a04;
extern int g_14a9a08;
extern int g_14a9a0c;

WEAPON_SPEC* gm_GetEquippedCombatGear(char* x);
char* gm_FindEntityActiveItem(char* entity);
char* gm_FindOrCreateEntitySlot(char* rec, char* e);
char d3sm_3D2SuperMap(char* map, float* pos, int* col, int* row, float* height);
void d2_ShowStatusBanner(char* a);
int cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload);

/* ADDRESS: GOLDTL 0x004d1020 */
/* ADDRESS: GOLDDETL 0x004be310 */
/* ADDRESS: GOLD 0x004cffd0 */
/* ADDRESS: GOLDDE 0x004cffd0 */
int cut_AssignTargetOrder(char* context, char* e, char* obj, int col, int row)
{
	Msg2c m;
	int kind;
	WEAPON_SPEC* x;
	char* map;
	char* node;
	char* rec;
	int v;
	float height;

	kind = *(int*) (d3_ActiveScene + 0xb0);
	if (e == 0) {
		goto fail;
	}
	x = gm_GetEquippedCombatGear(e);
	if (obj == 0) {
		goto fail;
	}
	map = *(char**) (obj + 0x184);
	node = *(char**) (map + 0x34);
	if (node == 0) {
		goto fail;
	}
	if (d3sm_3D2SuperMap((char*) kind, (float*) (node + 0x4c), &col, &row, &height) == 0) {
		goto fail;
	}
	rec = gm_FindOrCreateEntitySlot(context, e);
	if (rec == 0) {
		goto fail;
	}
	*(unsigned char*) (rec + 0x1c) = 0;
	*(unsigned char*) (rec + 0xc) = 0;
	memcpy(&m, rec, 0x2c);
	if (x == 0) {
		goto plain;
	}
	v = x->f_0;
	if (v == 0x154 || v == 0x156 || v == 0x158 || v == 0x16e || v == 0x172 || v == 0) {
	plain:
		m.f0 = *(int*) (e + 4);
		m.f10 = *(int*) (obj + 4);
		m.f4 = 2;
	}
	else if (v == 0x15e || v == 0x160) {
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner((char*) g_14a9a04);
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = *(int*) (obj + 4);
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	else if (v == 0x174) {
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner((char*) g_14a9a08);
		fail:
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = 0;
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	else if (v == 0x176) { /* x */
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner((char*) g_14a9a0c);
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = 0;
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	if (*(unsigned char*) (e + 0x1c4) == 1 || *(unsigned char*) (e + 0x1c4) == 2 ||
		*(unsigned char*) (e + 0x1c4) == 3) {
		m.f1c = 1;
	}
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), &m);
}
