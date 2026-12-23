#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <stdio.h>
#include <string.h>
extern void gm_AdvanceGameClock(void);
extern char d3_Universes[];
extern const float d3_ZeroVec4[4];
extern int d3_CurrentContextIndex;
extern unsigned char gm_ClientModeFlags;
extern unsigned char* lpGebaeudePROT;
extern char gm_InWorldHud;
extern int d2_SceneOverlayModalCount;
extern int main_LoopFlags;
extern int d3_ActiveScene;
extern char* d3_CurrentFloor;
extern int d2_InsideBuildingActive;

extern char g_fd7f75[];

int tb_IsCallbackPaused(void*);
int tb_SetCallbackPaused(void*, int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void d2_ReleaseOverlaySprite(void*);
void d2_ClearScreen(void);
int init_GetGebaeudeSceneName(int idx, char* out);
void d3_SelectSceneContext(int a, int b);
char d3_LoadScene(const char* filename, void* stream, int progress);
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force);
void d3sm_Destroy(char*);
void d3sm_Rebuild(int, int);
void d3_TraverseSceneObjects(int, int, int, void*);
void d3_TransformPoint(char* src, char* pos, float* out);
void ch_SetPosition(int, void*, int);
char* ch_SelectRandomDummy(void);
void ReportMessage(const char* msg);
int main_RunFrameLoop(void*, int);
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);

