#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>
#include <string.h>
extern char d2_UiCenterScale[];
extern char d3_FloorFogClampEnabled;
extern char* cm_PacketDeltaBase;
extern float d3_FogDistanceScale;
extern float d3_ProjectionDist;
extern int cut_SkipMode;
extern int d2_HudVisibleFlag;
extern int d3_FogDensitySetting;
extern int d3_ViewportZFar;
extern void cut_UpdateClock(void);

extern double dbl_6640e8;
extern double dbl_6629c8;

int gm_LookupEntityRecordById(int id);
void main_RunFrameLoop(int handler_fn, int flags);
int d2_StartScreenFade(int left, int top, int width, int height, char* textureName, int duration_ticks, int fade_flags);
void tb_OpenFunction(char* a, int b);
void d2_SetOverlayAnimation(int a, int b);
void d2_ClearBackdropResource(void);
void d3_SetViewport(float a, float b, float c, float d, int e, int f, int g, int h, int i);
int d2_LoadForm(int a, int b, char* c);
void d2_CenterForm(int a, int b);
void d2_SetFormVisibility(int a, int b);
void d2_DestroyForm(int a);
void tb_CloseFunction(char* a);
void d3_SelectSceneContext(int a, int b);
void d3_ResetSkyDomeNormals(int a, int b);
void d3_UpdateSceneDetailLevel(int a, int b);
void d2_ReleaseOverlaySprite(int a);
void cm_BeginPacketFieldDelta(int a, int b);
void cm_AppendCommandSyncField(int a, int b, char* c, int* d);

#else
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>
#include <string.h>

extern double dbl_6640e8;
extern double dbl_6629c8;
extern char d3_FloorFogClampEnabled;
extern int d3_FogDensitySetting;
extern float d3_FogDistanceScale;
extern float d2_UiCenterScale;
extern float d3_ViewportZNear;
extern float d3_ViewportZFar;
extern float d3_ProjectionDist;
extern int d2_HudVisibleFlag;
extern int cm_PacketDeltaBase;
/* The unnamed globals carry their GOLDTL address; the other editions map them to their own. */
#if defined(REBREW_GOLD)
#define g_6b5c34 g_631064
#define g_9a9648 cut_SavedContextIndex
#define g_9b0020 g_92bee0
#define g_9b0e00 g_92cac0
#elif defined(REBREW_GOLDDETL)
#define g_6b5c34 g_65ef54
#define g_9a9648 g_9516d0
#define g_9b0020 g_9580a0
#define g_9b0e00 g_958c80
#endif
extern int g_6b5c34;
extern int g_9a9648;
extern unsigned short g_9b0020[];
extern int g_9b0e00;

void cut_UpdateClock(void);

int gm_LookupEntityRecordById(int id);
void main_RunFrameLoop(int handler_fn, int flags);
int d2_StartScreenFade(int left, int top, int width, int height, char* textureName, int duration_ticks, int fade_flags);
void tb_OpenFunction(char* a, int b);
void d2_SetOverlayAnimation(int a, int b);
void d2_ClearBackdropResource(void);
void d3_SetViewport(float w, float h, float x, float y, float znear, float zfar, float dist, int sw, int sh);
int d2_LoadForm(int a, int b, char* c);
void d2_CenterForm(int a, int b);
void d2_SetFormVisibility(int a, int b);
void d2_DestroyForm(int a);
void tb_CloseFunction(char* a);
void d3_SelectSceneContext(int a, int b);
void d3_ResetSkyDomeNormals(int a, int b);
void d3_UpdateSceneDetailLevel(int a, int b);
void d2_ReleaseOverlaySprite(int a);
void cm_BeginPacketFieldDelta(int a, int b);
void cm_AppendCommandSyncField(int a, int b, char* c, int* d);

