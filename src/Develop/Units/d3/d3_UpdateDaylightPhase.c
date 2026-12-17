#pragma pack(2)
/* SIZE 0xe */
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
/* SIZE 0x3dc */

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
extern int d3_DaylightNightStartSec;
extern unsigned char* d3_CloudSkyLayer;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern int g_7e4468;
extern int g_7e446c;
extern volatile int gm_GameTicks;
extern int d3_DaylightLightingFrozen;
extern float d3_DaylightCloudFactor;
extern int d3_LastDaylightTimelinePos;
extern int d3_LastDaylightContextIndex;
extern int d3_LastDaylightPhaseIndex;
extern char d3_DaylightLampStage;
extern int d3_DaylightPhaseIndex;
extern float d3_DaylightPhaseFraction;

double fabs(double);
int abs(int);
#pragma intrinsic(fabs, abs)

void d3_VisitSceneObjects(int scene, int node, int mask, char (*fn)(char*, int), int arg);
#ifdef REBREW_GOLD
#include "d3_gold_scene_visit.h"
#endif
void d3_BlendSceneLightingPreset(int idx, float frac, float w, int changed);

/* Day-light phase from the clock. v is reused for the truncated phase so it
 * shares the dead parameter slot, and the 0.2 test is written !(d > 0.2)
 * for the reference's `and eax, 0x4100` form. */
/* ADDRESS: GOLDDETL 0x00513b70 */
void d3_UpdateDaylightPhase(char* now)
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
	}
	else if (s < g_6a290c) {
		v = (s - g_6a2902) * 100 / (g_6a290c - g_6a2902);
	}
	else if (s < g_6a2916) {
		v = (s - g_6a290c) * 100 / (g_6a2916 - g_6a290c) + 100;
	}
	else if (s < g_6a2920) {
		v = (s - g_6a2916) * 200 / (g_6a2920 - g_6a2916) + 200;
	}
	else if (s < g_6a292a) {
		v = (s - g_6a2920) * 100 / (g_6a292a - g_6a2920) + 400;
	}
	else if (s < d3_DaylightNightStartSec) {
		v = (s - g_6a292a) * 100 / (d3_DaylightNightStartSec - g_6a292a) + 500;
	}
	else {
		v = 600;
	}
	if (d3_CloudSkyLayer != 0) {
		light = d3_CloudSkyLayer[DAYLIGHT_CUR_BYTE_OFF] * 0.003921569f;
	}
	if (((Slot_52a960*) d3_SceneContextSlots)[d3_CurrentContextIndex].f2c != 0 &&
		(unsigned int) gm_GameTicks < (unsigned int) (g_7e4468 + g_7e446c)) {
		d3_InterpolateSceneFog(0, 2, 1.0f);
		d3_DaylightLightingFrozen = 1;
		return;
	}
	if (d3_DaylightLightingFrozen != 0) {
		d3_InterpolateSceneFog(0, 1, light);
		d3_DaylightLightingFrozen = 0;
	}
	if ((fabs(d3_DaylightCloudFactor - 1.0f) < 0.1 && abs(d3_LastDaylightTimelinePos - v) < 10 &&
		 d3_LastDaylightContextIndex == d3_CurrentContextIndex) ||
		d3_ActiveCameraAnimation != 0) {
		d3_InterpolateSceneFog(0, 1, light);
		return;
	}
	if (!(fabs(d3_DaylightCloudFactor - 1.0f) > 0.2) && abs(d3_LastDaylightTimelinePos - v) < 100) {
		changed = d3_LastDaylightContextIndex != d3_CurrentContextIndex;
	}
	else {
		changed = 1;
	}
	d3_LastDaylightContextIndex = d3_CurrentContextIndex;
	d3_LastDaylightTimelinePos = v;
	d3_DaylightCloudFactor = 1.0f;
	x = (v * 0.01);
	v = x;
	idx = v % 7;
	if (d3_LastDaylightPhaseIndex != idx && ((Slot_52a960*) d3_SceneContextSlots)[d3_CurrentContextIndex].f2c != 0) {
		if (idx >= 0 && d3_DaylightLampStage == 0) {
			d3_VisitSceneObjects(d3_ActiveScene, 0, 6, d3_ToggleSceneObjFlag, 0);
			d3_DaylightLampStage++;
		}
		else if (idx >= 3 && d3_DaylightLampStage == 1) {
			d3_VisitSceneObjects(d3_ActiveScene, 0, 6, d3_ToggleSceneObjFlag, 1);
			d3_DaylightLampStage++;
		}
		d3_LastDaylightPhaseIndex = idx;
	}
	d3_DaylightPhaseIndex = idx;
	frac = x - v;
	d3_DaylightPhaseFraction = frac;
	d3_BlendSceneLightingPreset(idx, frac, 1.0f, changed);
	d3_InterpolateSceneFog(0, 1, light);
}