/* lpGebaeudePROT row (0x24d bytes); only the leading type byte is read here. */
typedef struct {
	unsigned char type;
	char pad1[0x24c];
} GebProt_5110d0;

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4fbda0: addresses read from its body (D18) */
#define ADDR_1043695 0xfe8595
#define ADDR_538060 ((int) gm_AdvanceGameClock)
#define ADDR_526BF0 ((int) d2_UpdateProgressOverlay)
#define ADDR_5105A0 ((int) d3_ResolveSceneObjectProtoId)
#define ADDR_510BD0 ((int) d3_InitBuildingSceneAnimRates)
#define ADDR_14D0020 0x1474f20
#define ADDR_14D0C20 0x1475b20
#else
#define ADDR_1043695 0x1043695
#define ADDR_538060 ((int) gm_AdvanceGameClock)
#define ADDR_526BF0 ((int) d2_UpdateProgressOverlay)
#define ADDR_5105A0 ((int) d3_ResolveSceneObjectProtoId)
#define ADDR_510BD0 ((int) d3_InitBuildingSceneAnimRates)
#define ADDR_14D0020 0x1468ae0
#define ADDR_14D0C20 0x14696e0
#endif
/* ADDRESS: GOLD 0x0050dc30 */
void init_LoadGebaeudeScene(int prototypeIndex)
{
	char name[260];
	char scene[128];
	char pos[16];
	char tmp[512];
	char* p;
	unsigned char* mode;
	int v;
	int obj;
	int saved;
	int restore;
	int progress;
	int flags;

	saved = d3_CurrentContextIndex;
	progress = 0;
	restore = 0;
	if ((gm_ClientModeFlags & 8) != 0 && !tb_IsCallbackPaused((void*) ADDR_538060)) {
		tb_SetCallbackPaused((void*) ADDR_538060, 1);
		restore = 1;
	}
	p = (char*) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[prototypeIndex].category + d3_BuildingCategorySceneIndices);
	if (*p == (char) 0xff) {
		if (gm_InWorldHud != 0 && (d2_SceneOverlayModalCount <= 0 || d2_InsideBuildingActive != 0)) {
			flags = (main_LoopFlags & 0xfffffff7) | 0x80;
			mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
			while (!(*mode & 4)) {
				main_RunFrameLoop(0, flags);
			}
			d2_ClearScreen();
			d2_ReleaseOverlaySprite(mode);
			progress = 0x521c50;
		}
		v = d3_FindFreeSceneContext();
		if (v == -1) {
			ReportMessage("init_LoadGebaeudeScene:Could not find a free universe...");
		}
		d3_SelectSceneContext(v, 0);
		init_GetGebaeudeSceneName(prototypeIndex, tmp);
		sprintf(name, "scenes/*gb_%s.ed3", tmp);
		strupr(name);
		sprintf(tmp, "init_LoadGebaeudeScene: %s", name);
		if (!d3_LoadScene(name, 0, progress)) {
			d3_SelectSceneContext(saved, 0);
			if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
				tb_SetCallbackPaused((void*) ADDR_538060, 0);
			}
			return;
		}
		d3_SelectSceneContext(v, 0);
		if (d3_CurrentFloor != 0) {
			d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
		}
		d3_SelectSceneContext(d3_CurrentContextIndex, 0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
		*p = v;
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (!*(char*) (*p * 0x3e0 + (int) g_fd7f75)) {
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (gm_InWorldHud != 0 && d2_SceneOverlayModalCount <= 0) {
		flags = (main_LoopFlags & 0xfffffff7) | 0x80;
		mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
		while (!(*mode & 4)) {
			main_RunFrameLoop(0, flags);
		}
		d2_ClearScreen();
		d2_ReleaseOverlaySprite(mode);
		progress = 0x521c50;
	}
	obj = *p;
	d3_SelectSceneContext(obj, 0);
	init_GetGebaeudeSceneName(prototypeIndex, scene);
	sprintf(name, "scenes/*gb_%s.ed3", scene);
	strupr(name);
	if (!d3_LoadScene(name, 0, progress)) {
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (d3_CurrentFloor != 0) {
		d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
	}
	d3_SelectSceneContext(d3_CurrentContextIndex, 0);
	d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
	*(int*) (d3_ActiveScene + 0xb0) = 0;
	d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
	d3sm_Rebuild(*(int*) (d3_ActiveScene + 0xb0), (int) d3_CurrentFloor);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
	for (v = ADDR_14D0020; v < ADDR_14D0C20; v += 4) {
		char* e = *(char**) v;

		if (e != 0 && *(int*) (e + 0x88) == obj * 0x3e0 + (int) d3_Universes) {
			if (CompareVector3WithinTolerance((float*) (e + 0x38), (float*) d3_ZeroVec4, 0.5f)) {
				char* d;

				if ((*(int*) (e + 0x124) == 0 || (d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER")) == 0) &&
					(d = ch_SelectRandomDummy()) == 0 && (d = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) == 0 &&
					(d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) == 0) {
					continue;
				}
				d3_TransformPoint(d, d + 0x4c, (float*) pos);
				ch_SetPosition((int) e, pos, 1);
			}
			else {
				ch_SetPosition((int) e, e + 0x38, 1);
			}
		}
	}
	*(char*) (*p * 0x3e0 + (int) g_fd7f75) = 0;
	d3_SelectSceneContext(saved, 0);
	if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
		tb_SetCallbackPaused((void*) ADDR_538060, 0);
	}
}
#else
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <stdio.h>
#include <string.h>
extern void gm_AdvanceGameClock(void);
extern char d3_Universes[];
extern const float d3_ZeroVec4[4];
extern int d3_CurrentContextIndex;
extern unsigned char gm_ClientModeFlags;
extern unsigned char* lpGebaeudePROT;
extern char gm_InWorldHud;
extern int d2_SceneOverlayModalCount;
extern int main_LoopFlags;
extern int d3_ActiveScene;
extern char* d3_CurrentFloor;
extern int d2_InsideBuildingActive;

int tb_IsCallbackPaused(void*);
int tb_SetCallbackPaused(void*, int);
unsigned char* d2_StartScreenFade(int, int, int, int, char*, int, int);
void d2_ReleaseOverlaySprite(void*);
int init_GetGebaeudeSceneName(int idx, char* out);
void d3_SelectSceneContext(int a, int b);
char d3_LoadScene(const char* filename, void* stream, int progress);
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force);
void d3sm_Destroy(char*);
void d3sm_Rebuild(int, int);
void d3_TraverseSceneObjects(int, int, int, void*);
void d3_TransformPoint(char* src, char* pos, float* out);
void ch_SetPosition(int, void*, int);
char* ch_SelectRandomDummy(void);
void ReportMessage(const char* msg);
int main_RunFrameLoop(void*, int);
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);

/* lpGebaeudePROT row (0x24d bytes); only the leading type byte is read here. */
typedef struct {
	unsigned char type;
	char pad1[0x24c];
} GebProt_5110d0;

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4fbda0: addresses read from its body (D18) */
#define ADDR_1043695 0xfe8595
#define ADDR_538060 ((int) gm_AdvanceGameClock)
#define ADDR_526BF0 ((int) d2_UpdateProgressOverlay)
#define ADDR_5105A0 ((int) d3_ResolveSceneObjectProtoId)
#define ADDR_510BD0 ((int) d3_InitBuildingSceneAnimRates)
#define ADDR_14D0020 0x1474f20
#define ADDR_14D0C20 0x1475b20
#else
#define ADDR_1043695 0x1043695
#define ADDR_538060 ((int) gm_AdvanceGameClock)
#define ADDR_526BF0 ((int) d2_UpdateProgressOverlay)
#define ADDR_5105A0 ((int) d3_ResolveSceneObjectProtoId)
#define ADDR_510BD0 ((int) d3_InitBuildingSceneAnimRates)
#define ADDR_14D0020 0x14d0020
#define ADDR_14D0C20 0x14d0c20
#endif
/* ADDRESS: GOLDTL 0x005110d0 */
/* ADDRESS: GOLDDETL 0x004fbda0 */
/* ADDRESS: GOLDDE 0x0050dc30 */
void init_LoadGebaeudeScene(int prototypeIndex)
{
	char name[260];
	char scene[128];
	char pos[16];
	char tmp[512];
	char* p;
	unsigned char* mode;
	int v;
	int obj;
	int saved;
	int restore;
	int progress;
	int flags;

	saved = d3_CurrentContextIndex;
	progress = 0;
	restore = 0;
	if ((gm_ClientModeFlags & 8) != 0 && !tb_IsCallbackPaused((void*) ADDR_538060)) {
		tb_SetCallbackPaused((void*) ADDR_538060, 1);
		restore = 1;
	}
	p = (char*) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[prototypeIndex].category + d3_BuildingCategorySceneIndices);
	if (*p == (char) 0xff) {
		if (gm_InWorldHud != 0 && (d2_SceneOverlayModalCount <= 0 || d2_InsideBuildingActive != 0)) {
			flags = (main_LoopFlags & 0xfffffff7) | 0x80;
			mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
			while (!(*mode & 4)) {
				main_RunFrameLoop(0, flags);
			}
			d2_ReleaseOverlaySprite(mode);
			progress = ADDR_526BF0;
		}
		v = d3_FindFreeSceneContext();
		if (v == -1) {
			ReportMessage("init_LoadGebaeudeScene:Could not find a free universe...");
		}
		d3_SelectSceneContext(v, 0);
		init_GetGebaeudeSceneName(prototypeIndex, tmp);
		sprintf(name, "scenes/*gb_%s.ed3", tmp);
		strupr(name);
		sprintf(tmp, "init_LoadGebaeudeScene: %s", name);
		if (!d3_LoadScene(name, 0, progress)) {
			d3_SelectSceneContext(saved, 0);
			if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
				tb_SetCallbackPaused((void*) ADDR_538060, 0);
			}
			return;
		}
		d3_SelectSceneContext(v, 0);
		if (d3_CurrentFloor != 0) {
			d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
		}
		d3_SelectSceneContext(d3_CurrentContextIndex, 0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
		d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
		*p = v;
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (!*(char*) (*p * 0x3dc + ADDR_1043695)) {
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (gm_InWorldHud != 0 && d2_SceneOverlayModalCount <= 0) {
		flags = (main_LoopFlags & 0xfffffff7) | 0x80;
		mode = d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x32, 1);
		while (!(*mode & 4)) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite(mode);
		progress = ADDR_526BF0;
	}
	obj = *p;
	d3_SelectSceneContext(obj, 0);
	init_GetGebaeudeSceneName(prototypeIndex, scene);
	sprintf(name, "scenes/*gb_%s.ed3", scene);
	strupr(name);
	if (!d3_LoadScene(name, 0, progress)) {
		d3_SelectSceneContext(saved, 0);
		if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
			tb_SetCallbackPaused((void*) ADDR_538060, 0);
		}
		return;
	}
	if (d3_CurrentFloor != 0) {
		d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
	}
	d3_SelectSceneContext(d3_CurrentContextIndex, 0);
	d3sm_Destroy(*(char**) (d3_ActiveScene + 0xb0));
	*(int*) (d3_ActiveScene + 0xb0) = 0;
	d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
	d3sm_Rebuild(*(int*) (d3_ActiveScene + 0xb0), (int) d3_CurrentFloor);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x160, (void*) ADDR_5105A0);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 6, (void*) ADDR_510BD0);
	for (v = ADDR_14D0020; v < ADDR_14D0C20; v += 4) {
		char* e = *(char**) v;

		if (e != 0 && *(int*) (e + 0x88) == obj * 0x3dc + (int) d3_Universes) {
			if (CompareVector3WithinTolerance((float*) (e + 0x38), (float*) d3_ZeroVec4, 0.5f)) {
				char* d;

				if ((*(int*) (e + 0x124) == 0 || (d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER")) == 0) &&
					(d = ch_SelectRandomDummy()) == 0 && (d = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) == 0 &&
					(d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) == 0) {
					continue;
				}
				d3_TransformPoint(d, d + 0x4c, (float*) pos);
				ch_SetPosition((int) e, pos, 1);
			}
			else {
				ch_SetPosition((int) e, e + 0x38, 1);
			}
		}
	}
	*(char*) (*p * 0x3dc + ADDR_1043695) = 0;
	d3_SelectSceneContext(saved, 0);
	if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
		tb_SetCallbackPaused((void*) ADDR_538060, 0);
	}
}
#endif
