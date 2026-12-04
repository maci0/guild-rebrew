#include <string.h>
#include "Develop/Units/d3/d3_d3d.h"
extern char d3_Universes[];
extern int d3_CurrentContextIndex;
extern char d3_SceneRootSentinel[];
extern char* d3_SceneRootSentinelTail;
extern int g_fb98f4;
extern int g_fb9598;
extern int d3_CurrentFloor;
extern int d3_ActiveScene;
extern int d3_SceneRenderLock;
void __cdecl m_FreeTracked(void*);
void __cdecl d3_InitSceneContext(char*);
void __cdecl d3_SetNodePosition(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);
void __cdecl d3_SetActiveCamera(char*);
void __cdecl d3sm_Destroy(void*);
void __cdecl d3sm_Build(void*, int);
void* __cdecl d3sm_Create(int, int, int);
void __cdecl d3_ClearObjectOverlayCoords(char*);
void __cdecl d3_VisitSceneNodes(char*, int, int, void*);
void __cdecl d3_SetFogParameters(int, int, int);
#define I32(p) (*(int*)(p))
#define U32(p) (*(unsigned int*)(p))
#define U8(p) (*(unsigned char*)(p))
#define F32(p) (*(float*)(p))

/* ADDRESS: GOLD 0x004478e0 */
char __cdecl d3_SelectSceneContext(int index, char force)
{
    char* camera;
    void* ddraw;
    void* copyPtr;
    int copyBytes;

    if (index >= 0x40) {
        return 0;
    }
    if (index != d3_CurrentContextIndex) {
        if (!force && I32(0xfb9900) != 0 && I32(0xfb9908) != 0) {
            m_FreeTracked((void*)I32(0xfb9908));
            I32(0xfb9908) = 0;
            I32(0xfb9900) = 0;
            I32(0xfb9904) = 0;
        }
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) = I32(0xfc52f0);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) = (int)d3_SceneRootSentinelTail;
        if (I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) == (int)d3_SceneRootSentinel && I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) == (int)d3_SceneRootSentinel) {
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x84) = 0;
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x80) = 0;
        }
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) = g_fb98f4;
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) = g_fb9598;
        if (I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) == 0xfb9280 && I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) == 0xfb9280) {
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa8) = 0;
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa4) = 0;
        }
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xac) = d3_CurrentFloor;
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xb8) = I32(0x633dd4);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3d8) = I32(0x63349c);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xbc) = I32(0x5fcc78);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc0) = I32(0x5fcc7c);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc4) = I32(0x5fcc80);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xc8) = I32(0x633b1c);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xcc) = I32(0x633b20);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd0) = I32(0x633b24);
        copyPtr = d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x128;
        copyBytes = 0x2a0;
        __asm {
            mov edi, copyPtr
            mov esi, 0xfba9c0
            mov ebx, copyBytes
            lea ecx, [edi+edi*2]
            and ecx, 3
            sub ebx, ecx
            jle short copy_tail_0
            rep movsb
            mov ecx, ebx
            and ebx, 3
            shr ecx, 2
            rep movsd
        copy_tail_0:
            add ecx, ebx
            rep movsb
        }
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd4) = I32(0x6334a0);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xd8) = I32(0xfc29bc);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xdc) = I32(0xfc5340);
        copyPtr = d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xe0;
        copyBytes = 0x48;
        __asm {
            mov edi, copyPtr
            mov esi, 0xfba960
            mov ebx, copyBytes
            lea ecx, [edi+edi*2]
            and ecx, 3
            sub ebx, ecx
            jle short copy_tail_1
            rep movsb
            mov ecx, ebx
            and ebx, 3
            shr ecx, 2
            rep movsd
        copy_tail_1:
            add ecx, ebx
            rep movsb
        }
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3cc) = I32(0x5fb5c0);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3d0) = I32(0x5fb5c4);
        U8(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x3dc) = U8(0x633450);
        camera = (char*)I32(0x6338c4);
        I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x88) = (int)camera;
        if (camera != 0) {
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x8c) = I32(camera + 0x4c);
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x90) = I32(camera + 0x50);
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x94) = I32(camera + 0x54);
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x98) = I32(camera + 0x84);
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0x9c) = I32(camera + 0x88);
            I32(d3_Universes + d3_CurrentContextIndex * 0x3e0 + 0xa0) = I32(camera + 0x8c);
        }
        if (I32(d3_Universes + index * 0x3e0 + 0x80) == 0) {
            d3_InitSceneContext(d3_Universes + index * 0x3e0);
        }
        I32(0xfb98f4) = I32(d3_Universes + index * 0x3e0 + 0xa4);
        I32(0xfc28f4) = I32(d3_Universes + index * 0x3e0 + 0x84);
        I32(0x633dd4) = I32(d3_Universes + index * 0x3e0 + 0xb8);
        I32(0xfc52f0) = I32(d3_Universes + index * 0x3e0 + 0x80);
        I32(0x63349c) = I32(d3_Universes + index * 0x3e0 + 0x3d8);
        d3_CurrentFloor = I32(d3_Universes + index * 0x3e0 + 0xac);
        I32(0x5fb5c4) = I32(d3_Universes + index * 0x3e0 + 0x3d0);
        I32(0xfb9598) = I32(d3_Universes + index * 0x3e0 + 0xa8);
        I32(0x5fb5c0) = I32(d3_Universes + index * 0x3e0 + 0x3cc);
        I32(0x5fcc80) = I32(d3_Universes + index * 0x3e0 + 0xc4);
        I32(0x5fcc7c) = I32(d3_Universes + index * 0x3e0 + 0xc0);
        I32(0x5fcc78) = I32(d3_Universes + index * 0x3e0 + 0xbc);
        I32(0x633b1c) = I32(d3_Universes + index * 0x3e0 + 0xc8);
        I32(0x633b20) = I32(d3_Universes + index * 0x3e0 + 0xcc);
        I32(0x633b24) = I32(d3_Universes + index * 0x3e0 + 0xd0);
        I32(0xfc2dec) = 0;
        F32(0x5fcc74) = F32(0x5fcc80) * 0.11f + F32(0x5fcc7c) * 0.59f + F32(0x5fcc78) * 0.3f;
        copyPtr = d3_Universes + index * 0x3e0 + 0xe0;
        copyBytes = 0x48;
        __asm {
            mov edi, 0xfba960
            mov esi, copyPtr
            mov ebx, copyBytes
            lea ecx, [edi+edi*2]
            and ecx, 3
            sub ebx, ecx
            jle short copy_tail_2
            rep movsb
            mov ecx, ebx
            and ebx, 3
            shr ecx, 2
            rep movsd
        copy_tail_2:
            add ecx, ebx
            rep movsb
        }
        copyPtr = d3_Universes + index * 0x3e0 + 0x128;
        copyBytes = 0x2a0;
        __asm {
            mov edi, 0xfba9c0
            mov esi, copyPtr
            mov ebx, copyBytes
            lea ecx, [edi+edi*2]
            and ecx, 3
            sub ebx, ecx
            jle short copy_tail_3
            rep movsb
            mov ecx, ebx
            and ebx, 3
            shr ecx, 2
            rep movsd
        copy_tail_3:
            add ecx, ebx
            rep movsb
        }
        d3_CurrentContextIndex = index;
        d3_ActiveScene = (int)(d3_Universes + index * 0x3e0);
        if (I32(0xfba944) == I32(0x6338c4)) {
            I32(0xfba944) = I32(d3_Universes + index * 0x3e0 + 0x88);
        }
        I32(0x6338c4) = I32(d3_Universes + index * 0x3e0 + 0x88);
        camera = (char*)I32(0x6338c4);
        if (camera != 0) {
            d3_SetNodePosition(camera, (float*)(d3_Universes + index * 0x3e0 + 0x8c));
            d3_SetObjectRotation((char*)I32(0x6338c4), (float*)(d3_Universes + index * 0x3e0 + 0x98));
            d3_SetActiveCamera((char*)I32(0x6338c4));
        }
        if (force) {
            return 1;
        }
        if (d3_CurrentFloor == 0) {
            if (I32(0x633df8) != 0) {
                d3sm_Build((void*)I32(0x633df8), 0);
            } else {
                I32(0x633df8) = (int)d3sm_Create(0, -I32(0x633dcc), 1);
                d3_VisitSceneNodes((char*)d3_ActiveScene, 0, 0xc0, (void*)d3_ClearObjectOverlayCoords);
            }
        } else if (I32(0x633df8) != 0) {
            d3sm_Destroy((void*)I32(0x633df8));
            I32(0x633df8) = 0;
        }
        I32(0xfc2dc8) = I32(0xfc2de0);
        I32(0xfc2dcc) = 0;
        d3_SetFogParameters(I32(d3_Universes + index * 0x3e0 + 0xd8), I32(d3_Universes + index * 0x3e0 + 0xdc), I32(d3_Universes + index * 0x3e0 + 0xd4));
    } else if (force) {
        return 1;
    }
    U8(0x6339db) = 0;
    if (U8(0x633450) != 0) {
        ddraw = (void*)I32(0x633414);
        if (ddraw != 0 && d3_SceneRenderLock <= 0) {
            if (((int)(U32(0x6339dc)++ & 0xf)) <= 0) {
                d3d_LastResult = (*(int(__stdcall**)(void*))(*(char**)ddraw + 0x2c))(ddraw);
                if (d3d_LastResult != 0) {
                    d3d_LogResultError("D:\\develop\\Units\\d3\\d3_interface.c", 0x2aa, "d3d_D3D->lpVtbl->EvictManagedTextures(d3d_D3D)");
                }
            }
        }
    }
    U8(0x6339db) = 1;
    return 1;
}
