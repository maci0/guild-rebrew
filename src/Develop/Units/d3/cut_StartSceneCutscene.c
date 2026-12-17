#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_floor_tl.h"
extern char d3_TerrainDetailSetting;
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern int cut_SceneCutsceneDepth;
extern int cut_SceneScriptId;
extern unsigned char* cut_BlackFadeOverlay;

typedef void (*CutsceneUiCallback)(char*, int, char*, int);

int d3_FindFreeSceneContext(void);
void d3_SelectSceneContext(int, int);
int sprintf(char*, const char*, ...);
#include "Develop/Units/d3/client_scene_loader.h"
void d3_SetFloorDetailLevel(char*, int, int);
void d2_ClearSurface(int);
int gm_GetSeason(int*);
void d3_ApplySceneLightingPreset(void);
#include "Develop/Units/d3/d3_d3d.h"
void d2_ReleaseOverlaySprite(int);
void d2_StartScreenFade(
	int left,
	int top,
	int width,
	int height,
	char* textureName,
	int duration_ticks,
	int fade_flags
);

/* ADDRESS: GOLDTL 0x004e4730 */
/* ADDRESS: GOLDDETL 0x004d10d0 */
void cut_StartSceneCutscene(char* sceneName)
{
	char buf[0x80];
	char* ui;
	int n;

	if (cut_SkipMode != 0) {
		return;
	}
	{
		int s;

		s = d3_FindFreeSceneContext();
		d3_SelectSceneContext(s, 0);
		sprintf(buf, "scenes/*%s", sceneName);
		d3_LoadScene(buf, 0, 0);
		d3_SelectSceneContext(0, 1);
		d3_SelectSceneContext(s, 0);
	}
	if (((char*) d3_CurrentFloor) != 0) {
		if (d3_TerrainDetailSetting == 0) {
			n = 2;
			((D3_FLOOR_TL*) d3_CurrentFloor)->renderFlags = (((D3_FLOOR_TL*) d3_CurrentFloor)->renderFlags & 0xeb) | 8;
		}
		else {
			n = 1;
			((D3_FLOOR_TL*) d3_CurrentFloor)->renderFlags = (((D3_FLOOR_TL*) d3_CurrentFloor)->renderFlags & 0xe7) | 4;
		}
		d3_SetFloorDetailLevel(((char*) d3_CurrentFloor), n >> 1, 1);
	}
	if ((((char*) cut_ActiveCutscene)[0x26] & 0x20) != 0) {
		d2_ClearSurface(d2_ScreenSurface);
	}
	if (gm_GetSeason(&(*(int*) &gm_GameTime)) == 3) {
		d3_ApplySceneLightingPreset();
	}
	evt_ActiveContextId = -2;
	cut_SceneCutsceneDepth++;
	if (((char*) d3_ActiveScene) != 0) {
		ui = *(char**) (((char*) d3_ActiveScene) + 0x3c8);
		if (ui != 0 && *(CutsceneUiCallback*) (ui + 0x210) != 0) {
			(*(CutsceneUiCallback*) (ui + 0x210))(((char*) d3_ActiveScene), 4, ui + 0x214, 0);
		}
	}
	cut_SceneScriptId = evt_LastGfxScriptId;
	d3_PrecacheAllSceneTextures(1);
	if ((*(int*) &cut_BlackFadeOverlay) != 0) {
		d2_ReleaseOverlaySprite((*(int*) &cut_BlackFadeOverlay));
		(*(int*) &cut_BlackFadeOverlay) = 0;
	}
	d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 0xa);
}
