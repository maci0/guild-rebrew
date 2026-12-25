/* Start values of the d3 variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_triangle_neighbors.h"

const float d3_TwoPi = 6.2831855f;

unsigned int d3_AnimCacheBudget = 0x400000;
/* Flag bits, fill mode and, in Gold, the largest mip filter (D3D_RENDER_OPTIONS). */
#ifdef REBREW_GOLD
int d3_DefaultRenderStateFlags[3] = {350, 3, 2};
#else
int d3_DefaultRenderStateFlags[2] = {7, 3};
#endif

unsigned int d3_LastSceneScriptTick = 0xffffffff;
float d3_CameraMinHeight = 450.0f;
float d3_CameraMinPitch = -0.4712389f;
float d3_CameraMaxHeight = 1600.0f;
float d3_CameraMaxPitch = -1.0821041f;
int d3_CameraAnimDuration = 50;
float d3_CameraPanSpeedScale = 1.0f;
float d3_SummerAmbientColorPresets[7][4] = {
	{26.0f, 15.0f, 71.0f},
	{23.0f, 34.0f, 55.0f},
	{68.0f, 51.0f, 43.0f},
	{99.0f, 78.0f, 40.0f},
	{71.0f, 56.0f, 37.0f},
	{34.0f, 22.0f, 52.0f},
	{26.0f, 15.0f, 71.0f}
};
float d3_WinterAmbientColorPresets[7][4] = {
	{17.0f, 15.0f, 71.0f},
	{14.0f, 27.0f, 58.0f},
	{14.0f, 22.0f, 58.0f},
	{20.0f, 32.0f, 55.0f},
	{20.0f, 24.0f, 61.0f},
	{20.0f, 12.0f, 46.0f},
	{17.0f, 15.0f, 71.0f}
};
int d3_LastDaylightPhaseIndex = -1;
float d3_DaylightPhaseFraction = 0.5f;
int d3_LastStormHour = -1;
int d3_ViewportLeft_2 = 0;
int d3_ViewportTop_2 = 0;
int d3_ViewportRight_2 = 694;
int d3_ViewportBottom_2 = 600;

#ifdef REBREW_GOLD

#else

#endif
#ifdef REBREW_GOLD

#else

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)

char d3_DebugMouseAxisXEnabled = 1;
char d3_DebugMouseAxisYEnabled = 1;
#endif
