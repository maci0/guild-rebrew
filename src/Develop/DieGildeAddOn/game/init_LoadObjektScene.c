#if defined(REBREW_GOLD)
int d3_ResolveSceneObjectProtoId(char* obj);
void d3_InitBuildingSceneAnimRates(char* o);
void d2_UpdateProgressOverlay(int phase, int cur, int max);
void gm_AdvanceGameClock(void);
typedef struct ObjektPrototype65 {
	char bytes[65];
} ObjektPrototype65;

extern int g_633444;
extern char* g_91aaf0;
extern char g_6f25ac;
extern int g_6f22bc;
extern short g_fb9070;
extern short g_fb9072;
extern unsigned int g_760638;
extern unsigned char g_6f23f8;
extern signed char g_76faa0[];
extern char g_fd7ba0[];
extern float g_5ebba4[];
extern void* g_1468ae0[];
extern int g_633738;
extern char* g_5fb5b0;
extern char g_622eec[];
extern char g_622f00[];
extern char g_60c3c4[];
extern char g_5f6bd8[];
extern char g_60c4b0[];
extern char ch_WalkPathState[];

int main_RunFrameLoop(int, int);
unsigned char* d2_StartScreenFade(int, int, int, int, int, int, int);
void d2_ReleaseOverlaySprite(unsigned char*);
void d2_ClearScreen(void);
int tb_IsCallbackPaused(int);
void tb_SetCallbackPaused(int, int);
int d3_FindFreeSceneContext(void);
void ReportMessage(char*);
void d3_SelectSceneContext(int, int);
char d3_LoadScene(char*, int, int);
char d3_TraverseSceneObjects(char*, int, int, int);
void d3sm_Destroy(char*);
int d3sm_GetSceneSuperMap(char*);
void d3sm_Rebuild(char*, int);
int CompareVector3WithinTolerance(float*, float*, float);
char* d3_FindSceneObject(char*, int, char*, char*);
char* ch_SelectRandomDummy(void);
void d3_TransformPoint(char*, float*, float*);
void ch_SetPosition(char*, float*, int);
void ch_PlaceOnGround(char*, int);
int sprintf(char*, const char*, ...);
char* strupr(char*);

