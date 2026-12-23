#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
void msx_StartMusicIfAllowed(char*);
int gm_ResolveEntityById(void** dynamic, void** existing, void** static_ptr, int entity_id);
void cut_SwitchEntityScene(void*, int);
void cut_WaitTicks(int);
void cm_RequestCopyEntityData(int, int, int, int);
void cut_FadeToBlack(void);
void cut_CleanupCutscene(void);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"

#ifdef REBREW_GOLD
extern int d2_GoldUiDrawingSurface;
void d2_BlitSurfaceToSurface(int src_x, int src_y, int width, int height, int src, int dst_x, int dst_y, int dst);
int main_RunFrameLoop(void* owner, int flags);
/* Shows the cleared screen: copies it to the back surface, runs one frame and copies it back. */
#define PRESENT_CLEARED_SCREEN()                                                                                       \
	d2_BlitSurfaceToSurface(0, 0, d2_ViewportWidth, d2_ScreenHeight, d2_ScreenSurface, 0, 0, d2_GoldUiDrawingSurface); \
	main_RunFrameLoop(0, 0x86);                                                                                        \
	d2_BlitSurfaceToSurface(0, 0, d2_ViewportWidth, d2_ScreenHeight, d2_GoldUiDrawingSurface, 0, 0, d2_ScreenSurface);
#define SCENE_CONTEXT_STRIDE 0x3e0
extern char d3_Universes[];
#define SCENE_BUSY_FLAGS (d3_Universes + 0x3d5)
#else
#define PRESENT_CLEARED_SCREEN()
#define SCENE_CONTEXT_STRIDE 0x3dc
#define SCENE_BUSY_FLAGS ch_SceneBusyTable
#endif

extern int cut_SkipMode;
extern unsigned char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern unsigned char* cut_BlackFadeOverlay;
extern unsigned char* lpGebaeudePROT;
extern int he_SalonSceneFlags;
extern char ch_SceneBusyTable[];
extern char str_BLACK[];

int d2_ClearSurface(int);
void d2_ReleaseOverlaySprite(unsigned char*);
void d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	char* textureName,
	int duration_ticks,
	int fade_flags
);
int gm_QueryEntities(int, int, int, int);
int gm_CheckEntityType(unsigned char*);
void init_LoadGebaeudeScene(int);
void init_LoadObjektScene(int objectTypeIndex);
void d3_SelectSceneContext(int, int);
void d3_InitUniverse(char);

/* ADDRESS: GOLD 0x004e2860 */
/* ADDRESS: GOLDTL 0x004e4180 */
/* ADDRESS: GOLDDETL 0x004d0b90 */
/* ADDRESS: GOLDDE 0x004e2860 */
void he_RunSalonEvent(char* event)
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
	}
	else {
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
/* ADDRESS: GOLDDETL 0x004d0c40 */
/* ADDRESS: GOLD 0x004e2910 */
/* ADDRESS: GOLDDE 0x004e2910 */
void cut_SwitchEntityScene(unsigned char* entity, unsigned int sceneId)
{
	int flags;

	if (cut_SkipMode) {
		return;
	}
	if ((d2_VisitedBuilding == entity && ((BUILDING_RECORD*) entity)->interior_object_id == sceneId) ||
		(d2_InteriorBuilding == entity && ((BUILDING_RECORD*) entity)->interior_object_id == sceneId)) {
		if (*((unsigned char*) cut_ActiveCutscene + 0x26) & 0x20) {
			d2_ClearSurface(d2_ScreenSurface);
			PRESENT_CLEARED_SCREEN()
		}
		if (cut_BlackFadeOverlay) {
			d2_ReleaseOverlaySprite(cut_BlackFadeOverlay);
			cut_BlackFadeOverlay = 0;
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, str_BLACK, 0x5a, 0xa);
		}
	}
	else {
		if (gm_QueryEntities(((BUILDING_RECORD*) entity)->object_list_head.s32, 1, 0, sceneId)) {
			if (!gm_CheckEntityType(entity)) {
				if (init_SceneContextIndices[sceneId] != -2) {
					if (init_SceneContextIndices[sceneId] == -1 ||
						SCENE_BUSY_FLAGS[init_SceneContextIndices[sceneId] * SCENE_CONTEXT_STRIDE]) {
						init_LoadObjektScene(sceneId);
					}
					d3_SelectSceneContext(init_SceneContextIndices[sceneId], 0);
					d3_UpdateBuildingView(entity, sceneId);
				}
			}
			else {
				if (d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*entity].category]) {
					if (d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*entity].category] ==
							-1 ||
						SCENE_BUSY_FLAGS
							[d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*entity].category] *
							 SCENE_CONTEXT_STRIDE]) {
						init_LoadGebaeudeScene(((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*entity].category);
					}
					d3_SelectSceneContext(
						d3_BuildingCategorySceneIndices[((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*entity].category],
						0
					);
					d3_UpdateBuildingView(entity, 0xfd);
				}
			}
		}
		flags = d3_UniverseStateFlags;
		if (flags) {
			he_SalonSceneFlags = flags;
			d3_InitUniverse(flags & 0xfd);
			he_SalonSceneFlags &= 0xfffffffd;
		}
		if (*((unsigned char*) cut_ActiveCutscene + 0x26) & 0x20) {
			d2_ClearSurface(d2_ScreenSurface);
			PRESENT_CLEARED_SCREEN()
		}
		if (cut_BlackFadeOverlay) {
			d2_ReleaseOverlaySprite(cut_BlackFadeOverlay);
			cut_BlackFadeOverlay = 0;
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, str_BLACK, 0x5a, 0xa);
		}
	}
}
