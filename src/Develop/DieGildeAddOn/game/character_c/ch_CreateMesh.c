#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif
void __cdecl d3_SetNodePosition(char*, int*);
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#ifdef REBREW_GOLD
void __cdecl d3_UpdateObjectLighting(char*);
#endif
#include <stdio.h>
#include <string.h>
#include "../ch_motion.h"

#include "../../../Units/d3/d3_object.h"

#ifdef REBREW_GOLD
#define fcn_00443900 fcn_00447fd0
#define d3_GetContextIndex d3_GetSceneContextIndex
#define fcn_00402aa0 fcn_00402540
#define fcn_0040cfb0 fcn_0040c090
#endif

char __cdecl d3_MoveObjectToScene(void*, void*, void*);
void __cdecl d3_SetObjectPosition(void*, float*);
int __cdecl d3_GetContextIndex(void*);
void __cdecl ch_EnsureCharacterMeshes(char*);
void __cdecl ch_RunAnimationScript();
char* __cdecl ch_CreateQueuedAction(char*, void (__cdecl*)(), unsigned char, int, ...);
void __cdecl evt_LogScriptError(char*, int, const char*);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>

char* __cdecl d3sm_GetObjectSuperMap(char*);
#include "Develop/Units/d3/client_scene_transform.h"
float __cdecl d3_ComputeYawToTarget(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);
char __cdecl d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
void __cdecl d3_GetFloorHeight(char*, float*, int, int*, int*, float*);
extern float flt_0_0;
#include "../../../Units/d3/d3_animation.h"

#include "../../../Units/d3/d3_camera.h"
extern char d3_Universes[];

char __cdecl d3_SetObjectVisible(char*, char);

void __cdecl d3_SetNodePosition(char*, int*);
void __cdecl d3_SetObjectRotation(char*, float*);
void __cdecl vfs_ToSlashes(char*);
int __cdecl d3_RemoveObjectAnim(char*);





extern char str_empty[];
D3_OBJECT* __cdecl d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
void __cdecl d3_InvalidateSubTreeFlags(char*, int);
void __cdecl ch_PreloadCharacterMotions(char*, int, ...);
void __cdecl d3_PreloadLowPolyAnims(char*, int, ...);

#include <stdarg.h>
#include "../ch_queue.h"
#include "Develop/Units/Error/error_message.h"

#ifdef REBREW_GOLD
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLD 0x00403070 */
/* ADDRESS: GOLDTL 0x00403880 */
/* ADDRESS: GOLDDE 0x00402db0 */
int __cdecl ch_CreateMesh(char* model, char* resource, float* position)
{
    float rotation[4];
    char name[0x100];
    char buffer[0x200];
    char* part;
    char* end;

    rotation[0] = 0.0f;
    rotation[1] = 0.0f;
    rotation[2] = 0.0f;
    rotation[3] = 0.0f;
    if (model == NULL)
        return 0;
    *(D3_OBJECT**) (model + 0x34) = d3_CreateSceneModelObject(NULL, position, rotation, resource);
    *(int*) (model + 0x28) = -1;
    if (*(D3_OBJECT**) (model + 0x34) == NULL) {
        sprintf(buffer, "ch_CreateMesh(): Could not load 3D-Character: %s", resource);
        return 0;
    }
    strcpy(name, resource);
    part = strchr(name, '_');
    if (part != NULL) {
        part++;
        end = strchr(part, '_');
        if (end != NULL)
            *end = 0;
        strcpy(model + 0x130, part);
        *(part - 1) = 0;
        strcpy(model + 0x170, name);
    } else {
        model[0x130] = str_empty[0];
    }
    *(int*) (model + 0x88) = d3_ActiveScene;
#ifdef REBREW_GOLD
    (*(D3_OBJECT**) (model + 0x34))->flags2 |= 0x0c;
    (*(D3_OBJECT**) (model + 0x34))->rest &= ~2;
#else
    (*(D3_OBJECT**) (model + 0x34))->flags2 |= 3;
    (*(D3_OBJECT**) (model + 0x34))->flags0 &= ~0x80;
#endif
    (*(D3_OBJECT**) (model + 0x34))->unbekannt_220 = 2;
    (*(D3_OBJECT**) (model + 0x34))->unbekannt_224 = 1;
#ifdef REBREW_GOLD
    (*(D3_OBJECT**) (model + 0x34))->flags3 &= ~4;
    *(float*) ((char*) (*(D3_OBJECT**) (model + 0x34))->zeichendaten + 0x958) = 1.8f;
#else
    (*(D3_OBJECT**) (model + 0x34))->flags3 &= ~1;
    *(float*) ((char*) (*(D3_OBJECT**) (model + 0x34))->zeichendaten + 0x15f8) = 1.8f;
#endif
    *(float*) (model + 0x1a0) = 1.0f;
    *(int*) (model + 0x2c) = -1;
    *(int*) (model + 0x30) = -1;
    strcpy(model + 8, resource);
    (*(D3_OBJECT**) (model + 0x34))->zusatz_flag = 1;
    if (d3_GetContextIndex(*(void**) (model + 0x88)) == 0)
        (*(D3_OBJECT**) (model + 0x34))->darstellungsflag = ch_DefaultMirrorFlag;
    else
        (*(D3_OBJECT**) (model + 0x34))->darstellungsflag = 0;
    *(int*) ((char*) *(D3_OBJECT**) (model + 0x34) + 0x48) = 0x3000000;
    ch_PlaceOnGround(model, 0);
#ifdef REBREW_GOLD
    d3_UpdateObjectLighting(*(char**) (model + 0x34));
#endif
    d3_InvalidateSubTreeFlags(*(char**) (model + 0x34), 1);
    *(int*) (model + 4) = 1;
    if (strstr(model + 8, "RATTE") || strstr(model + 8, "HUND") ||
        strstr(model + 8, "KATZE") || strstr(model + 8, "PFERD")) {
        *(int*) (model + 4) = 2;
        if (strstr(model + 8, "RATTE")) {
            (*(D3_OBJECT**) (model + 0x34))->darstellungsflag = 0;
            (*(D3_OBJECT**) (model + 0x34))->zusatz_flag = 0;
        }
        if (strstr(model + 8, "PFERD")) {
            *(int*) (model + 4) |= 8;
            (*(D3_OBJECT**) (model + 0x34))->darstellungsflag = 0;
        }
    }
    ch_PreloadCharacterMotions(model, 2, "bewegung/gehen", "stehen/stehen_newnoise");
    if (ch_LowPolyMode != 0 && *(int*) (model + 0x22c) != 0) {
        d3_PreloadLowPolyAnims(model, 1, "gehen");
        ch_Updatelowpoly(model);
    }
    *(unsigned short*) (model + 0x8c) |= 0x1000;
    return 1;
}