#define OBJ_SCENE_CHARACTER_END ((int) ch_WalkPathState)
/* ADDRESS: GOLD 0x0050d7f0 */
/* ADDRESS: GOLDDE 0x0050d7f0 */
void init_LoadObjektScene(int objectTypeIndex)
{
	char path[0x100];
	char placementPosition[0x10];
	int savedContext;
	int progressCallback;
	int clockPausedHere;
	int contextIndex;
	char* name;
	char* character;
	char* placementNode;
	void** characterSlot;

	savedContext = g_633444;
	name = (char*) &((ObjektPrototype65*) g_91aaf0)[objectTypeIndex];
	progressCallback = 0;
	clockPausedHere = 0;
	if (g_6f25ac && g_6f22bc <= 0) {
		unsigned int flags;
		unsigned char* fadeSprite;

		flags = (g_760638 & 0xfffffff7) | 0x100080;
		fadeSprite = d2_StartScreenFade(0, 0, g_fb9072, g_fb9070, ((int) "BLACK"), 0x32, 1);
		while ((*fadeSprite & 4) == 0) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite(fadeSprite);
		d2_ClearScreen();
		progressCallback = (int) d2_UpdateProgressOverlay;
	}
	if ((g_6f23f8 & 8) && !tb_IsCallbackPaused((int) gm_AdvanceGameClock)) {
		tb_SetCallbackPaused((int) gm_AdvanceGameClock, 1);
		clockPausedHere = 1;
	}
	if (g_76faa0[objectTypeIndex] == -1) {
		contextIndex = d3_FindFreeSceneContext();
		if (contextIndex == -1) {
			ReportMessage(g_622f00);
		}
		d3_SelectSceneContext(contextIndex, 0);
		sprintf(path, g_622eec, name + 1);
		strupr(path);
		if (d3_LoadScene(path, 0, progressCallback)) {
			d3_SelectSceneContext(g_633444, 0);
			d3_TraverseSceneObjects(g_5fb5b0, 0, 0x1e0, (int) d3_ResolveSceneObjectProtoId);
			d3_TraverseSceneObjects(g_5fb5b0, 0, 6, (int) d3_InitBuildingSceneAnimRates);
			g_76faa0[objectTypeIndex] = (signed char) contextIndex;
			d3_SelectSceneContext(savedContext, 0);
		}
		if ((g_6f23f8 & 8) != 0 && clockPausedHere != 0) {
			tb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);
		}
		return;
	}
	else {
		if (g_fd7ba0[(signed char) g_76faa0[objectTypeIndex] * 0xf8 * 4 + 0x3d5] != 0) {
			contextIndex = (signed char) g_76faa0[objectTypeIndex];
			d3_SelectSceneContext(contextIndex, 0);
			sprintf(path, g_622eec, name + 1);
			strupr(path);
			if (d3_LoadScene(path, 0, progressCallback)) {
				d3_SelectSceneContext(g_633444, 0);
				d3sm_Destroy(*(char**) (g_5fb5b0 + 0xb0));
				*(int*) (g_5fb5b0 + 0xb0) = 0;
				d3sm_GetSceneSuperMap(g_5fb5b0);
				d3sm_Rebuild((char*) *(int*) (g_5fb5b0 + 0xb0), g_633738);
				d3_TraverseSceneObjects(g_5fb5b0, 0, 0x1e0, (int) d3_ResolveSceneObjectProtoId);
				d3_TraverseSceneObjects(g_5fb5b0, 0, 6, (int) d3_InitBuildingSceneAnimRates);
				characterSlot = g_1468ae0;
				do {
					character = *characterSlot;
					if (character != 0 && *(int*) (character + 0x88) == (int) (g_fd7ba0 + contextIndex * 0xf8 * 4)) {
						if (CompareVector3WithinTolerance((float*) (character + 0x38), g_5ebba4, 0.5f) != 0) {
							if ((*(int*) (character + 0x124) != 0 &&
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, g_60c3c4)) != 0) ||
								(placementNode = ch_SelectRandomDummy()) != 0 ||
								((placementNode = d3_FindSceneObject(0, 0x100, 0, g_5f6bd8)) != 0 ||
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, g_60c4b0)) != 0)) {
								{
									float* dst;
									float* src;

									dst = (float*) placementPosition;
									src = (float*) (placementNode + 0x4c);
									d3_TransformPoint(placementNode, src, dst);
								}
								ch_SetPosition(character, (float*) placementPosition, 1);
							}
						}
						else {
							ch_SetPosition(character, (float*) (character + 0x38), 1);
							ch_PlaceOnGround(character, 1);
						}
					}
					characterSlot++;
				} while ((int) characterSlot < OBJ_SCENE_CHARACTER_END);
				contextIndex = (signed char) g_76faa0[objectTypeIndex];
				g_fd7ba0[contextIndex * 0xf8 * 4 + 0x3d5] = 0;
				d3_SelectSceneContext(savedContext, 0);
			}
		}
	}
	if ((g_6f23f8 & 8) != 0 && clockPausedHere != 0) {
		tb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);
	}
}
#else
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/client_scene_loader.h"

/* Timer callbacks for conditional clock suspension. */
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

extern char* lpObjektePROT;
extern char d3_Universes[];
extern char s_67d67c[];
extern char s_6a1c1c[];
extern char s_6a1c30[];
extern char s_68b0f4[];
extern char s_675908[];
extern char s_68b1e0[];

int main_RunFrameLoop(void*, int);
void d3_SelectSceneContext(int, int);
void d3sm_Destroy(char*);
int d3sm_GetSceneSuperMap(char*);
void d3sm_Rebuild(char*, int);
char d3_TraverseSceneObjects(int, void*, int, void (*)(void));
int CompareVector3WithinTolerance(float*, float*, float);
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
void d3_TransformPoint(char*, float*, float*);
void ch_SetPosition(char*, float*, int);
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include "Develop/Units/d3/d3_object.h"

#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
void ReportMessage(const char*);
char* d2_StartScreenFade(int left, int top, int width, int height, int textureName, int duration_ticks, int fade_flags);

struct path_421350;
extern struct path_421350 ch_WalkPathState;
#define OBJ_SCENE_CHARACTER_END ((int) &ch_WalkPathState)

