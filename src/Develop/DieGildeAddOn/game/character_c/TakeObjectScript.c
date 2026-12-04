#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif
void d3_SetNodePosition(char*, int*);
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#ifdef REBREW_GOLD
void d3_UpdateObjectLighting(char*);
#endif
#include <stdio.h>
#include <string.h>
#include "../ch_motion.h"

#include "../../../Units/d3/d3_object.h"

#ifdef REBREW_GOLD
#define fcn_00443900 fcn_00447fd0
#define d3_GetContextIndex d3_GetSceneContextIndex
#define ch_EnsureCharacterMeshes ch_EnsureCharacterMeshes
#define ch_RunAnimationScript ch_RunAnimationScript
#endif

int d3_GetContextIndex(void*);
void ch_EnsureCharacterMeshes(char*);
char* ch_CreateQueuedAction(char*, void (*)(), unsigned char, int, ...);
void evt_LogScriptError(char*, int, const char*);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>

char* d3sm_GetObjectSuperMap(char*);
#include "Develop/Units/d3/client_scene_transform.h"
float d3_ComputeYawToTarget(char*, float*);
void d3_SetObjectRotation(char*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
void d3_GetFloorHeight(char*, float*, int, int*, int*, float*);
extern float flt_0_0;
#include "../../../Units/d3/d3_animation.h"

#include "../../../Units/d3/d3_camera.h"
extern char d3_Universes[];

char d3_SetObjectVisible(char*, char);

void d3_SetNodePosition(char*, int*);
void d3_SetObjectRotation(char*, float*);
void vfs_ToSlashes(char*);
int d3_RemoveObjectAnim(char*);





extern char str_empty[];
D3_OBJECT* d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
void d3_InvalidateSubTreeFlags(char*, int);
void ch_PreloadCharacterMotions(char*, int, ...);
void d3_PreloadLowPolyAnims(char*, int, ...);
#include <stdarg.h>
#include "../ch_queue.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_scene_loader.h"

#ifdef REBREW_GOLD
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDDE 0x0040c220 */
int TakeObjectScript(char** ch, char** ani, int* kind, char** dummy, unsigned char* level, char** func)
{
	char* task;

	if (evt_WaitingScriptTask != 0 && *(int (**)()) (evt_WaitingScriptTask + 0x44) == (int (*)()) TakeObjectScript) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (**)()) (evt_CurrentScript + 0xc60) = (int (*)()) TakeObjectScript;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "TakeObjectScript(): Invalid character");
		return 1;
	}
	if (*dummy == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "TakeObjectScript(): Invalid dummy");
		return 1;
	}
	task = ch_CreateQueuedAction(*ch, ch_RunAnimationScript, *level, 0x31, *kind);
	if (task != 0) {
		strcpy(task + 0xf0, *ani);
		if (*dummy != 0 && *(D3_OBJECT_DRAW_DATA**) (*dummy + 0x1ec) != 0 && (*(D3_OBJECT_DRAW_DATA**) (*dummy + 0x1ec))->teile[0].name != 0) {
			strcpy(task + 0x130, (*(D3_OBJECT_DRAW_DATA**) (*dummy + 0x1ec))->teile[0].name);
		}
		strcpy(task + 0x90, *func);
		*(int*) (task + 0x17c) = evt_ActiveContextId;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (**)()) (evt_CurrentScript + 0xc60) = (int (*)()) TakeObjectScript;
	}
	return 0;
}
