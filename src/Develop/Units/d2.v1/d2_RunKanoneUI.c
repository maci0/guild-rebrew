#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/d2_cannon_state.h"
typedef unsigned char u8;
#if !defined(REBREW_GOLD)
extern int d2_ScreenHeight, d2_ViewportWidth;
#endif
extern int d2_DialogButtonAction, d2_DirtyMaxX, d2_DirtyMaxY, d2_DirtyMinX, d2_DirtyMinY, io_RightButtonReleased,
	d2_CurrentElementId, d3_ViewportLeft_2, d3_ViewportTop_2, d3_ViewportRight_2, d3_ViewportBottom_2,
	gm_GameTicks, d3_CurrentContextIndex, d3_ActiveCamera, d3_ActiveSky, d2_ScreenSurface, d2_DialogCloseRequested,
		d2_InsideBuildingActive, main_LoopFlags;
extern int d2_ActiveCannonUiState[8]; extern char d2_KanoneHitTable[]; extern char* d3_CurrentFloor; extern char d2_HoverTextBuffer[];
#include "Develop/Units/d2.v1/d2_gui.h"
extern float d3_ProjectionDist;
extern float d3_ViewportZFar;
extern float d3_ViewportZNear;
extern float d3_ZeroVec4[4];
extern char str_empty[];
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x18];
	int kind;
	char pad1c[0x38 - 0x1c];
	int value_048;
	char pad3c[0x40 - 0x3c];
	int value_050;
	char pad44[0x2ec - 0x44];
} D2_CONTROL_TL;
#define KANONE_ELEM_CAP 0x300
#else
#define KANONE_ELEM_CAP d2_ELEMENT_CAPACITY
#endif
void* __cdecl memset(void*, int, unsigned int);
int __cdecl gm_LookupSlot170ByKey(int);
int __cdecl cm_SendSlotAddNCta(char*);
int __cdecl main_RunFrameLoop(int, unsigned int);
void __cdecl gm_SetSlotCallback(int, void*, void*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl sv_ClearObjectSelection(void);
void* __cdecl d2_StartScreenFade(int, int, int, int, int, int, int);
void __cdecl d3_SetViewport(float, float, float, float, float, float, float, int, int);
void __cdecl d3_SelectSceneContext(int, char);
void __cdecl d3_ResetSkyDomeNormals(char*, char);
void __cdecl d3_ComputeObjectWorldBounds(float*, float*, char*);
void __cdecl d3_TransformPoint(char*, float*, float*);
char* __cdecl d3_CreateSceneModelObject(int, float*, float*, char*);
int __cdecl d3_ApplyObjectAnimation(char*, char*, int);
int __cdecl d2_ClearSurface(void*);
void __cdecl d2_CreateCannonControls(int, int);
void __cdecl d2_UpdateKanoneDialog(char*, char*, char*);
char __cdecl d3_SetObjectVisible(char*, char);
char __cdecl d3_SetSubtreeVisible(int, unsigned char);
void __cdecl he_SetGfxInfoEnabledByKey(int, int);
void __cdecl d3_UpdateCannonAimMatrices(char*);
void __cdecl d3_UpdateCannonAimCamera(char*);
void __cdecl d2_SwitchKanoneMode(int, int, int, int, int);
int __cdecl d2_CheckKanoneFireInput(char*);
int __cdecl d2_FireKanone(void*, char*);
void __cdecl d2_DestroyForm(int);
char __cdecl d3_DestroyObject(int);
void __cdecl d2_ShowStatusBanner(char*);
void __cdecl d3_SetNodePosition(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);
void __cdecl d3_UpdateSceneDetailLevel(int, int);
void __cdecl d3_PrecacheAllSceneTextures(int);

#if defined(REBREW_GOLD)
#define ADDR_662D80 0x5ebbb4
#define ADDR_6A93F8 0x62a2dc
#define KANONE_FLAG_BYTE 0x14681ef
#define KANONE_CB_FN 0x57e4f0
#define KANONE_CB_ARG 0x6fa020
#define KANONE_FADE_TAG 0x5fea18
#define KANONE_TBL_START 0xfb11c0
#define KANONE_TBL_END 0xfb9200
#define KANONE_TBL_STRIDE 0x2ac
#define KANONE_STR_98 0x62a350
#define KANONE_STR_8C 0x62a340
#define KANONE_STR_90 0x62a328
#define KANONE_STR_94 0x62a310
#define KANONE_STR_9C 0x62a2fc
#define KANONE_VEC_9C 0x5eec80
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x56c8d0: addresses read from its body */
#define ADDR_662D80 0x615c80
#define ADDR_6A93F8 0x65359c
#define KANONE_FLAG_BYTE 0x147462f
#define KANONE_CB_FN 0x56c890
#define KANONE_CB_ARG 0x7261e0
#define KANONE_FADE_TAG 0x627e84
#define KANONE_TBL_START 0xfdd740
#define KANONE_TBL_END 0xfe5a80
#define KANONE_TBL_STRIDE 0x2bc
#define KANONE_STR_98 0x653610
#define KANONE_STR_8C 0x653600
#define KANONE_STR_90 0x6535e8
#define KANONE_STR_94 0x6535d0
#define KANONE_STR_9C 0x6535bc
#define KANONE_VEC_9C 0x618e00
#else
#define ADDR_662D80 0x662d80
#define ADDR_6A93F8 0x6a93f8
#define KANONE_FLAG_BYTE 0x14cf72f
#define KANONE_CB_FN 0x586bd0
#define KANONE_CB_ARG 0x77de60
#define KANONE_FADE_TAG 0x67d67c
#define KANONE_TBL_START 0x10382e0
#define KANONE_TBL_END 0x1040620
#define KANONE_TBL_STRIDE 0x2bc
#define KANONE_STR_98 0x6a946c
#define KANONE_STR_8C 0x6a945c
#define KANONE_STR_90 0x6a9444
#define KANONE_STR_94 0x6a942c
#define KANONE_STR_9C 0x6a9418
#define KANONE_VEC_9C 0x665f28
#endif
/* ADDRESS: GOLDTL 0x00586c10 */
/* ADDRESS: GOLDDE 0x0056c8d0 */
void __cdecl d2_RunKanoneUI(BUILDING_RECORD* obj)
{
    int flags;
    int tbl;
    int count;
    float v[4];
    unsigned int elapsedTicks;
    int saved[4];
    int g28;
    float p[4];
    int S[57];
	D2_CANNON_STATE* S_record = (D2_CANNON_STATE*) S;
    float f0[4];
    float f1[4];
    unsigned short idx[KANONE_ELEM_CAP];
    char* res;
    char* sp;
    int id;
    int i;
    int* g;
    float dt;

    flags = main_LoopFlags;
    *(u8*) KANONE_FLAG_BYTE = 0;
    memset(S, 0, sizeof(S));
    flags |= 0x80;
    S_record->f_68.s32 = gm_GameTicks;
    if (obj->f_61.s32 == 0)
        return;

    res = (char*) gm_LookupSlot170ByKey(obj->entity_id.s32);
    if (res == 0) {
        id = cm_SendSlotAddNCta((char*) obj);
        if (id != -1) {
            do {
                i = cm_GetCommandStatus(id);
                if (i == 0)
                    main_RunFrameLoop(i, 0x20007);
            } while (i == 0);
        }
        res = (char*) gm_LookupSlot170ByKey(obj->entity_id.s32);
        if (res == 0)
            return;
    }

    gm_SetSlotCallback(obj->entity_id.s32, (void*) KANONE_CB_FN, (void*) KANONE_CB_ARG);
    flags = (flags & 0xffffdef7) | 0x10000;
    g = (int*) d3_ActiveCamera;
    p[0] = *(float*) ((char*) g + 0x4c);
    p[1] = *(float*) ((char*) g + 0x50);
    p[2] = *(float*) ((char*) g + 0x54);
    v[0] = *(float*) ((char*) g + 0x84);
    v[1] = *(float*) ((char*) g + 0x88);
    v[2] = *(float*) ((char*) g + 0x8c);
    saved[2] = d2_DirtyMinX;
    saved[0] = d2_DirtyMaxX;
    saved[1] = d2_DirtyMaxY;
    saved[3] = d2_DirtyMinY;
    g28 = d3_CurrentContextIndex;

    d2_SetOverlayAnimation(0, 0);
    sv_ClearObjectSelection();
    ResetDisplayCounters();
    d2_ResetUiInputAndBounds();
    d2_InsideBuildingActive = 0;
    d2_HoverTextBuffer[0] = 0;
    sp = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, KANONE_FADE_TAG, 0x5a, 1);
    while (!(*(u8*) sp & 4))
        main_RunFrameLoop(0, flags | 0x100);

    count = 0;
    for (tbl = KANONE_TBL_START; tbl < KANONE_TBL_END; tbl += KANONE_TBL_STRIDE) {
        if (*(int*) (tbl - 0x10) == 0)
            continue;
        if (*(int*) tbl == 0)
            continue;
        for (id = 0; id < KANONE_ELEM_CAP; id++) {
            if (((D2_CONTROL_TL*) d2_Controls)[id].kind == 0)
                continue;
            if (((D2_CONTROL_TL*) d2_Controls)[id].value_050 != tbl - 0x1a0)
                continue;
            if (((D2_CONTROL_TL*) d2_Controls)[id].value_048 != 0)
                continue;
            idx[count++] = id;
            ((D2_CONTROL_TL*) d2_Controls)[id].value_048 = 1;
        }
    }

    d3_SetViewport(d2_ViewportWidth,
                 (float) d2_ScreenHeight - 150.0f,
                 0.0f, 75.0f,
                 d3_ViewportZNear, d3_ViewportZFar, d3_ProjectionDist,
                 d2_ViewportWidth, d2_ScreenHeight);
    i = 0;
    d2_DirtyMinX = 0;
    d2_DirtyMaxX = d2_ViewportWidth;
    d2_DirtyMaxY = 0x4b;
    d2_DirtyMinY = d2_ScreenHeight - 0x4b;
    d2_UpdateHudVisibility(0);
    g = (int*) d3_ActiveCamera;
    p[0] = *(float*) ((char*) g + 0x4c);
    p[1] = *(float*) ((char*) g + 0x50);
    p[2] = *(float*) ((char*) g + 0x54);
    v[0] = *(float*) ((char*) g + 0x84);
    v[1] = *(float*) ((char*) g + 0x88);
    v[2] = *(float*) ((char*) g + 0x8c);
    d3_SelectSceneContext(0, 0);
    if (d3_ActiveSky != 0)
        d3_ResetSkyDomeNormals((char*) d3_ActiveSky, 1);

    d3_ComputeObjectWorldBounds(f0, f1, (char*) obj->f_61.s32);
    if (d2_ActiveCannonUiState[0] != obj->entity_id.s32) {
        d2_ActiveCannonUiState[0] = obj->entity_id.s32;
        d2_ActiveCannonUiState[5] = 0;
        d2_ActiveCannonUiState[6] = 0;
        d2_ActiveCannonUiState[7] = 0;
        d2_ActiveCannonUiState[2] = *(int*) &v[0];
        d2_ActiveCannonUiState[3] = *(int*) &v[1];
        d2_ActiveCannonUiState[4] = *(int*) &v[2];
    }

    d3_TransformPoint((char*) obj->f_61.s32, (float*) (obj->f_61.p + 0x4c), (float*) S);
    dt = (f1[1] - f0[1]) * 0.800000012f;
    S_record->f_10.s32 = d2_ActiveCannonUiState[2];
    S_record->f_14.s32 = d2_ActiveCannonUiState[3];
    S_record->f_18.s32 = d2_ActiveCannonUiState[4];
    S_record->f_4 += dt;
    {
        float anchor[3];
        anchor[1] = S_record->f_14.f32;
        anchor[2] = S_record->f_18.f32;
        anchor[0] = 0.0f;
        S_record->f_98 = d3_CreateSceneModelObject(0, d3_ZeroVec4, anchor, (char*) KANONE_STR_98);
    }
    *(char**) ((char*) S + 0x8c) = d3_CreateSceneModelObject((int) S_record->f_98, d3_ZeroVec4, (float*) ADDR_662D80, (char*) KANONE_STR_8C);
    S_record->f_90.p = d3_CreateSceneModelObject((int) S_record->f_98, d3_ZeroVec4, (float*) ADDR_662D80, (char*) KANONE_STR_90);
    S_record->f_94.p = d3_CreateSceneModelObject((int) S_record->f_98, d3_ZeroVec4, (float*) ADDR_662D80, (char*) KANONE_STR_94);
    S_record->f_a0 = d2_ActiveCannonUiState[7];
    S_record->f_20 = 0.0f;
    d3_SetNodePosition(S_record->f_98, (float*) S);
    d3_SetObjectRotation(S_record->f_98, (float*) ((char*) S + 0x10));
    S_record->f_9c = d3_CreateSceneModelObject((int) S_record->f_98, (float*) KANONE_VEC_9C, (float*) ADDR_662D80, (char*) KANONE_STR_9C);
    d3_ApplyObjectAnimation(S_record->f_9c, (char*) ADDR_6A93F8, 1);
#if defined(REBREW_GOLD)
    *(u8*) (S_record->f_9c + 0x212) = (((u8) (S_record->f_9c)[0x212] & 0xf7) | 4);
    *(u8*) (S_record->f_9c + 0x212) |= 0x40;
    *(u8*) (S_record->f_9c + 0x211) &= 0xfd;
#else
    *(u8*) (S_record->f_9c + 0x216) = (((u8) (S_record->f_9c)[0x216] & 0xfd) | 1);
    *(u8*) (S_record->f_9c + 0x216) |= 0x10;
    *(u8*) (S_record->f_9c + 0x214) &= 0x7f;
#endif
    d2_ClearSurface((void*) d2_ScreenSurface);
    main_RunFrameLoop(0, 0x86);
    d2_ClearSurface((void*) d2_ScreenSurface);
    d2_ReleaseOverlaySprite(sp);

    sp = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, KANONE_FADE_TAG, 0x5a, 0xa);
    d2_CreateCannonControls((int) S, (int) res);
    d2_UpdateKanoneDialog((char*) obj, (char*) S, res);
    if (S_record->f_a0 > S_record->f_dc)
        S_record->f_a0 = S_record->f_dc;
    for (i = 0; i < 3; i++)
        d3_SetObjectVisible(*(char**) ((char*) S + 0x8c + i * 4), 0);
    d3_SetObjectVisible(*(char**) ((char*) S + 0x8c + S_record->f_a0 * 4), 1);
    d3_SetSubtreeVisible(obj->f_61.s32, 0);
    he_SetGfxInfoEnabledByKey(obj->f_61.s32, 0);
    d2_DialogButtonAction = -1;
    d3_UpdateCannonAimMatrices((char*) S);
    *(int*)(d2_KanoneHitTable + 0x70) = -1;
    *(int*)(d2_KanoneHitTable + 0x38) = -1;
    *(int*)(d2_KanoneHitTable + 0x0) = -1;
    while (main_RunFrameLoop((int)d2_RunKanoneUI, 0x2656c7)) {
        d2_UpdateHudVisibility(0);
        S_record->f_6c.u32 = gm_GameTicks;
        elapsedTicks = (unsigned int)gm_GameTicks - S_record->f_68.u32;
        dt = (float) elapsedTicks * 0.013513514f;
        if (*(int*) (res + 4) == 0
            && (io_RightButtonReleased != 0
                || (d2_DialogButtonAction != -1
                    && d2_CurrentElementId == S_record->f_bc))) {
            d2_DialogCloseRequested = 1;
        } else {
            d2_UpdateKanoneCamera((char*) S, dt);
            d3_UpdateCannonAimCamera((char*) S);
            d2_UpdateKanoneDialog((char*) obj, (char*) S, res);
            d2_UpdateDealSummaryLog((char*) S);
            if (*(int*) (res + 4) == 0) {
                if (d2_DialogButtonAction != -1) {
                    if (d2_CurrentElementId == S_record->f_c8)
                        d2_SwitchKanoneMode((int) obj, (int) S, (int) res, 0, 0x2656c7);
                    else if (d2_CurrentElementId == S_record->f_cc)
                        d2_SwitchKanoneMode((int) obj, (int) S, (int) res, 1, 0x2656c7);
                    else if (d2_CurrentElementId == S_record->f_d0)
                        d2_SwitchKanoneMode((int) obj, (int) S, (int) res, 2, 0x2656c7);
                }
                if (*(int*) (res + 4) == 0 && d2_CheckKanoneFireInput((char*) S)) {
                    d2_FireKanone(S, (char*) obj);
                    *(int*)(d2_KanoneHitTable + 0x70) = -1;
                    *(int*)(d2_KanoneHitTable + 0x38) = -1;
                    *(int*)(d2_KanoneHitTable + 0x0) = -1;
                }
            }
        }
        S_record->f_68.s32 = S_record->f_6c.s32;
    }

    d2_ShowStatusBanner(str_empty);
    sp = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, KANONE_FADE_TAG, 0x5a, 1);
    while (!(*(u8*) sp & 4))
        main_RunFrameLoop(0, flags);
    d2_DestroyForm(S_record->f_a4);
    d2_DestroyForm(S_record->f_c0);
    d2_DestroyForm(S_record->f_74);
    d2_DestroyElement(S_record->f_d4);
    d2_DestroyElement(S_record->f_d8);
    if (S_record->f_8c != 0)
        d3_DestroyObject(S_record->f_8c);
    if (S_record->f_90.s32 != 0)
        d3_DestroyObject(S_record->f_90.s32);
    if (S_record->f_94.s32 != 0)
        d3_DestroyObject(S_record->f_94.s32);
    if (S_record->f_9c != 0)
        d3_DestroyObject((int) S_record->f_9c);
    if (S_record->f_98 != 0)
        d3_DestroyObject((int) S_record->f_98);
    d3_SetSubtreeVisible(obj->f_61.s32, 1);
    he_SetGfxInfoEnabledByKey(obj->f_61.s32, 1);
    for (i = 0; i < count; i++)
        ((D2_CONTROL_TL*)d2_Controls)[idx[i]].value_048 = 0;
    d3_SetViewport((d3_ViewportRight_2 - d3_ViewportLeft_2),
                 (d3_ViewportBottom_2 - d3_ViewportTop_2),
                 d3_ViewportLeft_2, d3_ViewportTop_2,
                 d3_ViewportZNear, d3_ViewportZFar, d3_ProjectionDist,
                 d2_ViewportWidth, d2_ScreenHeight);
    d2_DirtyMinX = saved[2];
    d2_DirtyMaxX = saved[0];
    d2_DirtyMaxY = saved[1];
    d2_DirtyMinY = saved[3];
    d2_UpdateHudVisibility(1);
    d2_RestoreHudPanels();
    d3_SelectSceneContext(g28, 0);
    if (d3_ActiveSky != 0)
        d3_ResetSkyDomeNormals((char*) d3_ActiveSky, 1);
    d3_SetNodePosition((char*) d3_ActiveCamera, p);
    d3_SetObjectRotation((char*) d3_ActiveCamera, v);
    d3_UpdateSceneDetailLevel(d3_CurrentFloor, 0);
    d3_PrecacheAllSceneTextures(1);
    d2_ReleaseOverlaySprite(sp);
    d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, KANONE_FADE_TAG, 0x5a, 0xa);
    gm_SetSlotCallback(obj->entity_id.s32, 0, 0);
}