#endif
/* ADDRESS: GOLDTL 0x004e5a00 */
/* ADDRESS: GOLDDETL 0x004d2250 */
/* ADDRESS: GOLDDE 0x004e4060 */
void cut_ExecuteCutscene(int* event)
{
#if defined(REBREW_GOLD)
#if defined(REBREW_GOLDDETL)
#define CUT_SCENE_VA_4E4A60 ((int) cut_UpdateClock)
#define CUT_SCENE_VA_66291C 0x61583c
#define CUT_SCENE_VA_662D98 0x615c98
#define CUT_SCENE_VA_675308 ((int) &ch_GameWalkSpeedScale)
#define CUT_SCENE_VA_6791C8 0x623ef0
#define CUT_SCENE_VA_67A964 ((int) &d3_FogDistanceScale)
#define CUT_SCENE_VA_67D368 ((int) d2_UiCenterScale)
#define CUT_SCENE_VA_67D67C ((int) "BLACK")
#define CUT_SCENE_VA_68BFB8 0x6365f0
#define CUT_SCENE_VA_68BFBC ((int) &cut_TurnDurationTicks)
#define CUT_SCENE_VA_68BFC0 ((int) &cut_DuelHudFormId)
#define CUT_SCENE_VA_68D58C 0x637b80
#define CUT_SCENE_VA_68D5B0 0x637ba4
#define CUT_SCENE_VA_68D5C8 0x637bbc
#define CUT_SCENE_VA_68D5EC 0x637be0
#define CUT_SCENE_VA_68D604 0x637bf8
#define CUT_SCENE_VA_6A2BE0 ((int) &d2_HudVisibleFlag)
#define CUT_SCENE_VA_6A3764 ((int) &d3_ViewportLeft_2)
#define CUT_SCENE_VA_6A3768 ((int) &d3_ViewportTop_2)
#define CUT_SCENE_VA_6A376C ((int) &d3_ViewportRight_2)
#define CUT_SCENE_VA_6A3770 ((int) &d3_ViewportBottom_2)
#define CUT_SCENE_VA_6B5C34 0x65ef54
#define CUT_SCENE_VA_6B8010 ((int) &d3_CurrentContextIndex)
#define CUT_SCENE_VA_6B8061 ((int) &d3_FloorFogClampEnabled)
#define CUT_SCENE_VA_6B8300 ((int) &d3_CurrentFloor)
#define CUT_SCENE_VA_6B89C0 0x661ce0
#define CUT_SCENE_VA_772F2C ((int) &cut_DuelTurnCounter)
#define CUT_SCENE_VA_772F3C ((int) &cut_SkipMode)
#define CUT_SCENE_VA_772F40 0x71c260
#define CUT_SCENE_VA_772F50 0x71c270
#define CUT_SCENE_VA_7746C4 ((int) &d2_VisitedBuilding)
#define CUT_SCENE_VA_7746C8 ((int) &d2_InteriorBuilding)
#define CUT_SCENE_VA_7747B0 ((int) &gm_ClientModeFlags)
#define CUT_SCENE_VA_774970 ((int) &gm_LocalPlayerSlot)
#define CUT_SCENE_VA_77666C ((int) &d3_FogDensitySetting)
#define CUT_SCENE_VA_7E3A40 0x78bd40
#define CUT_SCENE_VA_7E3A44 0x78bd44
#define CUT_SCENE_VA_7E3A48 0x78bd48
#define CUT_SCENE_VA_7E3A50 ((int) d3_CameraTargetRotation)
#define CUT_SCENE_VA_7E3A54 0x78bd54
#define CUT_SCENE_VA_7E3A58 0x78bd58
#define CUT_SCENE_VA_7E46AC ((int) &main_LoopFlags)
#define CUT_SCENE_VA_7F4CA0 ((int) gm_EntitySlotTable)
#define CUT_SCENE_VA_9A9648 0x9516d0
#define CUT_SCENE_VA_9B0020 0x9580a0
#define CUT_SCENE_VA_9B0940 0x9587c0
#define CUT_SCENE_VA_9B0E00 0x958c80
#define CUT_SCENE_VA_9B0E20 0x958ca0
#define CUT_SCENE_VA_9B43E0 0x95c260
#define CUT_SCENE_VA_AED32C ((int) &cm_PacketDeltaBase)
#define CUT_SCENE_VA_100F8C0 ((int) d2_HoverTextBuffer)
#define CUT_SCENE_VA_1015EA0 ((int) &d2_Controls)
#define CUT_SCENE_VA_1040480 ((int) &d2_DirtyMaxX)
#define CUT_SCENE_VA_1040484 0xfe58e4
#define CUT_SCENE_VA_1040488 ((int) &d2_DirtyMinX)
#define CUT_SCENE_VA_104048C 0xfe58ec
#define CUT_SCENE_VA_1040490 0xfe58f0
#define CUT_SCENE_VA_1040494 0xfe58f4
#define CUT_SCENE_VA_10421A0 ((int) &d3_ViewportZFar)
#define CUT_SCENE_VA_10432A4 ((int) &d3_ProjectionDist)
#define CUT_SCENE_VA_10529C8 0xff78c8
#define CUT_SCENE_CONTROL_COUNT 0x300
#define CUT_SCENE_DISPLAY_FLAGS 0x10080
#else
#define CUT_SCENE_VA_4E4A60 ((int) cut_UpdateClock)
#define CUT_SCENE_VA_66291C 0x66291c
#define CUT_SCENE_VA_662D98 0x662d98
#define CUT_SCENE_VA_675308 ((int) &ch_GameWalkSpeedScale)
#define CUT_SCENE_VA_6791C8 0x6791c8
#define CUT_SCENE_VA_67A964 0x67a964
#define CUT_SCENE_VA_67D368 0x67d368
#define CUT_SCENE_VA_67D67C 0x67d67c
#define CUT_SCENE_VA_68BFB8 0x68bfb8
#define CUT_SCENE_VA_68BFBC 0x68bfbc
#define CUT_SCENE_VA_68BFC0 0x68bfc0
#define CUT_SCENE_VA_68D58C 0x68d58c
#define CUT_SCENE_VA_68D5B0 0x68d5b0
#define CUT_SCENE_VA_68D5C8 0x68d5c8
#define CUT_SCENE_VA_68D5EC 0x68d5ec
#define CUT_SCENE_VA_68D604 0x68d604
#define CUT_SCENE_VA_6A2BE0 0x6a2be0
#define CUT_SCENE_VA_6A3764 0x6a3764
#define CUT_SCENE_VA_6A3768 0x6a3768
#define CUT_SCENE_VA_6A376C 0x6a376c
#define CUT_SCENE_VA_6A3770 0x6a3770
#define CUT_SCENE_VA_6B5C34 0x6b5c34
#define CUT_SCENE_VA_6B8010 0x6b8010
#define CUT_SCENE_VA_6B8061 0x6b8061
#define CUT_SCENE_VA_6B8300 0x6b8300
#define CUT_SCENE_VA_6B89C0 0x6b89c0
#define CUT_SCENE_VA_772F2C 0x772f2c
#define CUT_SCENE_VA_772F3C 0x772f3c
#define CUT_SCENE_VA_772F40 0x772f40
#define CUT_SCENE_VA_772F50 0x772f50
#define CUT_SCENE_VA_7746C4 0x7746c4
#define CUT_SCENE_VA_7746C8 0x7746c8
#define CUT_SCENE_VA_7747B0 0x7747b0
#define CUT_SCENE_VA_774970 0x774970
#define CUT_SCENE_VA_77666C 0x77666c
#define CUT_SCENE_VA_7E3A40 0x7e3a40
#define CUT_SCENE_VA_7E3A44 0x7e3a44
#define CUT_SCENE_VA_7E3A48 0x7e3a48
#define CUT_SCENE_VA_7E3A50 0x7e3a50
#define CUT_SCENE_VA_7E3A54 0x7e3a54
#define CUT_SCENE_VA_7E3A58 0x7e3a58
#define CUT_SCENE_VA_7E46AC 0x7e46ac
#define CUT_SCENE_VA_7F4CA0 0x7f4ca0
#define CUT_SCENE_VA_9A9648 0x9a9648
#define CUT_SCENE_VA_9B0020 0x9b0020
#define CUT_SCENE_VA_9B0940 0x9b0940
#define CUT_SCENE_VA_9B0E00 0x9b0e00
#define CUT_SCENE_VA_9B0E20 0x9b0e20
#define CUT_SCENE_VA_9B43E0 0x9b43e0
#define CUT_SCENE_VA_AED32C 0xaed32c
#define CUT_SCENE_VA_100F8C0 0x100f8c0
#define CUT_SCENE_VA_1015EA0 0x1015ea0
#define CUT_SCENE_VA_1040480 0x1040480
#define CUT_SCENE_VA_1040484 0x1040484
#define CUT_SCENE_VA_1040488 0x1040488
#define CUT_SCENE_VA_104048C 0x104048c
#define CUT_SCENE_VA_1040490 0x1040490
#define CUT_SCENE_VA_1040494 0x1040494
#define CUT_SCENE_VA_10421A0 0x10421a0
#define CUT_SCENE_VA_10432A4 0x10432a4
#define CUT_SCENE_VA_10529C8 0x10529c8
#define CUT_SCENE_CONTROL_COUNT 0x400
#define CUT_SCENE_DISPLAY_FLAGS 0x110080
#endif
#if defined(REBREW_GOLD)
#undef CUT_SCENE_VA_675308
#undef CUT_SCENE_VA_6B5C34
#undef CUT_SCENE_VA_68D604
#define CUT_SCENE_VA_675308 0x5f1290
#define CUT_SCENE_VA_6B5C34 0x631064
#define CUT_SCENE_VA_68D604 0x60e948
#endif
	unsigned char* e;
	int g480c;
	unsigned char fl;
	int ready = 0;
	int saved_675308 = *(int*) CUT_SCENE_VA_675308;
	int count = 0;
	int saved_6b8061 = 0;
	int saved_6b5c34 = *(int*) CUT_SCENE_VA_6B5C34;
	int flag = 0;
	int g4808;
	int g4804;
	int g4800;
	float t;
	int s3a48;
	int s3a44;
	int s3a40;
	int s3a58;
	int s3a54;
	int s3a50;
	char text[0x200];
	char* fmt;
	int obj;
	int index;
	int i;
	int n;
	int q;
	int w;
	int saved_68bfc0;
	int id2;
	int a;
	int b;
	int flags;
	int* slot;
	int* record;
	int* unit;
	int hop_addr;

	e = (unsigned char*) event;
	sprintf(text, (char*) CUT_SCENE_VA_68D604, e[8], *(int*) e);
	g4808 = *(int*) CUT_SCENE_VA_1040488;
	g4800 = *(int*) CUT_SCENE_VA_1040480;
	g4804 = *(int*) CUT_SCENE_VA_1040484;
	*(int*) CUT_SCENE_VA_9B0E00 = *(int*) CUT_SCENE_VA_6791C8;
	*(int*) CUT_SCENE_VA_9A9648 = *(int*) CUT_SCENE_VA_6B8010;
	g480c = *(int*) CUT_SCENE_VA_104048C;
	*(int*) CUT_SCENE_VA_772F2C = 0;
	d3_ResetActionTimers();
	a = 0x480;
#else
#if defined(REBREW_GOLDDETL)
#define CUT_SCENE_VA_4E4A60 0x4d1400
#define CUT_SCENE_VA_66291C 0x61583c
#define CUT_SCENE_VA_662D98 0x615c98
#define CUT_SCENE_VA_675308 ((int) &ch_GameWalkSpeedScale)
#define CUT_SCENE_VA_6791C8 0x623ef0
#define CUT_SCENE_VA_67A964 0x625544
#define CUT_SCENE_VA_67D368 0x627b70
#define CUT_SCENE_VA_67D67C ((int) &str_BLACK)
#define CUT_SCENE_VA_68BFB8 0x6365f0
#define CUT_SCENE_VA_68BFBC ((int) &cut_TurnDurationTicks)
#define CUT_SCENE_VA_68BFC0 ((int) &cut_DuelHudFormId)
#define CUT_SCENE_VA_68D58C 0x637b80
#define CUT_SCENE_VA_68D5B0 0x637ba4
#define CUT_SCENE_VA_68D5C8 0x637bbc
#define CUT_SCENE_VA_68D5EC 0x637be0
#define CUT_SCENE_VA_68D604 0x637bf8
#define CUT_SCENE_VA_6A2BE0 0x64d118
#define CUT_SCENE_VA_6A3764 ((int) &d3_ViewportLeft_2)
#define CUT_SCENE_VA_6A3768 ((int) &d3_ViewportTop_2)
#define CUT_SCENE_VA_6A376C ((int) &d3_ViewportRight_2)
#define CUT_SCENE_VA_6A3770 ((int) &d3_ViewportBottom_2)
#define CUT_SCENE_VA_6B5C34 0x65ef54
#define CUT_SCENE_VA_6B8010 ((int) &d3_CurrentContextIndex)
#define CUT_SCENE_VA_6B8061 0x661381
#define CUT_SCENE_VA_6B8300 ((int) &d3_CurrentFloor)
#define CUT_SCENE_VA_6B89C0 0x661ce0
#define CUT_SCENE_VA_772F2C ((int) &cut_DuelTurnCounter)
#define CUT_SCENE_VA_772F3C ((int) &cut_SkipMode)
#define CUT_SCENE_VA_772F40 0x71c260
#define CUT_SCENE_VA_772F50 0x71c270
#define CUT_SCENE_VA_7746C4 ((int) &d2_VisitedBuilding)
#define CUT_SCENE_VA_7746C8 ((int) &d2_InteriorBuilding)
#define CUT_SCENE_VA_7747B0 ((int) &gm_ClientModeFlags)
#define CUT_SCENE_VA_774970 ((int) &gm_LocalPlayerSlot)
#define CUT_SCENE_VA_77666C 0x71f78c
#define CUT_SCENE_VA_7E3A40 0x78bd40
#define CUT_SCENE_VA_7E3A44 0x78bd44
#define CUT_SCENE_VA_7E3A48 0x78bd48
#define CUT_SCENE_VA_7E3A50 ((int) &d3_CameraTargetRotation)
#define CUT_SCENE_VA_7E3A54 0x78bd54
#define CUT_SCENE_VA_7E3A58 0x78bd58
#define CUT_SCENE_VA_7E46AC ((int) &main_LoopFlags)
#define CUT_SCENE_VA_7F4CA0 ((int) &gm_EntitySlotTable)
#define CUT_SCENE_VA_9A9648 0x9516d0
#define CUT_SCENE_VA_9B0020 0x9580a0
#define CUT_SCENE_VA_9B0940 0x9587c0
#define CUT_SCENE_VA_9B0E00 0x958c80
#define CUT_SCENE_VA_9B0E20 0x958ca0
#define CUT_SCENE_VA_9B43E0 0x95c260
#define CUT_SCENE_VA_AED32C 0xa94eec
#define CUT_SCENE_VA_100F8C0 ((int) &d2_HoverTextBuffer)
#define CUT_SCENE_VA_1015EA0 ((int) &d2_Controls)
#define CUT_SCENE_VA_1040480 ((int) &d2_DirtyMaxX)
#define CUT_SCENE_VA_1040484 0xfe58e4
#define CUT_SCENE_VA_1040488 ((int) &d2_DirtyMinX)
#define CUT_SCENE_VA_104048C 0xfe58ec
#define CUT_SCENE_VA_1040490 0xfe58f0
#define CUT_SCENE_VA_1040494 0xfe58f4
#define CUT_SCENE_VA_10421A0 0xfe74a0
#define CUT_SCENE_VA_10432A4 0xfe81a4
#define CUT_SCENE_VA_10529C8 0xff78c8
#define CUT_SCENE_CONTROL_COUNT 0x300
#define CUT_SCENE_DISPLAY_FLAGS 0x10080
#else
#define CUT_SCENE_VA_4E4A60 0x4e4a60
#define CUT_SCENE_VA_66291C 0x66291c
#define CUT_SCENE_VA_662D98 0x662d98
#define CUT_SCENE_VA_675308 ((int) &ch_GameWalkSpeedScale)
#define CUT_SCENE_VA_6791C8 0x6791c8
#define CUT_SCENE_VA_67A964 0x67a964
#define CUT_SCENE_VA_67D368 0x67d368
#define CUT_SCENE_VA_67D67C 0x67d67c
#define CUT_SCENE_VA_68BFB8 0x68bfb8
#define CUT_SCENE_VA_68BFBC 0x68bfbc
#define CUT_SCENE_VA_68BFC0 0x68bfc0
#define CUT_SCENE_VA_68D58C 0x68d58c
#define CUT_SCENE_VA_68D5B0 0x68d5b0
#define CUT_SCENE_VA_68D5C8 0x68d5c8
#define CUT_SCENE_VA_68D5EC 0x68d5ec
#define CUT_SCENE_VA_68D604 0x68d604
#define CUT_SCENE_VA_6A2BE0 0x6a2be0
#define CUT_SCENE_VA_6A3764 0x6a3764
#define CUT_SCENE_VA_6A3768 0x6a3768
#define CUT_SCENE_VA_6A376C 0x6a376c
#define CUT_SCENE_VA_6A3770 0x6a3770
#define CUT_SCENE_VA_6B5C34 0x6b5c34
#define CUT_SCENE_VA_6B8010 0x6b8010
#define CUT_SCENE_VA_6B8061 0x6b8061
#define CUT_SCENE_VA_6B8300 0x6b8300
#define CUT_SCENE_VA_6B89C0 0x6b89c0
#define CUT_SCENE_VA_772F2C 0x772f2c
#define CUT_SCENE_VA_772F3C 0x772f3c
#define CUT_SCENE_VA_772F40 0x772f40
#define CUT_SCENE_VA_772F50 0x772f50
#define CUT_SCENE_VA_7746C4 0x7746c4
#define CUT_SCENE_VA_7746C8 0x7746c8
#define CUT_SCENE_VA_7747B0 0x7747b0
#define CUT_SCENE_VA_774970 0x774970
#define CUT_SCENE_VA_77666C 0x77666c
#define CUT_SCENE_VA_7E3A40 0x7e3a40
#define CUT_SCENE_VA_7E3A44 0x7e3a44
#define CUT_SCENE_VA_7E3A48 0x7e3a48
#define CUT_SCENE_VA_7E3A50 0x7e3a50
#define CUT_SCENE_VA_7E3A54 0x7e3a54
#define CUT_SCENE_VA_7E3A58 0x7e3a58
#define CUT_SCENE_VA_7E46AC 0x7e46ac
#define CUT_SCENE_VA_7F4CA0 0x7f4ca0
#define CUT_SCENE_VA_9A9648 0x9a9648
#define CUT_SCENE_VA_9B0020 0x9b0020
#define CUT_SCENE_VA_9B0940 0x9b0940
#define CUT_SCENE_VA_9B0E00 0x9b0e00
#define CUT_SCENE_VA_9B0E20 0x9b0e20
#define CUT_SCENE_VA_9B43E0 0x9b43e0
#define CUT_SCENE_VA_AED32C 0xaed32c
#define CUT_SCENE_VA_100F8C0 0x100f8c0
#define CUT_SCENE_VA_1015EA0 0x1015ea0
#define CUT_SCENE_VA_1040480 0x1040480
#define CUT_SCENE_VA_1040484 0x1040484
#define CUT_SCENE_VA_1040488 0x1040488
#define CUT_SCENE_VA_104048C 0x104048c
#define CUT_SCENE_VA_1040490 0x1040490
#define CUT_SCENE_VA_1040494 0x1040494
#define CUT_SCENE_VA_10421A0 0x10421a0
#define CUT_SCENE_VA_10432A4 0x10432a4
#define CUT_SCENE_VA_10529C8 0x10529c8
#define CUT_SCENE_CONTROL_COUNT 0x400
#define CUT_SCENE_DISPLAY_FLAGS 0x110080
#endif
#if defined(REBREW_GOLD)
#undef CUT_SCENE_VA_675308
#undef CUT_SCENE_VA_6B5C34
#undef CUT_SCENE_VA_68D604
#define CUT_SCENE_VA_675308 0x5f1290
#define CUT_SCENE_VA_6B5C34 0x631064
#define CUT_SCENE_VA_68D604 0x60e948
#undef CUT_SCENE_VA_9B0940
#define CUT_SCENE_VA_9B0940 0x92c600
#undef CUT_SCENE_CONTROL_COUNT
#define CUT_SCENE_CONTROL_COUNT 0x300
#define CUT_SCENE_CONTROL_SIZE 0x2ec
#define CUT_SCENE_CONTROL_KIND 0x18
#define CUT_SCENE_CONTROL_LOCK 0x38
#else
#define CUT_SCENE_CONTROL_SIZE 0x2f4
#define CUT_SCENE_CONTROL_KIND 0x20
#define CUT_SCENE_CONTROL_LOCK 0x48
#endif
#define e ((unsigned char*) event)
	int flag;
	int ready;
	float savedSpeed;
	int count;
	int savedFogClamp;
	int saved_6b5c34;
	struct {
		int maxX;
		int maxY;
		int minX;
		int minY;
	} dirty;
	struct {
		float x;
		float y;
		float z;
		float w;
	} pos;
	struct {
		float x;
		float y;
		float z;
		float w;
	} rot;
	char text[0x200];
	float t;
	int obj;
	int i;
	int n;
	int savedForm;
	int a;
	int flags;
	int* record;

	savedSpeed = ch_GameWalkSpeedScale;
	saved_6b5c34 = g_6b5c34;
	flag = 0;
	count = 0;
	savedFogClamp = 0;
	ready = 0;
	sprintf(text, "Exec Cutscene(Mainfunc start) <Type = %i> <id = %i",e[8], *(int*) e);
	dirty.minX = d2_DirtyMinX;
	dirty.maxX = d2_DirtyMaxX;
	dirty.maxY = d2_DirtyMaxY;
	dirty.minY = d2_DirtyMinY;
	g_9a9648 = d3_CurrentContextIndex;
	g_9b0e00 = evt_ActiveContextId;
	cut_DuelTurnCounter = 0;
	d3_ResetActionTimers();
	a = 0x480;
#endif
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (CUT_SCENE_VA_9B0940);
		int fill_len_ = (int) (a);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
        mov edi, CUT_SCENE_VA_9B0940 ; edi = destination
        mov ebx, a                   ; ebx = byte count
        xor eax, eax                 ; fill value 0
        lea ecx, [edi+edi*2]         ; ecx = 3 * destination
        and ecx, 3                   ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx                 ; bytes left after the head
        jle short fill_tail          ; too short for the aligned path: do it all bytewise
        rep stosb                    ; fill one byte at a time
        mov ecx, ebx                 ; ecx = bytes after the head
        and ebx, 3                   ; ebx = tail bytes
        shr ecx, 2                   ; ecx = whole dwords
        rep stosd                    ; fill four bytes at a time
fill_tail:
        add ecx, ebx                 ; ecx = remaining bytes
        rep stosb                    ; fill one byte at a time
	}
	/* clang-format on */
