extern int d2_DialogCloseRequested;
typedef unsigned char u8;
typedef unsigned short u16;

int __cdecl gm_CanEnterGebaeude(char*);
void __cdecl d2_ResetUiInputAndBounds(void);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl sv_ResetSelectionState(void);
void __cdecl sv_ClearObjectSelection(void);
int __cdecl sb_PlayVoice(int, void*, int, int, int, int, int);
int __cdecl gm_QueryEntities(int, int, int, int);
void __cdecl sb_LoadBuildingVoiceBanks(char*);
int __cdecl init_LoadObjektScene(int);
void __cdecl d3_DeinitUniverse(int);
int __cdecl d3_SelectSceneContext(int, int);
void __cdecl d3_InitUniverse(int);
int __cdecl d3_TraverseSceneObjects(void*, int, int, void*);
void __cdecl ch_PreloadBuildingMotions(char*);
void __cdecl d3_UpdateBuildingView(char*, int);
void __cdecl d3_SetupInteriorScene(char*, char*);
void __cdecl d3_SetNodePosition(void*, void*);
void __cdecl d3_SetObjectRotation(void*, void*);
int __cdecl gm_GetBuildingTypeCategory(int);
int __cdecl CompareVector3WithinTolerance(float* a, float* b, float eps);
void __cdecl d2_DispatchTutorialInput(int, void*, int, int);
int __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(void*);
void __cdecl evt_WaitForScriptExit(int);
void __cdecl d3_CleanupBuildingScene(char*);
void __cdecl d3snd_FreeObjectSoundBanks(void);
void __cdecl d3_ResetWorldSceneState(void);
void __cdecl d2_RunDefaultBuildingInterior(void*);
void __cdecl d2_RunCharacterActionsHud(int, void*);
void __cdecl d2_RunSabotageActionsHud(int, void*);
void __cdecl d2_RunWeinschrankMenu(int, void*);
void __cdecl d2_RunRhetoricActionsHud(int, void*);
void __cdecl d2_RunSocialActionsHud(int, void*);
void __cdecl d2_RunGeliebteHud(int, void*);
void __cdecl d2_RunWirtshausTableMenu(int, void*);
void __cdecl d2_RunTutorialSchmiedeHud(int, void*);
void __cdecl d2_RunTischlereiInteriorHud(int, void*);
void __cdecl d2_RunMixingProductionMenu(int, void*);
void __cdecl d2_RunIdleBuildingInterior0xd6(int, void*);
void __cdecl d2_RunAlchemistCreatureHud(int, void*);
void __cdecl d2_RunSteinmetzMenu(int, void*);
void __cdecl d2_RunBankContactMenu(int, void*);
void __cdecl d2_RunKircheMenu(int, void*);
void __cdecl d2_RunKircheAltarMenu(int, void*);
void __cdecl d2_RunKerkerplanHotspot(int, void*);
void __cdecl d2_RunKerkermeisterMenu(int, void*);
void __cdecl d2_RunIdleBuildingInterior0xbb(int, void*);
void __cdecl d2_RunRaeuberlagerMenu(int, void*);
void __cdecl d2_RunIdleBuildingInterior0x4d(int, void*);
void __cdecl d2_RunWachstubeMenu(int, void*);
void __cdecl d2_RunWachstubeRegenMenu(int, void*);
void __cdecl d2_RunKerkerZelleMenu(int, void*);
void __cdecl d2_RunBeichtstuhlMenu(int, void*);
void __cdecl d2_RunParfumerieProductionMenu(int, void*);
void __cdecl d2_RunWirtshausContactMenu(int, void*);
void __cdecl d2_RunBrauenMenu(int, void*);
void __cdecl d2_RunRathausMenu(int, void*);
void __cdecl d2_RunRathausCouncilMenu(int, void*);
void __cdecl d2_RunStadtkasseMenu(int, void*);
void __cdecl d2_RunZunftLevel2Menu(int, void*);
void __cdecl d2_RunSchreibstubeMenu(int, void*);
void __cdecl d2_RunZunftPreismanipMenu(int, void*);
void __cdecl d2_RunZunftMenu(int, void*);
void __cdecl d2_RunWachhofRegenMenu(int, void*);
void __cdecl d2_RunZollamtMenu(int, void*);
void __cdecl d2_RunRazziaWacheMenu(int, void*);
void __cdecl d2_RunAlchemistMenu(int, void*);
void __cdecl d2_RunSchneiderMenu(int, void*);
void __cdecl d2_RunDomizilKabinettMenu(int, void*);
void __cdecl d2_RunDomizilKanoneMenu(int, void*);
extern unsigned int d3_LastSceneScriptTick;
extern char ch_StepSampleName[];
char* __cdecl strcpy(char*, const char*);
#include "Develop/DieGildeAddOn/game/game_data.h"
void __cdecl d3_ClearAuxSlotState(char*);
#if defined(REBREW_GOLDDE)
#define VISIT_MSG 0x71d7ec
#define VISIT_FLAGS 0xfe8595
#define VISIT_STRIDE 0x3dc
#elif defined(REBREW_GOLD)
#define VISIT_MSG 0x6f2314
#define VISIT_FLAGS 0xfd7f75
#define VISIT_STRIDE 0x3e0
#else
#define VISIT_MSG 0x7746d0
#define VISIT_FLAGS 0x1043695
#define VISIT_STRIDE 0x3dc
#endif
/* ADDRESS: GOLDTL 0x005a76b0 */
/* ADDRESS: GOLDDE 0x0058c3b0 */
int __cdecl gm_RunGebaeudeVisit(char* o, int p2)
{
    int r;
    int x;
    int i;
    int t;
    struct { float pos[4]; float rot[3]; } saved;
    char* msg;
    u8 c;

    r = -1;
    if (gm_CanEnterGebaeude(o) == 0) {
        *&d2_InsideBuildingActive = 0;
        return 0;
    }
    d2_ResetUiInputAndBounds();
    main_RunFrameLoop((void*) gm_RunGebaeudeVisit, 0x20007);
    d3_LastSceneScriptTick = 0;
    sv_ResetSelectionState();
    sv_ClearObjectSelection();
    x = *&d3_CurrentContextIndex;
    *(int*) VISIT_MSG = 0;
    *(u16*) (o + 0x29) = p2;
    *(int*) &saved.pos[0] = *(int*) &d3_SavedCameraPos;
    *(int*) &saved.pos[1] = *(int*) &d3_SavedCameraPosY;
    *(int*) &saved.pos[2] = *(int*) &d3_SavedCameraPosZ;
    *(int*) &saved.rot[0] = *(int*) &d3_CameraTargetRotation;
    *(int*) &saved.rot[1] = *(int*) &d3_CameraTargetRotY;
    *(int*) &saved.rot[2] = *(int*) &d3_CameraTargetRotZ;
    if (p2 == 0)
        *(int*) &d2_VisitedBuilding = 0;
    if (*(u16*) (o + 0x27) == *(u16*) &gm_LocalPlayerSlot)
        sb_PlayVoice(d3snd_DoorRoomSampleBank, "EigenesGebaeudeBetreten_s", 1, 0x3f, 0x7f, 0, 0);
    else
        sb_PlayVoice(d3snd_DoorRoomSampleBank, "FremdesGeschaeftBetreten_s", 1, 0x3f, 0x7f, 0, 0);
    strcpy(ch_StepSampleName, "normal_s");

    gm_QueryEntities(*(int*) (o + 0x5d), 1, 0, *(u16*) (o + 0x29));
    sb_LoadBuildingVoiceBanks(o);

    do {
        main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
        msg = (char*) gm_QueryEntities(*(int*) (o + 0x5d), 1, 0, *(u16*) (o + 0x29));
        if (msg != 0) {
            c = ((u8*) &init_SceneContextIndices)[*(u16*) msg];
            if (c != 0xfe) {
                if (c == 0xff ||
                    *(signed char*) (VISIT_FLAGS + VISIT_STRIDE * (int) (signed char) c) != 0) {
                    d2_SuppressOverlay = 1;
                    main_RunFrameLoop((void*) 0, 0x603c7);
                    main_RunFrameLoop((void*) 0, 0x603c7);
                    init_LoadObjektScene(*(u16*) msg);
                    d2_SuppressOverlay = 0;
                }
                if (*&d3_CurrentContextIndex != 0)
                    d3_DeinitUniverse(3);
                *(int*) &d2_VisitedBuilding = (int) o;
                *(int*) &sv_SelectedBuilding = (int) msg;
                *&evt_ActiveContextId = *(int*) (msg + 2);
                ch_RenderSceneId = *(int*) (o + 1);
                ch_RenderSectorId = *(int*) (msg + 2);
                *(u16*) (o + 0x29) = *(u16*) msg;
                d3_SelectSceneContext((signed char) ((u8*) &init_SceneContextIndices)[*(u16*) msg], 0);
                d3_InitUniverse(3);
                d3_TraverseSceneObjects((void*) *&d3_ActiveScene, 0, 0xe0, (void*) d3_ClearAuxSlotState);
                ch_PreloadBuildingMotions(o);
                t = *(int*) &d2_VisitedBuilding;
                d3_UpdateBuildingView((char*) t, *(u16*) (t + 0x29));
                d3_SetupInteriorScene((char*) *(int*) &d2_VisitedBuilding, (char*) *(int*) &sv_SelectedBuilding);
                t = *(int*) &d3_ActiveCamera;
                d3_SetNodePosition((void*) t, (char*) t + 0x5c);
                t = *(int*) &d3_ActiveCamera;
                d3_SetObjectRotation((void*) t, (char*) t + 0x90);
                t = *&d3_ActiveScene;
                if (t != 0) {
                    i = *(int*) (t + 0x3c8);
                    if (i != 0) {
                        if (*(int*) (i + 0x210) != 0)
                            ((void (__cdecl*) (int, int, int, int)) *(int*) (i + 0x210))
                                (t, 4, i + 0x214, 0);
                    }
                }
                r = *&evt_LastGfxScriptId;
                if (*(u16*) (o + 0x27) != *(u16*) &gm_LocalPlayerSlot) {
                    i = gm_GetBuildingTypeCategory(*(u8*) o);
                    if (i == 1 || i == 8) {
                        if (CompareVector3WithinTolerance((char*) *(void**) &d3_ActiveCamera + 0x114,
                                         (void*) &d3_ZeroVec4, 0.1f) == 0) {
                            if (CompareVector3WithinTolerance((char*) *(void**) &d3_ActiveCamera + 0x120,
                                             (void*) &d3_ZeroVec4, 0.1f) == 0) {
                                t = *(int*) &d3_ActiveCamera;
                                d3_SetNodePosition((void*) t, (char*) t + 0x114);
                                t = *(int*) &d3_ActiveCamera;
                                d3_SetObjectRotation((void*) t, (char*) t + 0x120);
                            }
                        }
                    }
                }
                t = *(int*) &d3_ActiveCamera;
                *(int*) &d3_SavedCameraPos = *(int*) (t + 0x4c);
                *(int*) &d3_SavedCameraPosY = *(int*) (t + 0x50);
                *(int*) &d3_SavedCameraPosZ = *(int*) (t + 0x54);
                *(int*) &d3_CameraTargetRotation = *(int*) (t + 0x84);
                *(int*) &d3_CameraTargetRotY = *(int*) (t + 0x88);
                *(int*) &d3_CameraTargetRotZ = *(int*) (t + 0x8c);
                d3_CameraHorizontalIndex = 0;
                d3_CameraVerticalStep = 0;
            }
            d2_DispatchTutorialInput(0x19, msg, 0, 0);
            switch (*(u16*) msg) {
    case 0x13:
        d2_RunCharacterActionsHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x14:
        d2_RunSabotageActionsHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x16:
        d2_RunWeinschrankMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x15:
        d2_RunRhetoricActionsHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x17:
        d2_RunSocialActionsHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x18:
        d2_RunGeliebteHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x1f:
        d2_RunWirtshausTableMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x74:
        d2_RunTutorialSchmiedeHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x85:
        d2_RunTischlereiInteriorHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xcf:
        d2_RunMixingProductionMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xd6:
        d2_RunIdleBuildingInterior0xd6(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xdd:
        d2_RunAlchemistCreatureHud(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x9b:
        d2_RunSteinmetzMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xa5:
        d2_RunBankContactMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xe5:
    case 0xe6:
        d2_RunKircheMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xf0:
        d2_RunKircheAltarMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xb7:
        d2_RunKerkerplanHotspot(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xba:
        d2_RunKerkermeisterMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xbb:
        d2_RunIdleBuildingInterior0xbb(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x54:
        d2_RunRaeuberlagerMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x4d:
        d2_RunIdleBuildingInterior0x4d(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x5c:
        d2_RunWachstubeMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x60:
        d2_RunWachstubeRegenMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x65:
        d2_RunKerkerZelleMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xf2:
        d2_RunBeichtstuhlMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x118:
        d2_RunParfumerieProductionMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x120:
        d2_RunWirtshausContactMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x12e:
        d2_RunBrauenMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x10e:
        d2_RunRathausMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x110:
        d2_RunRathausCouncilMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x114:
        d2_RunStadtkasseMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x137:
        d2_RunZunftLevel2Menu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0xf7:
        d2_RunSchreibstubeMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x138:
        d2_RunZunftPreismanipMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x139:
        d2_RunZunftMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x145:
        d2_RunWachhofRegenMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x146:
        d2_RunZollamtMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x14c:
        d2_RunRazziaWacheMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x24b:
        d2_RunAlchemistMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x29e:
        d2_RunSchneiderMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x266:
        d2_RunDomizilKabinettMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
    case 0x256:
        d2_RunDomizilKanoneMenu(*(int*)&d2_VisitedBuilding, msg);
        break;
            default:
                d2_RunDefaultBuildingInterior(msg);
                break;
            }
            d2_DispatchTutorialInput(0x1a, msg, 0, 0);
            *(int*) VISIT_MSG = (int) msg;
            if (r != -1) {
                msg = (char*) evt_FindScriptById(r);
                if (msg != 0) {
                    evt_RequestScriptExit(msg);
                    evt_WaitForScriptExit(*(int*) (msg + 0x100));
                }
            }
            t = *&d3_ActiveScene;
            if (t != 0) {
                i = *(int*) (t + 0x3c8);
                if (i != 0) {
                    if (*(int*) (i + 0x294) != 0) {
                        ((void (__cdecl*) (int, int, int, int)) *(int*) (i + 0x294))
                            (t, 5, i + 0x298, 0);
                    }
                }
            }
            i = *&evt_LastGfxScriptId;
            if (i != -1)
                evt_WaitForScriptExit(i);
            d3_CleanupBuildingScene(o);
            d2_SceneOverlayModalCount = 1;
            if (*(int*) &d2_VisitedBuilding == 0) {
                d2_DialogCloseRequested = 1;
                d3_DeinitUniverse(3);
            }
        }
    } while (main_RunFrameLoop((void*) gm_RunGebaeudeVisit, 0x67fff) != 0);

    sv_ResetSelectionState();
    sv_ClearObjectSelection();
    *&d2_SelectedPerson = 0;
    d3snd_FreeObjectSoundBanks();
    d3_SelectSceneContext(x, 0);
    *&evt_ActiveContextId = 0;
    ch_RenderSceneId = -1;
    ch_RenderSectorId = -1;
    *(int*) &d2_VisitedBuilding = 0;
    *(int*) &sv_SelectedBuilding = 0;
    d3_ResetWorldSceneState();
    *(int*) &d3_SavedCameraPos = *(int*) &saved.pos[0];
    *(int*) &d3_SavedCameraPosY = *(int*) &saved.pos[1];
    *(int*) &d3_SavedCameraPosZ = *(int*) &saved.pos[2];
    *(int*) &d3_CameraTargetRotation = *(int*) &saved.rot[0];
    *(int*) &d3_CameraTargetRotY = *(int*) &saved.rot[1];
    *(int*) &d3_CameraTargetRotZ = *(int*) &saved.rot[2];
    return sb_PlayVoice(d3snd_DoorRoomSampleBank, "GebaeudeVerlassen_s", 1, 0x3f, 0x7f, 0, 0);
}
