#include <stdio.h>
#include <string.h>

#include "Develop/Units/d3/d3_animation.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"

extern int gv_00675318;
int __cdecl d3_GetContextIndex(int object);

#if defined(REBREW_GOLD)
/* Gold4045f9 calls the scene-context helper;40460e loads this frame. */
int __cdecl d3_GetSceneContextIndex(char*);
#define d3_GetContextIndex(object) d3_GetSceneContextIndex((char*)(object))
#define gv_00675318 (*(int*)0x5f12a0)
#endif


#pragma intrinsic(memcmp, memcpy, memset, strcmp, strcpy, strlen, abs, labs, fabs)
#pragma auto_inline(off)
/* ADDRESS: GOLDTL 0x00404dc0 */
/* ADDRESS: GOLDDE 0x004041d0 */
char* __cdecl ch_AttachAni(char* obj, char* name, unsigned char force)
{
    D3_ANIMATION_OPTIONS opt;
    char* anim;
    char ani[0x110];
    char path[0x110];
    char msg[0x200];

    vfs_ToSlashes(name);
    sprintf(path, "character/%s/%s_%s.baf", obj + 0x130, name, obj + 0x130);
    sprintf(ani, "%s_%s", name, obj + 0x130);
    vfs_ToSlashes(ani);
    if (*name) {
        memset(&opt, 0, sizeof(opt));
        opt.mode = 0;
        opt.blend = 0;
        opt.queue = 1;
        opt.layer = 0x10 | (force & 1) << 3;
        opt.loop = 1;
        opt.reverse = 1;
        if (!d3_FindAnimByName(ani)) {
            if (strcmp(name, "bewegung/gehen") == 0 ||
                strcmp(name, "bewegung/karren_ziehen") == 0) {
                d3_LoadAnimStream(path, ani, 1);
            } else {
                d3_LoadAnimStream(path, ani, 0);
            }
        }
        anim = d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, ani, opt);
        if (!anim) {
            sprintf(msg, "ch_AttachAni(): Could not attach ani: %s", name);
            return 0;
        }
        if (d3_GetContextIndex(*(int*) (obj + 0x88)) == 0) {
            *(int*) (anim + 0x3c) = -1;
        } else {
#if defined(REBREW_GOLDDE)
            int frame = ch_AttachFrameValue;
#else
            int frame = gv_00675318;
#endif
            *(int*) (anim + 0x3c) = frame;
        }
    }
    *(char**) (obj + 0x70) = anim;
    obj[0x85] = -1;
    return anim;
}
#pragma auto_inline(on)