#endif
#if defined(REBREW_GOLD)
	*(int*) CUT_SCENE_VA_772F3C = 0;
	e[0x26] = (e[0x26] | 4);
	if (*(int*) CUT_SCENE_VA_7E46AC & 0x200000) {
		e[0x26] = (e[0x26] | 0x40);
	}
	*(int*) CUT_SCENE_VA_68BFB8 = 0x717c6;
	if (e[0x26] & 0x40) {
		*(int*) CUT_SCENE_VA_68BFB8 = 0x716c6;
	}
	if (*(unsigned char*) CUT_SCENE_VA_7747B0 & 8) {
		flag = 1;
		for (i = 0; i < (int) e[0x30]; i++) {
			slot = (int*) (e + 0x34 + i * 4);
			if (*slot != -1) {
				record = (int*) gm_LookupEntityRecordById(*slot);
				if (record != 0 && *((unsigned char*) record + 2) == 6) {
					flag = 0;
					break;
				}
			}
		}
		for (i = 0; i < (int) e[0x30]; i++) {
			slot = (int*) (e + 0x34 + i * 4);
			if (*slot != -1) {
				record = (int*) gm_LookupEntityRecordById(*slot);
				if (record != 0 && *((unsigned char*) record + 2) == 6) {
					flag = 0;
					break;
				}
			}
		}
		if (flag != 0) {
			if ((e[0x26] == 0) & 2) {
				return;
			}
		}
	}
	if (e[0x26] & 2) {
		fl = *(unsigned char*) CUT_SCENE_VA_7747B0;
		if (fl & 8) {
			if (flag != 0) {
				goto mark;
			}
		}
		else if (fl & 4) {
			n = *(unsigned short*) CUT_SCENE_VA_774970;
			if (cut_IsParticipant(((int*) CUT_SCENE_VA_7F4CA0)[n * 135 + 1], e) == 0) {
				goto mark;
			}
		}
	}
	if (*(int*) CUT_SCENE_VA_772F3C != 0) {
		goto resume;
	}
	b = *(int*) CUT_SCENE_VA_1040494;
	a = *(int*) CUT_SCENE_VA_1040490;
	flags = (*(int*) CUT_SCENE_VA_7E46AC & ~8) | CUT_SCENE_DISPLAY_FLAGS;
	*(int*) CUT_SCENE_VA_772F50 = d2_StartScreenFade(0, 0, b, a, (char*) CUT_SCENE_VA_67D67C, 0x5a, 1);
	while ((*(unsigned char*) *(int*) CUT_SCENE_VA_772F50 & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	s3a40 = *(int*) CUT_SCENE_VA_7E3A40;
	s3a44 = *(int*) CUT_SCENE_VA_7E3A44;
	s3a54 = *(int*) CUT_SCENE_VA_7E3A54;
	s3a50 = *(int*) CUT_SCENE_VA_7E3A50;
	s3a48 = *(int*) CUT_SCENE_VA_7E3A48;
	s3a58 = *(int*) CUT_SCENE_VA_7E3A58;
	if (*(unsigned char*) CUT_SCENE_VA_7747B0 & 8) {
		cut_PauseWorldAndCharacters();
	}
	tb_OpenFunction((char*) CUT_SCENE_VA_4E4A60, 0x46);
	saved_6b8061 = *(unsigned char*) CUT_SCENE_VA_6B8061;
	*(unsigned char*) CUT_SCENE_VA_6B8061 = 0;
	*(float*) CUT_SCENE_VA_675308 = 0.6f;
	*(float*) CUT_SCENE_VA_67A964 = 1.0f;
	*(int*) CUT_SCENE_VA_6B5C34 = 0;
	d2_SetOverlayAnimation(0, 0);
	sv_ClearObjectSelection();
	ResetDisplayCounters();
	d2_ResetUiInputAndBounds();
	unit = (int*) *(int*) CUT_SCENE_VA_1015EA0;
	*(unsigned char*) CUT_SCENE_VA_100F8C0 = 0;
	for (i = 0; i < CUT_SCENE_CONTROL_COUNT; i++) {
		if (*(int*) ((char*) unit + i * 0x2f4 + 0x20) != 0 && *(int*) ((char*) unit + i * 0x2f4 + 0x48) == 0) {
			*(unsigned short*) (CUT_SCENE_VA_9B0020 + count * 2) = i;
			*(int*) ((char*) unit + i * 0x2f4 + 0x48) = 1;
			unit = (int*) *(int*) CUT_SCENE_VA_1015EA0;
			count++;
		}
	}
	d2_ClearBackdropResource();
	cut_ResetCharacterSlots();
	if (e[0x26] & 0x20) {
		q = *(int*) CUT_SCENE_VA_1040490;
		w = *(int*) CUT_SCENE_VA_1040494;
		*(int*) CUT_SCENE_VA_68BFB8 &= 0xfffffeff;
		t = *(float*) CUT_SCENE_VA_67D368 * *(float*) CUT_SCENE_VA_66291C;
		d3_SetViewport(
			w,
			(float) q - *(float*) CUT_SCENE_VA_67D368 * *(float*) CUT_SCENE_VA_662D98,
			0.0f,
			t,
			*(int*) CUT_SCENE_VA_10529C8,
			*(int*) CUT_SCENE_VA_10421A0,
			*(int*) CUT_SCENE_VA_10432A4,
			w,
			q
		);
		t = *(float*) CUT_SCENE_VA_67D368 * *(float*) CUT_SCENE_VA_66291C;
		*(int*) CUT_SCENE_VA_1040480 = *(int*) CUT_SCENE_VA_1040494;
		*(int*) CUT_SCENE_VA_1040488 = 0;
		*(int*) CUT_SCENE_VA_1040484 = t;
		*(int*) CUT_SCENE_VA_104048C = ((float) *(int*) CUT_SCENE_VA_1040490 - t);
		if (*(int*) CUT_SCENE_VA_6A2BE0 != 0) {
			d2_UpdateHudVisibility(0);
			ready = 1;
		}
		else {
			ready = 0;
		}
	}
	goto display;

mark:
	*(int*) CUT_SCENE_VA_772F3C = 1;
resume:
	if (*(int*) CUT_SCENE_VA_772F40 == 0) {
		cut_ResetEventSlots(event);
	}
display:
	saved_68bfc0 = *(int*) CUT_SCENE_VA_68BFC0;
	if (e[8] == 2) {
		fmt = (char*) CUT_SCENE_VA_68D5EC;
	}
	else if (e[0x26] & 0x20) {
		fmt = (char*) CUT_SCENE_VA_68D5C8;
	}
	else {
		fmt = (char*) CUT_SCENE_VA_68D5B0;
	}
	obj = d2_LoadForm(0, 0, fmt);
	*(int*) (e + 0x2c) = obj;
	*(int*) CUT_SCENE_VA_68BFC0 = obj;
	d2_CenterForm(obj, 3);
	if (*(int*) CUT_SCENE_VA_772F3C != 0) {
		d2_SetFormVisibility(obj, 0);
	}
	cut_SetRandSeed(*(int*) (e + 0x78));
	sprintf(text, (char*) CUT_SCENE_VA_68D58C, e[8]);
	*(int*) CUT_SCENE_VA_772F40 = (int) e;
	(*(void (**)(int*))(he_EventCallbacks + e[8] * 20))(event);
	d2_DestroyForm(*(int*) (e + 0x2c));
	*(int*) CUT_SCENE_VA_68BFC0 = saved_68bfc0;
	if (*(int*) CUT_SCENE_VA_772F3C != 0) {
		goto post_cleanup;
	}
	cut_DestroyAllActiveCharacters();
	*(int*) CUT_SCENE_VA_6B5C34 = saved_6b5c34;
	if (*(unsigned char*) CUT_SCENE_VA_7747B0 & 8) {
		gm_ResumeGame();
	}
	*(int*) CUT_SCENE_VA_68BFBC = 0xa;
	tb_CloseFunction((char*) CUT_SCENE_VA_4E4A60);
	for (i = 0; i < count; i++) {
		index = *(unsigned short*) (CUT_SCENE_VA_9B0020 + i * 2);
		*(int*) ((char*) *(int*) CUT_SCENE_VA_1015EA0 + index * 0x2f4 + 0x48) = 0;
	}
	if (e[0x26] & 0x20) {
		if (!(e[0x26] & 0x40) || (e[0x26] & 1)) {
			d3_SetViewport(
				(*(int*) CUT_SCENE_VA_6A376C - *(int*) CUT_SCENE_VA_6A3764),
				(*(int*) CUT_SCENE_VA_6A3770 - *(int*) CUT_SCENE_VA_6A3768),
				(float) *(int*) CUT_SCENE_VA_6A3764,
				(float) *(int*) CUT_SCENE_VA_6A3768,
				*(int*) CUT_SCENE_VA_10529C8,
				*(int*) CUT_SCENE_VA_10421A0,
				*(int*) CUT_SCENE_VA_10432A4,
				*(int*) CUT_SCENE_VA_1040494,
				*(int*) CUT_SCENE_VA_1040490
			);
			*(int*) CUT_SCENE_VA_1040480 = g4800;
			*(int*) CUT_SCENE_VA_1040484 = g4804;
			*(int*) CUT_SCENE_VA_1040488 = g4808;
			*(int*) CUT_SCENE_VA_104048C = g480c;
			if (ready != 0 && !(e[0x26] & 0x40)) {
				d2_UpdateHudVisibility(1);
				d2_RestoreHudPanels();
			}
		}
	}
tail:
	d3_SelectSceneContext(*(int*) CUT_SCENE_VA_9A9648, 0);
	if (*(int*) CUT_SCENE_VA_6B89C0 != 0) {
		d3_ResetSkyDomeNormals(*(int*) CUT_SCENE_VA_6B89C0, 1);
	}
	*(int*) CUT_SCENE_VA_7E3A40 = s3a40;
	*(int*) CUT_SCENE_VA_7E3A44 = s3a44;
	*(int*) CUT_SCENE_VA_7E3A48 = s3a48;
	*(int*) CUT_SCENE_VA_7E3A50 = s3a50;
	*(int*) CUT_SCENE_VA_7E3A54 = s3a54;
	*(int*) CUT_SCENE_VA_7E3A58 = s3a58;
	d3_InterpolateSceneFog(0, 1, 0);
	if (*(int*) CUT_SCENE_VA_7746C4 == 0 && *(int*) CUT_SCENE_VA_7746C8 == 0) {
		*(float*) CUT_SCENE_VA_67A964 = (dbl_6629c8 - (double) (*(int*) CUT_SCENE_VA_77666C & 0xff) * dbl_6640e8);
	}
	*(unsigned char*) CUT_SCENE_VA_6B8061 = saved_6b8061;
	*(int*) CUT_SCENE_VA_675308 = saved_675308;
	d3_UpdateSceneDetailLevel(*(int*) CUT_SCENE_VA_6B8300, 0);
	d3_PrecacheAllSceneTextures(1);
	if (*(int*) CUT_SCENE_VA_772F50 != 0) {
		d2_ReleaseOverlaySprite(*(int*) CUT_SCENE_VA_772F50);
		q = *(int*) CUT_SCENE_VA_1040490;
		w = *(int*) CUT_SCENE_VA_1040494;
		*(int*) CUT_SCENE_VA_772F50 = 0;
		d2_StartScreenFade(0, 0, w, q, (char*) CUT_SCENE_VA_67D67C, 0x5a, 0xa);
	}
post_cleanup:
	cut_ResetEventSlots(event);
	n = *(unsigned short*) CUT_SCENE_VA_774970;
	if (*(int*) (e + 0xc) == ((int*) CUT_SCENE_VA_7F4CA0)[n * 135 + 1]) {
		unit = (int*) (e + 0x34);
		for (hop_addr = CUT_SCENE_VA_9B0E20; hop_addr < CUT_SCENE_VA_9B43E0; hop_addr += 0x35c) {
			int* hop = (int*) hop_addr;
			hop[1] = 0;
			hop[0] = 0;
			hop[2] = 0;
			if (*unit != -1) {
				record = (int*) gm_LookupEntityRecordById(*unit);
				if (record != 0) {
					id2 = -1;
					cm_BeginPacketFieldDelta((int) record, record[1]);
					cm_AppendCommandSyncField(4, 1, (char*) record + 0x20c - *(int*) CUT_SCENE_VA_AED32C, &id2);
					cm_SendSetAttribute();
				}
			}
			unit++;
		}
	}
	n = *(int*) (e + 0xc);
	if (n != -1) {
		record = (int*) gm_LookupEntityRecordById(n);
		if (record != 0) {
			id2 = -1;
			cm_BeginPacketFieldDelta((int) record, record[1]);
			cm_AppendCommandSyncField(4, 1, (char*) record + 0x20c - *(int*) CUT_SCENE_VA_AED32C, &id2);
			cm_SendSetAttribute();
		}
	}
	*(int*) CUT_SCENE_VA_6791C8 = *(int*) CUT_SCENE_VA_9B0E00;
	*(int*) CUT_SCENE_VA_772F40 = 0;
#undef CUT_SCENE_VA_4E4A60
#undef CUT_SCENE_VA_66291C
#undef CUT_SCENE_VA_662D98
#undef CUT_SCENE_VA_675308
#undef CUT_SCENE_VA_6791C8
#undef CUT_SCENE_VA_67A964
#undef CUT_SCENE_VA_67D368
#undef CUT_SCENE_VA_67D67C
#undef CUT_SCENE_VA_68BFB8
#undef CUT_SCENE_VA_68BFBC
#undef CUT_SCENE_VA_68BFC0
#undef CUT_SCENE_VA_68D58C
#undef CUT_SCENE_VA_68D5B0
#undef CUT_SCENE_VA_68D5C8
#undef CUT_SCENE_VA_68D5EC
#undef CUT_SCENE_VA_68D604
#undef CUT_SCENE_VA_6A2BE0
#undef CUT_SCENE_VA_6A3764
#undef CUT_SCENE_VA_6A3768
#undef CUT_SCENE_VA_6A376C
#undef CUT_SCENE_VA_6A3770
#undef CUT_SCENE_VA_6B5C34
#undef CUT_SCENE_VA_6B8010
#undef CUT_SCENE_VA_6B8061
#undef CUT_SCENE_VA_6B8300
#undef CUT_SCENE_VA_6B89C0
#undef CUT_SCENE_VA_772F2C
#undef CUT_SCENE_VA_772F3C
#undef CUT_SCENE_VA_772F40
#undef CUT_SCENE_VA_772F50
#undef CUT_SCENE_VA_7746C4
#undef CUT_SCENE_VA_7746C8
#undef CUT_SCENE_VA_7747B0
#undef CUT_SCENE_VA_774970
#undef CUT_SCENE_VA_77666C
#undef CUT_SCENE_VA_7E3A40
#undef CUT_SCENE_VA_7E3A44
#undef CUT_SCENE_VA_7E3A48
#undef CUT_SCENE_VA_7E3A50
#undef CUT_SCENE_VA_7E3A54
#undef CUT_SCENE_VA_7E3A58
#undef CUT_SCENE_VA_7E46AC
#undef CUT_SCENE_VA_7F4CA0
#undef CUT_SCENE_VA_9A9648
#undef CUT_SCENE_VA_9B0020
#undef CUT_SCENE_VA_9B0940
#undef CUT_SCENE_VA_9B0E00
#undef CUT_SCENE_VA_9B0E20
#undef CUT_SCENE_VA_9B43E0
#undef CUT_SCENE_VA_AED32C
#undef CUT_SCENE_VA_100F8C0
#undef CUT_SCENE_VA_1015EA0
#undef CUT_SCENE_VA_1040480
#undef CUT_SCENE_VA_1040484
#undef CUT_SCENE_VA_1040488
#undef CUT_SCENE_VA_104048C
#undef CUT_SCENE_VA_1040490
#undef CUT_SCENE_VA_1040494
#undef CUT_SCENE_VA_10421A0
#undef CUT_SCENE_VA_10432A4
#undef CUT_SCENE_VA_10529C8
#undef CUT_SCENE_CONTROL_COUNT
#undef CUT_SCENE_DISPLAY_FLAGS
#else
	cut_SkipMode = 0;
	e[0x26] |= 4;
	if (main_LoopFlags & 0x200000) {
		e[0x26] |= 0x40;
	}
	cut_EventLoopFlags = 0x717c6;
	if (e[0x26] & 0x40) {
		cut_EventLoopFlags = 0x716c6;
	}
	if (gm_ClientModeFlags & 8) {
		flag = 1;
		for (i = 0; i < e[0x30]; i++) {
			if (((int*) (e + 0x34))[i] != -1) {
				record = (int*) gm_LookupEntityRecordById(((int*) (e + 0x34))[i]);
				if (record != 0 && *((unsigned char*) record + 2) == 6) {
					flag = 0;
					break;
				}
			}
		}
		for (i = 0; i < e[0x30]; i++) {
			if (((int*) (e + 0x34))[i] != -1) {
				record = (int*) gm_LookupEntityRecordById(((int*) (e + 0x34))[i]);
				if (record != 0 && *((unsigned char*) record + 2) == 6) {
					flag = 0;
					break;
				}
			}
		}
		if (flag != 0) {
			if ((e[0x26] == 0) & 2) {
				return;
			}
		}
	}
	if (e[0x26] & 2) {
		if (gm_ClientModeFlags & 8) {
			if (flag != 0) {
				cut_SkipMode = 1;
			}
		}
		else if (gm_ClientModeFlags & 4) {
			if (cut_IsParticipant(*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c), e) == 0) {
				cut_SkipMode = 1;
			}
		}
	}
	if (cut_SkipMode == 0) {
	flags = (main_LoopFlags & ~8) | CUT_SCENE_DISPLAY_FLAGS;
	cut_BlackFadeOverlay =
		(unsigned char*) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, str_BLACK, 0x5a, 1);
	while ((*cut_BlackFadeOverlay & 4) == 0) {
		main_RunFrameLoop(0, flags);
	}
	pos.x = d3_SavedCameraPos[0];
	pos.y = d3_SavedCameraPos[1];
	pos.z = d3_SavedCameraPos[2];
	rot.x = d3_CameraTargetRotation[0];
	rot.y = d3_CameraTargetRotation[1];
	rot.z = d3_CameraTargetRotation[2];
	if (gm_ClientModeFlags & 8) {
		cut_PauseWorldAndCharacters();
	}
	tb_OpenFunction((char*) cut_UpdateClock, 0x46);
	savedFogClamp = *(unsigned char*) &d3_FloorFogClampEnabled;
	d3_FloorFogClampEnabled = 0;
	ch_GameWalkSpeedScale = 0.6f;
	d3_FogDistanceScale = 1.0f;
	count = 0;
	g_6b5c34 = 0;
	d2_SetOverlayAnimation(0, 0);
	sv_ClearObjectSelection();
	ResetDisplayCounters();
	d2_ResetUiInputAndBounds();
	d2_HoverTextBuffer[0] = 0;
	for (i = 0; i < CUT_SCENE_CONTROL_COUNT; i++) {
		if (*(int*) ((char*) d2_Controls + i * CUT_SCENE_CONTROL_SIZE + CUT_SCENE_CONTROL_KIND) != 0 &&
			*(int*) ((char*) d2_Controls + i * CUT_SCENE_CONTROL_SIZE + CUT_SCENE_CONTROL_LOCK) == 0) {
			g_9b0020[count] = i;
			*(int*) ((char*) d2_Controls + i * CUT_SCENE_CONTROL_SIZE + CUT_SCENE_CONTROL_LOCK) = 1;
			count++;
		}
	}
	d2_ClearBackdropResource();
	cut_ResetCharacterSlots();
	if (e[0x26] & 0x20) {
		cut_EventLoopFlags &= ~0x100;
		d3_SetViewport(
			(float) d2_ViewportWidth,
			(float) d2_ScreenHeight - d2_UiCenterScale * 150.0f,
			0.0f,
			d2_UiCenterScale * 75.0f,
			d3_ViewportZNear,
			d3_ViewportZFar,
			d3_ProjectionDist,
			d2_ViewportWidth,
			d2_ScreenHeight
		);
		t = d2_UiCenterScale * 75.0f;
		d2_DirtyMinX = 0;
		d2_DirtyMaxX = d2_ViewportWidth;
		d2_DirtyMaxY = (int) t;
		d2_DirtyMinY = (int) ((float) d2_ScreenHeight - t);
		if (d2_HudVisibleFlag != 0) {
			d2_UpdateHudVisibility(0);
			ready = 1;
		}
		else {
			ready = 0;
		}
	}
	}
	else if (cut_ActiveCutscene == 0) {
		cut_ResetEventSlots((int*) e);
	}
	savedForm = cut_DuelHudFormId;
	if (e[8] == 2) {
		obj = d2_LoadForm(0, 0, "cutscenes\\prozess_main");
	}
	else if (e[0x26] & 0x20) {
		obj = d2_LoadForm(0, 0, "cutscenes\\announcement_cinemascope");
	}
	else {
		obj = d2_LoadForm(0, 0, "cutscenes\\announcement");
	}
	*(int*) (e + 0x2c) = obj;
	cut_DuelHudFormId = obj;
	d2_CenterForm(cut_DuelHudFormId, 3);
	if (cut_SkipMode != 0) {
		d2_SetFormVisibility(cut_DuelHudFormId, 0);
	}
	cut_SetRandSeed(*(int*) (e + 0x78));
	sprintf(text, "Exec Cutscene(Mainfunc) <Type = %i>", e[8]);
	cut_ActiveCutscene = (int*) e;
	(*(void (**)(int*))(he_EventCallbacks + e[8] * 20))((int*) e);
	d2_DestroyForm(*(int*) (e + 0x2c));
	cut_DuelHudFormId = savedForm;
	if (cut_SkipMode == 0) {
		cut_DestroyAllActiveCharacters();
		g_6b5c34 = saved_6b5c34;
		if (gm_ClientModeFlags & 8) {
			gm_ResumeGame();
		}
		cut_TurnDurationTicks = 0xa;
		tb_CloseFunction((char*) cut_UpdateClock);
		for (i = 0; i < count; i++) {
			*(int*) ((char*) d2_Controls + g_9b0020[i] * CUT_SCENE_CONTROL_SIZE + CUT_SCENE_CONTROL_LOCK) = 0;
		}
		if (e[0x26] & 0x20) {
			if (!(e[0x26] & 0x40) || (e[0x26] & 1)) {
				d3_SetViewport(
					(float) (d3_ViewportRight_2 - d3_ViewportLeft_2),
					(float) (d3_ViewportBottom_2 - d3_ViewportTop_2),
					(float) d3_ViewportLeft_2,
					(float) d3_ViewportTop_2,
					d3_ViewportZNear,
					d3_ViewportZFar,
					d3_ProjectionDist,
					d2_ViewportWidth,
					d2_ScreenHeight
				);
				d2_DirtyMinX = dirty.minX;
				d2_DirtyMaxX = dirty.maxX;
				d2_DirtyMaxY = dirty.maxY;
				d2_DirtyMinY = dirty.minY;
				if (ready != 0 && !(e[0x26] & 0x40)) {
					d2_UpdateHudVisibility(1);
					d2_RestoreHudPanels();
				}
			}
		}
		d3_SelectSceneContext(g_9a9648, 0);
		if (d3_ActiveSky != 0) {
			d3_ResetSkyDomeNormals(d3_ActiveSky, 1);
		}
		d3_SavedCameraPos[0] = pos.x;
		d3_SavedCameraPos[1] = pos.y;
		d3_SavedCameraPos[2] = pos.z;
		d3_CameraTargetRotation[0] = rot.x;
		d3_CameraTargetRotation[1] = rot.y;
		d3_CameraTargetRotation[2] = rot.z;
		d3_InterpolateSceneFog(0, 1, 0);
		d3_FloorFogClampEnabled = savedFogClamp;
		ch_GameWalkSpeedScale = savedSpeed;
		if (d2_VisitedBuilding == 0 && d2_InteriorBuilding == 0) {
			d3_FogDistanceScale = 1.0 - (d3_FogDensitySetting & 0xff) * 0.01;
		}
		d3_UpdateSceneDetailLevel(d3_CurrentFloor, 0);
		d3_PrecacheAllSceneTextures(1);
		if (cut_BlackFadeOverlay != 0) {
			d2_ReleaseOverlaySprite((int) cut_BlackFadeOverlay);
			cut_BlackFadeOverlay = 0;
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, str_BLACK, 0x5a, 0xa);
		}
	}
	cut_ResetEventSlots((int*) e);
	if (*(int*) (e + 0xc) == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
		for (i = 0; i < 16; i++) {
			*(int*) (cut_ParticipantSlots + i * 0x35c + 4) = 0;
			*(int*) (cut_ParticipantSlots + i * 0x35c) = 0;
			*(int*) (cut_ParticipantSlots + i * 0x35c + 8) = 0;
			if (((int*) (e + 0x34))[i] != -1) {
				record = (int*) gm_LookupEntityRecordById(((int*) (e + 0x34))[i]);
				if (record != 0) {
					int none = -1;

					cm_BeginPacketFieldDelta((int) record, record[1]);
					cm_AppendCommandSyncField(4, 1, (char*) ((int) record - cm_PacketDeltaBase + 0x20c), &none);
					cm_SendSetAttribute();
				}
			}
		}
	}
	n = *(int*) (e + 0xc);
	if (n != -1) {
		int none = -1;

		record = (int*) gm_LookupEntityRecordById(n);
		if (record != 0) {
			cm_BeginPacketFieldDelta((int) record, record[1]);
			cm_AppendCommandSyncField(4, 1, (char*) ((int) record - cm_PacketDeltaBase + 0x20c), &none);
			cm_SendSetAttribute();
		}
	}
	cut_ActiveCutscene = 0;
	evt_ActiveContextId = g_9b0e00;