void init_LoadObjektScene(int objectTypeIndex)
{
	char path[0x100];
	char placementPosition[0x10];
	int savedContext;
	int progressCallback;
	int clockPausedHere;
	int contextIndex;
	char* name;
	char* character;
	char* placementNode;
	void** characterSlot;

	savedContext = d3_CurrentContextIndex;
	name = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[objectTypeIndex]);
	progressCallback = 0;
	clockPausedHere = 0;
	if (gm_InWorldHud && d2_SceneOverlayModalCount <= 0) {
		unsigned int flags;
		unsigned char* fadeSprite;

		flags = (main_LoopFlags & 0xfffffff7) | 0x100080;
		fadeSprite =
			(unsigned char*) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) s_67d67c, 0x32, 1);
		while ((*fadeSprite & 4) == 0) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite((char*) fadeSprite);
		progressCallback = (int) d2_UpdateProgressOverlay;
	}
	if ((gm_ClientModeFlags & 8) && !tb_IsCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock)) {
		tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 1);
		clockPausedHere = 1;
	}
	if (init_SceneContextIndices[objectTypeIndex] == -1) {
		contextIndex = d3_FindFreeSceneContext();
		if (contextIndex == -1) {
			ReportMessage(s_6a1c30);
		}
		d3_SelectSceneContext(contextIndex, 0);
		sprintf(path, s_6a1c1c, name + 1);
		strupr(path);
		if (d3_LoadScene(path, 0, (SCENE_PROGRESS) progressCallback)) {
			d3_SelectSceneContext(d3_CurrentContextIndex, 0);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (void (*)(void)) d3_ResolveSceneObjectProtoId);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
			init_SceneContextIndices[objectTypeIndex] = contextIndex;
			d3_SelectSceneContext(savedContext, 0);
		}
	}
	else {
		if (d3_Universes[(signed char) init_SceneContextIndices[objectTypeIndex] * 0xf7 * 4 + 0x3d5] != 0) {
			contextIndex = (signed char) init_SceneContextIndices[objectTypeIndex];
			d3_SelectSceneContext(contextIndex, 0);
			sprintf(path, s_6a1c1c, name + 1);
			strupr(path);
			if (d3_LoadScene(path, 0, (SCENE_PROGRESS) progressCallback)) {
				d3_SelectSceneContext(d3_CurrentContextIndex, 0);
				d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
				*(int*) (d3_ActiveScene + 0xb0) = 0;
				d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
				d3sm_Rebuild((char*) *(int*) (d3_ActiveScene + 0xb0), d3_CurrentFloor);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (void (*)(void)) d3_ResolveSceneObjectProtoId);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
				characterSlot = ch_CharacterSlots;
				do {
					character = *characterSlot;
					if (character != 0 &&
						*(int*) (character + 0x88) == (int) (d3_Universes + contextIndex * 0xf7 * 4)) {
						if (CompareVector3WithinTolerance((float*) (character + 0x38), d3_ZeroVec4, 0.5f) != 0) {
							if ((*(int*) (character + 0x124) != 0 &&
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, s_68b0f4)) != 0) ||
								(placementNode = ch_SelectRandomDummy()) != 0 ||
								((placementNode = d3_FindSceneObject(0, 0x100, 0, s_675908)) != 0 ||
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, s_68b1e0)) != 0)) {
								{
									float* dst;
									float* src;

									dst = (float*) placementPosition;
									src = (float*) (placementNode + 0x4c);
									d3_TransformPoint(placementNode, src, dst);
								}
								ch_SetPosition(character, (float*) placementPosition, 1);
							}
						}
						else {
							ch_SetPosition(character, (float*) (character + 0x38), 1);
							ch_PlaceOnGround(character, 1);
						}
					}
					characterSlot++;
				} while ((int) characterSlot < OBJ_SCENE_CHARACTER_END);
				contextIndex = (signed char) init_SceneContextIndices[objectTypeIndex];
				d3_Universes[contextIndex * 0xf7 * 4 + 0x3d5] = 0;
				d3_SelectSceneContext(savedContext, 0);
			}
		}
	}
	if (gm_ClientModeFlags & 8) {
		if (clockPausedHere) {
			tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 0);
		}
	}
}
#else
#include "Develop/Units/d3/client_scene_loader.h"

/* Timer callbacks for conditional clock suspension. */
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

extern char d3_Universes[];
extern char s_67d67c[];
extern char s_6a1c1c[];
extern char s_6a1c30[];
extern char s_68b0f4[];
extern char s_675908[];
extern char s_68b1e0[];

int main_RunFrameLoop(void*, int);
void d3_SelectSceneContext(int, int);
void d3sm_Destroy(char*);
int d3sm_GetSceneSuperMap(char*);
void d3sm_Rebuild(char*, int);
char d3_TraverseSceneObjects(int, void*, int, void (*)(void));
int CompareVector3WithinTolerance(float*, float*, float);
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
void d3_TransformPoint(char*, float*, float*);
void ch_SetPosition(char*, float*, int);
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include "Develop/Units/d3/d3_object.h"
void ReportMessage(const char*);
char* d2_StartScreenFade(int left, int top, int width, int height, int textureName, int duration_ticks, int fade_flags);

struct path_421350;
extern struct path_421350 ch_WalkPathState;
#define OBJ_SCENE_CHARACTER_END ((int) &ch_WalkPathState)

