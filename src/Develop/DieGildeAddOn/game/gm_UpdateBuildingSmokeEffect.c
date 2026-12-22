#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

typedef struct {
	unsigned char category;
	unsigned char pad[0x24c];
} BUILDING_PROTOTYPE;

extern int g_7f4c00;
extern int g_7f4c04;
extern BUILDING_PROTOTYPE* g_868050;
extern void* g_7f4e1c[];
extern int g_6b8010;

int gm_GetSeason(int*);
char d3_SelectSceneContext(int, int);
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(char* rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void* evt_LoadGfxScript(char*);
int evt_CallScriptFunction(void*, int, int, int, int);
void* evt_FindScriptById(int);
void evt_RequestScriptExit(void*);
void d3_TransformPoint(char*, float*, float*);
/* ADDRESS: GOLDTL 0x0052db70 */
/* ADDRESS: GOLDDETL 0x00516500 */
/* ADDRESS: GOLDDE 0x00528490 */
void gm_UpdateBuildingSmokeEffect(unsigned char* b)
{
	int season;
	int i;
	void* pSlotObj;
	char* pScene;
	void* pScript;
	void* pTemp;
	int ctx;
	float ft;
	float v[4];

	season = gm_GetSeason(&g_7f4c00);
	if (g_868050[*b].category == 7 || *(int*) (b + 0x61) == 0) {
		return;
	}

	for (i = 0; i < 0x300; i++) {
		if (*(unsigned char*) (gm_EntitySlotTable + i * 0x21c + 8) > 0 &&
			*(unsigned short*) (gm_EntitySlotTable + i * 0x21c) != 0xffff &&
			*(unsigned char*) (gm_EntitySlotTable + i * 0x21c + 2) != 10 &&
			*(int*) (gm_EntitySlotTable + i * 0x21c + 0x16c) == (int) b &&
			*(unsigned char*) (gm_EntitySlotTable + i * 0x21c + 0x180) == 4) {
			goto create;
		}
	}

cleanup:
	if (*(int*) (b + 0x95) != -1) {
		pTemp = evt_FindScriptById(*(int*) (b + 0x95));
		if (pTemp != 0) {
			evt_RequestScriptExit(pTemp);
		}
		*(int*) (b + 0x95) = -1;
	}
	return;

create:
	pSlotObj = g_7f4e1c[i * 0x87];
	if (pSlotObj != 0 && *(int*) ((char*) pSlotObj + 0xc8) != 0) {
		goto cleanup;
	}
	if (*(int*) (b + 0x95) != -1) {
		return;
	}
	ft = (g_7f4c04 & 0xffff);
	if (!(ft >= gm_BuildingOpenHours[season])) {
		return;
	}
	if (!(ft < gm_BuildingCloseHours[season])) {
		return;
	}
	ctx = g_6b8010;
	d3_SelectSceneContext(0, 1);
	pScene = d3_FindSceneObject((char*) *(int*) (b + 0x61), 0x100, 0, "dummy_RAUCH_0");
	if (pScene != 0) {
		pScript = evt_LoadGfxScript("effekte\\Schornstein_dunkel.esc");
		if (pScript != 0) {
			d3_TransformPoint(pScene, (float*) (pScene + 0x4c), v);
			if (evt_CallScriptFunction(pScript, 3, (int) v[0], (int) v[1], (int) v[2]) != 0) {
				*(int*) (b + 0x95) = *(int*) ((char*) pScript + 0x100);
			}
			*(int*) ((char*) pScript + 0x104) = 0;
		}
	}
	d3_SelectSceneContext(ctx, 1);
}
