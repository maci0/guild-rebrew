/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
int evt_LastGfxScriptId = 0xffffffff;
/* clang-format off */
extern int cut_SkipMode;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
/* clang-format on */

typedef void (*hook_4e4910)(char*, int, char*, int);

char* evt_FindScriptById(int);
void evt_RequestScriptExit(char*);
int main_RunFrameLoop(void*, int);
void d3sm_Destroy(char*);
void d3_FreeObjectAnimation(void*);

/* ADDRESS: GOLDTL 0x004e4910 */
/* ADDRESS: GOLDDETL 0x004d12b0 */
/* ADDRESS: GOLDDE 0x004e30c0 */
void cut_CleanupCutscene(void)
{
	char* w;
	char* ui;

	if (cut_SkipMode != 0) {
		return;
	}
	if (cut_SceneCutsceneDepth <= 0) {
		return;
	}
	if (cut_SceneScriptId != -1) {
		w = evt_FindScriptById(cut_SceneScriptId);
		if (w != 0) {
			evt_RequestScriptExit(w);
		}
	}
	if (((char*) d3_ActiveScene) != 0) {
		ui = *(char**) (((char*) d3_ActiveScene) + 0x3c8);
		if (ui != 0 && *(hook_4e4910*) (ui + 0x294) != 0) {
			(*(hook_4e4910*) (ui + 0x294))(((char*) d3_ActiveScene), 5, ui + 0x298, 0);
		}
	}
	if (evt_LastGfxScriptId != -1) {
		for (w = evt_FindScriptById(evt_LastGfxScriptId); w != 0 && (w[0x124] & 1) != 0;
			 w = evt_FindScriptById(evt_LastGfxScriptId)) {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		}
	}
	cut_ExitPendingEvtScripts();
	cut_WaitForPendingScripts();
	if (cut_SceneScriptId != -1) {
		for (w = evt_FindScriptById(cut_SceneScriptId); w != 0 && (w[0x124] & 1) != 0;
			 w = evt_FindScriptById(cut_SceneScriptId)) {
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x80);
		}
	}
	if (*(int*) (((char*) d3_ActiveScene) + 0xb0) != 0) {
		d3sm_Destroy(*(char**) (((char*) d3_ActiveScene) + 0xb0));
		*(int*) (((char*) d3_ActiveScene) + 0xb0) = 0;
	}
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_ActiveCameraAnimation = 0;
	d3_CameraAnimating = 0;
	d3_ClearSceneState();
	cut_SceneCutsceneDepth--;
}
