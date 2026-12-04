#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
void __cdecl msx_StartMusicIfAllowed(char*);
int __cdecl gm_ResolveEntityById(void** dynamic, void** existing, void** static_ptr, int entity_id);
void __cdecl cut_SwitchEntityScene(void*, int);
void __cdecl cut_StartSceneCutscene(char*);
void __cdecl cut_WaitTicks(int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
void __cdecl cut_FadeToBlack(void);
void __cdecl cut_CleanupCutscene(void);
void __cdecl msx_RestoreMusicIfAllowed(void);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"

#ifdef REBREW_GOLD
#define VA_4E4230 0x4e2910
#else
#define VA_4E4230 0x4e4230
#endif

extern int cut_SkipMode;
extern unsigned char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern int* cut_ActiveCutscene;
extern int d2_ScreenSurface;
extern unsigned char* g_772f50;
extern unsigned char* lpGebaeudePROT;
extern int g_6b8058;
extern int g_772f48;
extern char init_SceneContextIndices[];
extern signed char d3_BuildingCategorySceneIndices[];
extern char g_1043695[];
extern int d2_ScreenHeight;
extern int g_1040494;
extern char g_67d67c[];

int __cdecl d2_ClearSurface(int);
void __cdecl d2_ReleaseOverlaySprite(unsigned char*);
void __cdecl d2_StartScreenFade(int, int, int, int, char*, int, int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int);
int __cdecl gm_CheckEntityType(unsigned char*);
void __cdecl init_LoadGebaeudeScene(int);
void __cdecl init_LoadObjektScene(int);
void __cdecl d3_SelectSceneContext(int, int);
void __cdecl d3_UpdateBuildingView(unsigned char* building, int queryId);
void __cdecl d3_InitUniverse(char);

/* ADDRESS: GOLD 0x004e2860 */
/* ADDRESS: GOLDTL 0x004e4180 */
/* ADDRESS: GOLDDE 0x004d0b90 */
void __cdecl he_RunSalonEvent(char* event)
{
	int* m;
	void* dyn;
	int fallback;
	int i;

	m = (int*) event;
	fallback = 0;
	msx_StartMusicIfAllowed(0);
	gm_ResolveEntityById(&dyn, 0, 0, m[5]);
	if (dyn != 0) {
		cut_SwitchEntityScene(dyn, 0x17);
	} else {
		fallback = 1;
		cut_StartSceneCutscene("ob_SALON.ed3");
	}
	cut_WaitTicks(5);
	for (i = 0; i < 4; i++) {
		if (m[14 + i] != -1) {
			cm_RequestCopyEntityData(m[13], m[14 + i], 0xa, 1);
			cm_RequestCopyEntityData(m[14 + i], m[13], 0xa, 1);
		}
	}
	if (fallback) {
		cut_FadeToBlack();
		cut_CleanupCutscene();
	}
	msx_RestoreMusicIfAllowed();
}

/* ADDRESS: GOLDTL 0x004e4230 */
/* ADDRESS: GOLDDE 0x004d0c40 */
void __cdecl cut_SwitchEntityScene(unsigned char* entity, unsigned int sceneId)
{
	int flags;

	if (cut_SkipMode) {
		return;
	}
	if ((d2_VisitedBuilding == entity && ((BUILDING_RECORD*) entity)->f_29 == sceneId) ||
	    (d2_InteriorBuilding == entity && ((BUILDING_RECORD*) entity)->f_29 == sceneId)) {
		if (*((unsigned char*) cut_ActiveCutscene + 0x26) & 0x20) {
			d2_ClearSurface(d2_ScreenSurface);
		}
		if (g_772f50) {
			d2_ReleaseOverlaySprite(g_772f50);
			g_772f50 = 0;
			d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, g_67d67c, 0x5a, 0xa);
		}
	}
	else {
		if (gm_QueryEntities(((BUILDING_RECORD*) entity)->f_5d.s32, 1, 0, sceneId)) {
			if (!gm_CheckEntityType(entity)) {
				if (init_SceneContextIndices[sceneId] != -2) {
					if (init_SceneContextIndices[sceneId] == -1 ||
					    g_1043695[init_SceneContextIndices[sceneId] * 0x3dc]) {
						init_LoadObjektScene(sceneId);
					}
					d3_SelectSceneContext(init_SceneContextIndices[sceneId], 0);
					d3_UpdateBuildingView(entity, sceneId);
				}
			}
			else {
				if (d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*entity].category]) {
					if (d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*entity].category] == -1 ||
					    g_1043695[d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*entity].category] * 0x3dc]) {
						init_LoadGebaeudeScene(((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*entity].category);
					}
					d3_SelectSceneContext(d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*entity].category], 0);
					d3_UpdateBuildingView(entity, 0xfd);
				}
			}
		}
		flags = g_6b8058;
		if (flags) {
			g_772f48 = flags;
			d3_InitUniverse(flags & 0xfd);
			g_772f48 &= 0xfffffffd;
		}
		if (*((unsigned char*) cut_ActiveCutscene + 0x26) & 0x20) {
			d2_ClearSurface(d2_ScreenSurface);
		}
		if (g_772f50) {
			d2_ReleaseOverlaySprite(g_772f50);
			g_772f50 = 0;
			d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, g_67d67c, 0x5a, 0xa);
		}
	}
}
