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

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

/* Models by building kind; a zero first kind ends the table. */
struct modelent he_BuildingSceneModels[37] = {
	{{8, 9, 10}, "*bau_BRUNNEN_a.ogr"},
	{{5}, "*bau_BUERGERHAUS_a.ogr"},
	{{17}, "*bau_GEFAENGNIS_a.ogr"},
	{{18, 19}, "*bau_GEFAENGNIS_b.ogr"},
	{{50, 51, 52}, "*bau_HANDWERK_b.ogr"},
	{{33, 34, 35}, "*bau_WIRTSHAUS_a.ogr"},
	{{14, 15, 16}, "*bau_WIRTSHAUS_a.ogr"},
	{{41, 42, 43}, "*bau_WIRTSHAUS_a.ogr"},
	{{26, 27, 28}, "*bau_HANDWERK_d.ogr"},
	{{4, 2}, "*bau_HAUS_a.ogr"},
	{{3, 1}, "*bau_HAUS_a.ogr"},
	{{22}, "*bau_KIRCHE_GROSS_a.ogr"},
	{{20}, "*bau_KIRCHE_KLEIN_a.ogr"},
	{{21}, "*bau_KIRCHE_MITTEL_a.ogr"},
	{{44}, "*bau_STADTWACHE_a.ogr"},
	{{45}, "*bau_STADTWACHE_b.ogr"},
	{{46}, "*bau_STADTWACHE_b.ogr"},
	{{11, 12, 13}, "*bau_STADTWACHE_b.ogr"},
	{{23, 24, 25}, "*bau_WIRTSHAUS_a.ogr"},
	{{47, 48, 49}, "*bau_WIRTSHAUS_a.ogr"},
	{{53, 54, 55}, "*bau_WIRTSHAUS_a.ogr"},
	{{6, 7}, "*bau_WOHNSITZ_GROSS_a.ogr"},
	{{57, 58, 56}, "*bau_ZUNFTHAUS_a.ogr"},
	{{60, 61, 59}, "*bau_ZUNFTHAUS_a.ogr"},
	{{63, 64, 62}, "*bau_ZUNFTHAUS_a.ogr"},
	{{66, 67, 65}, "*bau_ZUNFTHAUS_a.ogr"},
	{{75}, "*bau_DOMIZIL_LANDSITZ.ogr"},
	{{76}, "*bau_DOMIZIL_BURG.ogr"},
	{{77}, "*bau_DOMIZIL_SCHLOSS.ogr"},
	{{84, 85, 86}, "*bau_BRUNNEN_a.ogr"},
	{{81}, "*bau_HANDWERK_SCHNEIDER_a.ogr"},
	{{82, 83}, "*bau_HANDWERK_SCHNEIDER_b.ogr"},
	{{79, 78, 80}, "*bau_ZIGEUNER_ZIGEUNER_a.ogr"},
	{{72}, "*bau_FRIEDHOF_TOTENFELD.ogr"},
	{{73}, "*bau_FRIEDHOF_GOTTESACKER.ogr"},
	{{74}, "*bau_FRIEDHOF_FRIEDHOF.ogr"},
	{{0}, "*bau_HAUS_a.ogr"},
};

void d3_SelectSceneContext(int, int);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(char*, struct vec3*);
void d3_SetObjectRotation(char*, float*);
void d3_SetSubtreeVisible(char*, int);
#if defined(REBREW_GOLD)
#endif
void d3_UpdateBuildStageMeshes(char*);

/* ADDRESS: GOLDDETL 0x0055a260 */
/* ADDRESS: GOLDDE 0x0056bc50 */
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
