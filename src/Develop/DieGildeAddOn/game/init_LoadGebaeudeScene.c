#include <string.h>
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern int d3_CurrentContextIndex;
extern unsigned char gm_ClientModeFlags;
extern unsigned char* lpGebaeudePROT;
extern char gm_InWorldHud;
extern int g_774670;
extern int main_LoopFlags;
extern int g_1040494;
extern int d2_ScreenHeight;
extern int d3_ActiveScene;
extern char* d3_CurrentFloor;
extern int d2_InsideBuildingActive;

int __cdecl tb_IsCallbackPaused(void*);
int __cdecl tb_SetCallbackPaused(void*, int);
unsigned char* __cdecl d2_StartScreenFade(int, int, int, int, char*, int, int);
void __cdecl d2_ReleaseOverlaySprite(unsigned char*);
int __cdecl init_GetGebaeudeSceneName(int idx, char* out);
void __cdecl d3_SelectSceneContext(int a, int b);
char __cdecl d3_LoadScene(const char* filename, void* stream, int progress);
void __cdecl d3_UpdateSceneDetailLevel(char* a1, unsigned char a2);
int __cdecl d3sm_GetSceneSuperMap(char* p);
void __cdecl gv_Free3Fields(int);
void __cdecl d3sm_Rebuild(int, int);
char __cdecl d3_TraverseSceneObjects(char* scene, char* node, unsigned int flags, void (__cdecl* cb)(char*));
int __cdecl CompareVector3WithinTolerance(float* a, float* b, float eps);
void __cdecl d3_TransformPoint(char* src, char* pos, float* out);
void __cdecl ch_SetPosition(int, void*, int);
char* __cdecl ch_SelectRandomDummy(void);
int __cdecl d3_FindFreeSceneContext(void);
void __cdecl ReportClientMessage(const char* msg);
int __cdecl main_RunFrameLoop(void*, int);
char* __cdecl d3_FindSceneObject(int, int, int, char*);

/* lpGebaeudePROT row (0x24d bytes); only the leading type byte is read here. */
typedef struct {
	unsigned char type;
	char pad1[0x24c];
} GebProt_5110d0;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4fbda0: addresses read from its body (D18) */
#define ADDR_7F3B00 0x79bc20
#define ADDR_1043695 0xfe8595
#define ADDR_10432C0 0xfe81c0
#define ADDR_662D70 0x615c70
#else
#define ADDR_7F3B00 0x7f3b00
#define ADDR_1043695 0x1043695
#define ADDR_10432C0 0x10432c0
#define ADDR_662D70 0x662d70
#endif
/* ADDRESS: GOLDTL 0x005110d0 */
/* ADDRESS: GOLDDE 0x004fbda0 */
void __cdecl init_LoadGebaeudeScene(int prototypeIndex)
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
	if ((gm_ClientModeFlags & 8) != 0 && !tb_IsCallbackPaused((void*) 0x538060)) {
		tb_SetCallbackPaused((void*) 0x538060, 1);
		restore = 1;
	}
	p = (char*) (((BUILDING_PROTOTYPE*)lpGebaeudePROT)[prototypeIndex].category + ADDR_7F3B00);
	if (*p == (char) 0xff) {
		if (gm_InWorldHud != 0 && (g_774670 <= 0 || d2_InsideBuildingActive != 0)) {
			flags = (main_LoopFlags & 0xfffffff7) | 0x80;
			mode = d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, "BLACK", 0x32, 1);
			while (!(*mode & 4)) {
				main_RunFrameLoop(0, flags);
			}
			d2_ReleaseOverlaySprite(mode);
			progress = 0x526bf0;
		}
		v = d3_FindFreeSceneContext();
		if (v == -1) {
			ReportClientMessage("init_LoadGebaeudeScene:Could not find a free universe...");
		}
		d3_SelectSceneContext(v, 0);
		init_GetGebaeudeSceneName(prototypeIndex, tmp);
		sprintf(name, "scenes/*gb_%s.ed3", tmp);
		strupr(name);
		sprintf(tmp, "init_LoadGebaeudeScene: %s", name);
		if (!d3_LoadScene(name, 0, progress)) {
			d3_SelectSceneContext(saved, 0);
			goto done;
		}
		d3_SelectSceneContext(v, 0);
		if (d3_CurrentFloor != 0) {
			d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
		}
		d3_SelectSceneContext(d3_CurrentContextIndex, 0);
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x160, (void (__cdecl*)(char*)) 0x5105a0);
		d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 6, (void (__cdecl*)(char*)) 0x510bd0);
		*p = (char) v;
		d3_SelectSceneContext(saved, 0);
		goto done;
	}
	if (!*(char*) (*p * 0x3dc + ADDR_1043695)) {
		goto done;
	}
	if (gm_InWorldHud != 0 && g_774670 <= 0) {
		flags = (main_LoopFlags & 0xfffffff7) | 0x80;
		mode = d2_StartScreenFade(0, 0, g_1040494, d2_ScreenHeight, "BLACK", 0x32, 1);
		while (!(*mode & 4)) {
			main_RunFrameLoop(0, flags);
		}
		d2_ReleaseOverlaySprite(mode);
		progress = 0x526bf0;
	}
	obj = *p;
	d3_SelectSceneContext(obj, 0);
	init_GetGebaeudeSceneName(prototypeIndex, scene);
	sprintf(name, "scenes/*gb_%s.ed3", scene);
	strupr(name);
	if (!d3_LoadScene(name, 0, progress)) {
		d3_SelectSceneContext(saved, 0);
		goto done;
	}
	if (d3_CurrentFloor != 0) {
		d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
	}
	d3_SelectSceneContext(d3_CurrentContextIndex, 0);
	gv_Free3Fields(*(int*) (d3_ActiveScene + 0xb0));
	*(int*) (d3_ActiveScene + 0xb0) = 0;
	d3sm_GetSceneSuperMap((char*) d3_ActiveScene);
	d3sm_Rebuild(*(int*) (d3_ActiveScene + 0xb0), (int) d3_CurrentFloor);
	d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 0x160, (void (__cdecl*)(char*)) 0x5105a0);
	d3_TraverseSceneObjects((char*) d3_ActiveScene, 0, 6, (void (__cdecl*)(char*)) 0x510bd0);
	for (v = 0x14d0020; v < 0x14d0c20; v += 4) {
		char* e = *(char**) v;

		if (e != 0 && *(int*) (e + 0x88) == obj * 0x3dc + ADDR_10432C0) {
			if (CompareVector3WithinTolerance((float*) (e + 0x38), (float*) ADDR_662D70, 0.5f)) {
				char* d;

				if ((*(int*) (e + 0x124) == 0 || (d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER")) == 0)
					&& (d = ch_SelectRandomDummy()) == 0
					&& (d = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) == 0
					&& (d = d3_FindSceneObject(0, 0x100, 0, "dummy_TRANSPORTER_ENTRY")) == 0)
					continue;
				d3_TransformPoint(d, d + 0x4c, (float*) pos);
				ch_SetPosition((int) e, pos, 1);
			} else {
				ch_SetPosition((int) e, e + 0x38, 1);
			}
		}
	}
	*(char*) (*p * 0x3dc + ADDR_1043695) = 0;
	d3_SelectSceneContext(saved, 0);
done:
	if ((gm_ClientModeFlags & 8) != 0 && restore != 0) {
		tb_SetCallbackPaused((void*) 0x538060, 0);
	}
}
