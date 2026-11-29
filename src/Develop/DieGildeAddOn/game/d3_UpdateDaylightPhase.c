

#pragma pack(2)
// SIZE 0xe
typedef struct {
	int day;
	unsigned short hour;
	int minute;
	int second;
} Stamp;
#pragma pack()

typedef struct {
	char pad0[0x2c];
	int f2c;
#ifdef REBREW_GOLD
	char pad30[0x3e0 - 0x30];
#else
	char pad30[0x3dc - 0x30];
#endif
} Slot_52a960;
// SIZE 0x3dc

#ifdef REBREW_GOLD
#define DAYLIGHT_CUR_BYTE_OFF 0x26
#else
#define DAYLIGHT_CUR_BYTE_OFF 0x2a
#endif

#include "Develop/client_types.h"

extern int g_6a2902;
extern int g_6a290c;
extern int g_6a2916;
extern int g_6a2920;
extern int g_6a292a;
extern int g_6a2934;
extern unsigned char* g_7e4548;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern Slot_1043340 g_1043340[64];
extern int g_7e4468;
extern int g_7e446c;
extern volatile int gm_GameTicks;
extern int g_77472c;
extern float g_7e42e0;
extern int g_7e4380;
extern int g_7e2a60;
extern int g_6a2bd8;
extern char g_7746fc;
extern int d3_ActiveScene;
extern int g_774728;
extern float g_6a2bec;

double __cdecl fabs(double);
int __cdecl abs(int);
#pragma intrinsic(fabs, abs)

char __cdecl d3_ToggleSceneObjFlag(char* e, int flag);
void __cdecl d3_InterpolateSceneFog(int a, int b, float v);
void __cdecl d3_VisitSceneObjects(int list, int a, int mask, char (__cdecl* fn)(char*, int), int arg);
void __cdecl d3_BlendSceneLightingPreset(int idx, float frac, float w, int changed);

/* Day-light phase from the clock. v is reused for the truncated phase so it
 * shares the dead parameter slot, and the 0.2 test is written !(d > 0.2)
 * for the reference's `and eax, 0x4100` form. */
/* ADDRESS: GOLDDE 0x00513b70 */
void __cdecl d3_UpdateDaylightPhase(char* now)
{
	int s;
	int v;
	float light;
	float x;
	float frac;
	int idx;
	int changed;

	light = 0.0f;
	s = (((Stamp*) now)->hour * 60 + ((Stamp*) now)->minute) * 60;
	if (s < g_6a2902) {
		v = 0;
	} else if (s < g_6a290c) {
		v = (s - g_6a2902) * 100 / (g_6a290c - g_6a2902);
	} else if (s < g_6a2916) {
		v = (s - g_6a290c) * 100 / (g_6a2916 - g_6a290c) + 100;
	} else if (s < g_6a2920) {
		v = (s - g_6a2916) * 200 / (g_6a2920 - g_6a2916) + 200;
	} else if (s < g_6a292a) {
		v = (s - g_6a2920) * 100 / (g_6a292a - g_6a2920) + 400;
	} else if (s < g_6a2934) {
		v = (s - g_6a292a) * 100 / (g_6a2934 - g_6a292a) + 500;
	} else {
		v = 600;
	}
	if (g_7e4548 != 0) {
		light = g_7e4548[DAYLIGHT_CUR_BYTE_OFF] * 0.003921569f;
	}
	if (((Slot_52a960*)g_1043340)[d3_CurrentContextIndex].f2c != 0 && (unsigned int) gm_GameTicks < (unsigned int) (g_7e4468 + g_7e446c)) {
		d3_InterpolateSceneFog(0, 2, 1.0f);
		g_77472c = 1;
		return;
	}
	if (g_77472c != 0) {
		d3_InterpolateSceneFog(0, 1, light);
		g_77472c = 0;
	}
	if ((fabs(g_7e42e0 - 1.0f) < 0.1 && abs(g_7e4380 - v) < 10 && g_7e2a60 == d3_CurrentContextIndex) || d3_ActiveCameraAnimation != 0) {
		d3_InterpolateSceneFog(0, 1, light);
		return;
	}
	if (!(fabs(g_7e42e0 - 1.0f) > 0.2) && abs(g_7e4380 - v) < 100) {
		changed = g_7e2a60 != d3_CurrentContextIndex;
	} else {
		changed = 1;
	}
	g_7e2a60 = d3_CurrentContextIndex;
	g_7e4380 = v;
	g_7e42e0 = 1.0f;
	x = (float)(v * 0.01);
	v = (int) x;
	idx = v % 7;
	if (g_6a2bd8 != idx && ((Slot_52a960*)g_1043340)[d3_CurrentContextIndex].f2c != 0) {
		if (idx >= 0 && g_7746fc == 0) {
			d3_VisitSceneObjects(d3_ActiveScene, 0, 6, d3_ToggleSceneObjFlag, 0);
			g_7746fc++;
		} else if (idx >= 3 && g_7746fc == 1) {
			d3_VisitSceneObjects(d3_ActiveScene, 0, 6, d3_ToggleSceneObjFlag, 1);
			g_7746fc++;
		}
		g_6a2bd8 = idx;
	}
	g_774728 = idx;
	frac = x - v;
	g_6a2bec = frac;
	d3_BlendSceneLightingPreset(idx, frac, 1.0f, changed);
	d3_InterpolateSceneFog(0, 1, light);
}