/* ADDRESS: GOLDTL 0x00510c90 */
/* ADDRESS: GOLDDETL 0x004fb960 */
void init_LoadObjektScene(int objectTypeIndex)
{
	char path[0x100];
	char placementPosition[0x10];
	int savedContext;
	int progressCallback;
	int clockPausedHere;
	int contextIndex;
	char* name;
	char* character;
	char* placementNode;
	void** characterSlot;

	savedContext = d3_CurrentContextIndex;
	name = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[objectTypeIndex]);
	progressCallback = 0;
	clockPausedHere = 0;
	if (gm_InWorldHud && d2_SceneOverlayModalCount <= 0) {
		unsigned int flags;
		unsigned char* fadeSprite;

		flags = (main_LoopFlags & 0xfffffff7) | 0x100080;
		fadeSprite =
			(unsigned char*) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, (int) s_67d67c, 0x32, 1);
		while ((*fadeSprite & 4) == 0) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite((char*) fadeSprite);
		progressCallback = (int) d2_UpdateProgressOverlay;
	}
	if ((gm_ClientModeFlags & 8) && !tb_IsCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock)) {
		tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 1);
		clockPausedHere = 1;
	}
	if (init_SceneContextIndices[objectTypeIndex] == -1) {
		contextIndex = d3_FindFreeSceneContext();
		if (contextIndex == -1) {
			ReportMessage(s_6a1c30);
		}
		d3_SelectSceneContext(contextIndex, 0);
		sprintf(path, s_6a1c1c, name + 1);
		strupr(path);
		if (d3_LoadScene(path, 0, (SCENE_PROGRESS) progressCallback)) {
			d3_SelectSceneContext(d3_CurrentContextIndex, 0);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (void (*)(void)) d3_ResolveSceneObjectProtoId);
			d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
			init_SceneContextIndices[objectTypeIndex] = contextIndex;
			d3_SelectSceneContext(savedContext, 0);
		}
		if ((gm_ClientModeFlags & 8) != 0 && clockPausedHere != 0) {
			tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 0);
		}
		return;
	}
	else {
		if (d3_Universes[(signed char) init_SceneContextIndices[objectTypeIndex] * 0xf7 * 4 + 0x3d5] != 0) {
			contextIndex = (signed char) init_SceneContextIndices[objectTypeIndex];
			d3_SelectSceneContext(contextIndex, 0);
			sprintf(path, s_6a1c1c, name + 1);
			strupr(path);
			if (d3_LoadScene(path, 0, (SCENE_PROGRESS) progressCallback)) {
				d3_SelectSceneContext(d3_CurrentContextIndex, 0);
				d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
				*(int*) (d3_ActiveScene + 0xb0) = 0;
				d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
				d3sm_Rebuild((char*) *(int*) (d3_ActiveScene + 0xb0), d3_CurrentFloor);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1e0, (void (*)(void)) d3_ResolveSceneObjectProtoId);
				d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void (*)(void)) d3_InitBuildingSceneAnimRates);
				characterSlot = ch_CharacterSlots;
				do {
					character = *characterSlot;
					if (character != 0 &&
						*(int*) (character + 0x88) == (int) (d3_Universes + contextIndex * 0xf7 * 4)) {
						if (CompareVector3WithinTolerance((float*) (character + 0x38), d3_ZeroVec4, 0.5f) != 0) {
							if ((*(int*) (character + 0x124) != 0 &&
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, s_68b0f4)) != 0) ||
								(placementNode = ch_SelectRandomDummy()) != 0 ||
								((placementNode = d3_FindSceneObject(0, 0x100, 0, s_675908)) != 0 ||
								 (placementNode = d3_FindSceneObject(0, 0x100, 0, s_68b1e0)) != 0)) {
								{
									float* dst;
									float* src;

									dst = (float*) placementPosition;
									src = (float*) (placementNode + 0x4c);
									d3_TransformPoint(placementNode, src, dst);
								}
								ch_SetPosition(character, (float*) placementPosition, 1);
							}
						}
						else {
							ch_SetPosition(character, (float*) (character + 0x38), 1);
							ch_PlaceOnGround(character, 1);
						}
					}
					characterSlot++;
				} while ((int) characterSlot < OBJ_SCENE_CHARACTER_END);
				contextIndex = (signed char) init_SceneContextIndices[objectTypeIndex];
				d3_Universes[contextIndex * 0xf7 * 4 + 0x3d5] = 0;
				d3_SelectSceneContext(savedContext, 0);
			}
		}
	}
	if ((gm_ClientModeFlags & 8) != 0 && clockPausedHere != 0) {
		tb_SetCallbackPaused((TIMER_CALLBACK) gm_AdvanceGameClock, 0);
	}
}
#endif
#endif
