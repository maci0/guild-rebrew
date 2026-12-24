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

#pragma pack(1)
/* SIZE 0xa */
struct hm_6a2900 {
	int pad;
	char h;
	char m;
	int v;
};
#pragma pack()
extern struct hm_6a2900 gm_DaylightPhaseSchedule[6];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
#include "Develop/DieGildeAddOn/game/hourly_weather.h"

double fabs(double);
int abs(int);
#pragma intrinsic(fabs, abs)

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int mask, char (*fn)(char*, int), int arg);
#endif
#ifdef REBREW_GOLD
#include "d3_gold_scene_visit.h"
#endif
void d3_BlendSceneLightingPreset(int idx, float frac, float w, int changed);

/* Day-light phase from the clock. v is reused for the truncated phase so it
 * shares the dead parameter slot, and the 0.2 test is written !(d > 0.2)
 * for the reference's `and eax, 0x4100` form. */
/* ADDRESS: GOLDDETL 0x00513b70 */
/* ADDRESS: GOLDDE 0x00525ad0 */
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
	if (s < gm_DaylightPhaseSchedule[0].v) {
		v = 0;
	}
	else if (s < gm_DaylightPhaseSchedule[1].v) {
		v = (s - gm_DaylightPhaseSchedule[0].v) * 100 / (gm_DaylightPhaseSchedule[1].v - gm_DaylightPhaseSchedule[0].v);
	}
	else if (s < gm_DaylightPhaseSchedule[2].v) {
		v = (s - gm_DaylightPhaseSchedule[1].v) * 100 /
				(gm_DaylightPhaseSchedule[2].v - gm_DaylightPhaseSchedule[1].v) +
			100;
	}
	else if (s < gm_DaylightPhaseSchedule[3].v) {
		v = (s - gm_DaylightPhaseSchedule[2].v) * 200 /
				(gm_DaylightPhaseSchedule[3].v - gm_DaylightPhaseSchedule[2].v) +
			200;
	}
	else if (s < gm_DaylightPhaseSchedule[4].v) {
		v = (s - gm_DaylightPhaseSchedule[3].v) * 100 /
				(gm_DaylightPhaseSchedule[4].v - gm_DaylightPhaseSchedule[3].v) +
			400;
	}
	else if (s < gm_DaylightPhaseSchedule[5].v) {
		v = (s - gm_DaylightPhaseSchedule[4].v) * 100 /
				(gm_DaylightPhaseSchedule[5].v - gm_DaylightPhaseSchedule[4].v) +
			500;
	}
	else {
		v = 600;
	}
	if (d3_CloudSkyLayer != 0) {
		light = d3_CloudSkyLayer[DAYLIGHT_CUR_BYTE_OFF] * 0.003921569f;
	}
	if (((Slot_52a960*) d3_SceneContextSlots)[d3_CurrentContextIndex].f2c != 0 &&
		(unsigned int) gm_GameTicks < (unsigned int) (gm_HourlyWeatherSlots.samples.lightning_times[0] +
													  gm_HourlyWeatherSlots.samples.lightning_times[1])) {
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
