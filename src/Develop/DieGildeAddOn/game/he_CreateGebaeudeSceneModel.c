#include <stdio.h>
#include <string.h>

/* SIZE 0x50 */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct modelent {
	int k[4];
	char name[0x40];
};

/* SIZE 0xc */
struct vec3 {
	float x;
	float y;
	float z;
};

extern struct modelent he_BuildingSceneModels[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

void d3_SelectSceneContext(int, int);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(char*, struct vec3*);
void d3_SetObjectRotation(char*, float*);
void d3_SetSubtreeVisible(char*, int);
#if defined(REBREW_GOLD)
void d3_UpdateObjectHierarchyLighting(char*);
#endif
void d3_UpdateBuildStageMeshes(char*);

/* ADDRESS: GOLDDETL 0x0055a260 */
char* he_CreateGebaeudeSceneModel(float* rot, struct vec3* pos, unsigned char* kind, char* model, char* u)
{
	int saved;
	char name[0x100];
	char* h;
	int i;
	int j;
	int found;

	i = 0;
	found = 0;
	for (; he_BuildingSceneModels[i].k[0] != 0; i++) {
		if (found) {
			break;
		}
		for (j = 0; j < 4; j++) {
			if (*kind == he_BuildingSceneModels[i].k[j]) {
				strcpy(name, he_BuildingSceneModels[i].name);
				found = 1;
				break;
			}
		}
	}
	if (!found) {
		strcpy(name, he_BuildingSceneModels[i].name);
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	h = ((char* (*)(char* name, int a, int b)) d3_LoadObjectFile)(name, 0, 0);
	if (h == 0) {
		d3_SelectSceneContext(saved, 1);
		return 0;
	}
	d3_SetNodePosition(h, pos);
	d3_SetObjectRotation(h, rot);
#if defined(REBREW_GOLD)
	h[0x211] = (h[0x211] & 0xfb) | 2;
#else
	h[0x215] &= 0xfe;
	h[0x214] |= 0x80;
#endif
	sprintf(h, "he_%i", ((HE_ACTION_RECORD*) u)->serial);
	h = ((char* (*)(char* name, int a, int b)) d3_LoadObjectFile)(model, 0, 0);
	if (h == 0) {
		d3_SelectSceneContext(saved, 1);
		return 0;
	}
	d3_SetNodePosition(h, pos);
	d3_SetObjectRotation(h, rot);
	d3_ReparentFackelLights(h);
	d3_AlignObjectToTerrain(h, 1, 0);
	if (*(float*) (h + 0x50) < pos->y) {
		*(float*) (h + 0x4c) = pos->x;
		*(float*) (h + 0x50) = pos->y;
		*(float*) (h + 0x54) = pos->z;
	}
	d3_SetSubtreeVisible(h, 0);
#if defined(REBREW_GOLD)
	d3_UpdateObjectHierarchyLighting(h);
#endif
	((HE_ACTION_RECORD*) u)->f_bc = ((HE_ACTION_RECORD*) u)->f_c8.s32 = -1;
	d3_UpdateBuildStageMeshes(u);
	d3_BindEntitySceneObject(h, kind, 2);
	d3_SelectSceneContext(saved, 1);
	return h;
}
