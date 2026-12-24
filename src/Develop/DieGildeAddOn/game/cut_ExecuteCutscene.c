#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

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
extern int cut_SkipMode;
/* The unnamed globals carry their GOLDTL address; the other editions map them to their own. */
#if defined(REBREW_GOLD)
#define g_9a9648 cut_SavedContextIndex
#define g_9b0020 g_92bee0
#define g_9b0940 g_92c600
#define g_9b0e00 g_92cac0
/* Same functions under their GOLD names. */
#define cut_DestroyAllActiveCharacters cut_DestroyAllCharacters
#define cut_PauseWorldAndCharacters gm_PauseGameSimulation
#define gm_ResumeGame gm_ResumeGameSimulation
#define d2_ClearBackdropResource d2_NoOp
void cut_DestroyAllCharacters(void);
void gm_PauseGameSimulation(void);
void gm_ResumeGameSimulation(void);
#elif defined(REBREW_GOLDDETL)
#define g_9a9648 g_9516d0
#define g_9b0020 g_9580a0
#define g_9b0940 g_9587c0
#define g_9b0e00 g_958c80
#endif
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define CUT_SCENE_CONTROL_COUNT 0x300
#else
#define CUT_SCENE_CONTROL_COUNT 0x400
#endif
extern int g_9a9648;
unsigned short g_9b0020[CUT_SCENE_CONTROL_COUNT];
char g_9b0940[0x480];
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
void cm_BeginPacketFieldDelta(int a, int b);
void cm_AppendCommandSyncField(int a, int b, char* c, int* d);

/* ADDRESS: GOLDTL 0x004e5a00 */
/* ADDRESS: GOLDDETL 0x004d2250 */
/* ADDRESS: GOLDDE 0x004e4060 */
/* ADDRESS: GOLD 0x004e4060 */
void cut_ExecuteCutscene(int* event)
{
#if defined(REBREW_GOLDDE) || defined(REBREW_GOLDDETL)
#define CUT_SCENE_DISPLAY_FLAGS 0x10080
#else
#define CUT_SCENE_DISPLAY_FLAGS 0x110080
#endif
#if defined(REBREW_GOLD)
	unsigned char* e = (unsigned char*) event;
#else
#define e ((unsigned char*) event)
#endif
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
	saved_6b5c34 = ch_LowPolyMode;
	flag = 0;
	count = 0;
	savedFogClamp = 0;
	ready = 0;
	sprintf(text, "Exec Cutscene(Mainfunc start) <Type = %i> <id = %i", e[8], *(int*) e);
	dirty.minX = d2_DirtyMinX;
	dirty.maxX = d2_DirtyMaxX;
	dirty.maxY = d2_DirtyMaxY;
	dirty.minY = d2_DirtyMinY;
	g_9a9648 = d3_CurrentContextIndex;
	g_9b0e00 = evt_ActiveContextId;
	cut_DuelTurnCounter = 0;
	d3_ResetActionTimers();
	a = 0x480;
#ifdef NOASM
	{
		char* fill_dst_ = g_9b0940;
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
        mov edi, offset g_9b0940     ; edi = destination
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
			(unsigned char*) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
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
		ch_LowPolyMode = 0;
		d2_SetOverlayAnimation(0, 0);
		sv_ClearObjectSelection();
		ResetDisplayCounters();
		d2_ResetUiInputAndBounds();
		d2_HoverTextBuffer[0] = 0;
		for (i = 0; i < CUT_SCENE_CONTROL_COUNT; i++) {
			if (((D2_GUI_CONTROL*) d2_Controls)[i].kind != 0 && ((D2_GUI_CONTROL*) d2_Controls)[i].value_048 == 0) {
				g_9b0020[count] = i;
				((D2_GUI_CONTROL*) d2_Controls)[i].value_048 = 1;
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
		ch_LowPolyMode = saved_6b5c34;
		if (gm_ClientModeFlags & 8) {
			gm_ResumeGame();
		}
		cut_TurnDurationTicks = 0xa;
		tb_CloseFunction((char*) cut_UpdateClock);
		for (i = 0; i < count; i++) {
			((D2_GUI_CONTROL*) d2_Controls)[g_9b0020[i]].value_048 = 0;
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
			d2_ReleaseOverlaySprite((void*) cut_BlackFadeOverlay);
			cut_BlackFadeOverlay = 0;
			d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 0xa);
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
#undef CUT_SCENE_CONTROL_COUNT
#undef CUT_SCENE_DISPLAY_FLAGS
}
