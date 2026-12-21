/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */
#ifndef REBREW_SERVER
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_script.h"
/* clang-format on */
#endif
void d3_SetNodePosition(char*, int*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_ground.h"
/* clang-format on */
#ifdef REBREW_GOLD
void d3_UpdateObjectLighting(char*);
#endif
/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "../ch_motion.h"

#include "../../../Units/d3/d3_object.h"
/* clang-format on */

#ifdef REBREW_GOLD
#define d3_GetContextIndex d3_GetSceneContextIndex
#define ch_EnsureCharacterMeshes ch_EnsureCharacterMeshes
#define ch_RunAnimationScript ch_RunAnimationScript
#endif

int d3_GetContextIndex(void*);
void ch_EnsureCharacterMeshes(char*);
char* ch_CreateQueuedAction(char*, void (*)(), unsigned char, int, ...);
void evt_LogScriptError(char*, int, const char*);

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
/* clang-format on */

char* d3sm_GetObjectSuperMap(char*);
/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */
void d3_SetObjectRotation(char*, float*);
char d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
void d3_GetFloorHeight(char*, float*, int, int*, int*, float*);
/* clang-format off */
#include "../../../Units/d3/d3_animation.h"

#include "../../../Units/d3/d3_camera.h"
/* clang-format on */

char d3_SetObjectVisible(char*, char);

int d3_RemoveObjectAnim(char*);

D3_OBJECT* d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
void d3_InvalidateSubTreeFlags(char*, int);
void ch_PreloadCharacterMotions(char*, int, ...);

/* clang-format off */
#include <stdarg.h>
#include "../ch_queue.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

#ifdef REBREW_GOLD
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDDETL 0x004030f0 */
/* ADDRESS: GOLDDE 0x004033c0 */
int ch_MoveCharacter2Universe(char* obj, void* universe)
{
	char buf[0x100];
	D3_OBJECT* n;

	if (obj != 0 && *(void**) (obj + 0x88) != 0 && universe != 0 &&
		d3_MoveObjectToScene(*(void**) (obj + 0x34), *(void**) (obj + 0x88), universe)) {
		d3_SetObjectPosition(*(void**) (obj + 0x34), d3_ZeroVec4);
		if (*(void***) (obj + 0x124) != 0) {
			d3_MoveObjectToScene(**(void***) (obj + 0x124), *(void**) (obj + 0x88), universe);
		}
		if (*(void**) (obj + 0x22c) != 0) {
			d3_MoveObjectToScene(*(void**) (obj + 0x22c), *(void**) (obj + 0x88), universe);
		}
		*(void**) (obj + 0x88) = universe;
		if (d3_GetContextIndex(universe) == 0) {
			n = *(D3_OBJECT**) (obj + 0x34);
			n->darstellungsflag = ch_DefaultMirrorFlag;
		}
		else {
			n = *(D3_OBJECT**) (obj + 0x34);
			n->darstellungsflag = 0;
		}
		if (universe == (void*) d3_ActiveScene && (*(D3_OBJECT**) (obj + 0x34))->kontext == 0) {
			sprintf(buf, "ch_MoveCharacter2Universe(): character deflated, will be inflated:%s", obj + 0x170);
			ch_EnsureCharacterMeshes(obj);
		}
		return 1;
	}
	return 0;
}