#undef e
#undef CUT_SCENE_VA_4E4A60
#undef CUT_SCENE_VA_66291C
#undef CUT_SCENE_VA_662D98
#undef CUT_SCENE_VA_675308
#undef CUT_SCENE_VA_6791C8
#undef CUT_SCENE_VA_67A964
#undef CUT_SCENE_VA_67D368
#undef CUT_SCENE_VA_67D67C
#undef CUT_SCENE_VA_68BFB8
#undef CUT_SCENE_VA_68BFBC
#undef CUT_SCENE_VA_68BFC0
#undef CUT_SCENE_VA_68D58C
#undef CUT_SCENE_VA_68D5B0
#undef CUT_SCENE_VA_68D5C8
#undef CUT_SCENE_VA_68D5EC
#undef CUT_SCENE_VA_68D604
#undef CUT_SCENE_VA_6A2BE0
#undef CUT_SCENE_VA_6A3764
#undef CUT_SCENE_VA_6A3768
#undef CUT_SCENE_VA_6A376C
#undef CUT_SCENE_VA_6A3770
#undef CUT_SCENE_VA_6B5C34
#undef CUT_SCENE_VA_6B8010
#undef CUT_SCENE_VA_6B8061
#undef CUT_SCENE_VA_6B8300
#undef CUT_SCENE_VA_6B89C0
#undef CUT_SCENE_VA_772F2C
#undef CUT_SCENE_VA_772F3C
#undef CUT_SCENE_VA_772F40
#undef CUT_SCENE_VA_772F50
#undef CUT_SCENE_VA_7746C4
#undef CUT_SCENE_VA_7746C8
#undef CUT_SCENE_VA_7747B0
#undef CUT_SCENE_VA_774970
#undef CUT_SCENE_VA_77666C
#undef CUT_SCENE_VA_7E3A40
#undef CUT_SCENE_VA_7E3A44
#undef CUT_SCENE_VA_7E3A48
#undef CUT_SCENE_VA_7E3A50
#undef CUT_SCENE_VA_7E3A54
#undef CUT_SCENE_VA_7E3A58
#undef CUT_SCENE_VA_7E46AC
#undef CUT_SCENE_VA_7F4CA0
#undef CUT_SCENE_VA_9A9648
#undef CUT_SCENE_VA_9B0020
#undef CUT_SCENE_VA_9B0940
#undef CUT_SCENE_VA_9B0E00
#undef CUT_SCENE_VA_9B0E20
#undef CUT_SCENE_VA_9B43E0
#undef CUT_SCENE_VA_AED32C
#undef CUT_SCENE_VA_100F8C0
#undef CUT_SCENE_VA_1015EA0
#undef CUT_SCENE_VA_1040480
#undef CUT_SCENE_VA_1040484
#undef CUT_SCENE_VA_1040488
#undef CUT_SCENE_VA_104048C
#undef CUT_SCENE_VA_1040490
#undef CUT_SCENE_VA_1040494
#undef CUT_SCENE_VA_10421A0
#undef CUT_SCENE_VA_10432A4
#undef CUT_SCENE_VA_10529C8
#undef CUT_SCENE_CONTROL_COUNT
#undef CUT_SCENE_CONTROL_SIZE
#undef CUT_SCENE_CONTROL_KIND
#undef CUT_SCENE_CONTROL_LOCK
#undef CUT_SCENE_DISPLAY_FLAGS
#endif
}
