/* Start values of the d3 variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_triangle_neighbors.h"

const float d3_TwoPi = 6.2831855f;
const D3_TRIANGLE_NEIGHBORS d3_TriangleVertexNeighbors[3] = {{1, 2}, {2, 0}, {0, 1}};
/* Three rows of four: the forward and the right axis, then the up axis, whose three values
 * have their own names. d3_UpdateCannonAimMatrices reads each row as a vector. */
const float d3_UnitAxisVectors[8] = {0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
const float d3_BasisUpX = 0.0f;
const float d3_BasisUpY = 1.0f;
const float d3_BasisUpZ = 0.0f;
const float d3_ShadowSizeThresholds[2] = {60.0f, 200.0f};
const char d3_TerrainSurfaceNames[15][9] = {
	"_ill*",
	"_unk*",
	"SAND",
	"ERDE",
	"WIESE",
	"MOOR",
	"PFLASTER",
	"KIESEL",
	"FELS",
	"EIS",
	"WASSER",
	"WEG",
	"WEG",
	"_ill*",
	""
};
const float d3_TextureScrollSpeeds[15] = {
	0.000033333334f,
	0.00006666667f,
	0.000100000005f,
	0.00013333333f,
	0.00016666668f,
	0.00023333333f,
	0.00029999999f,
	0.00004f,
	0.000050000002f,
	0.00063333334f,
	0.00080000004f,
	0.0009666667f,
	0.0011666667f,
	0.0014f,
	0.0016666666f
};
/* Milliseconds a frame lasts, by animation rate minus one. */
float d3snd_AmbientRanges[6] = {0.0f, 30.0f, 25.0f, 20.0f, 15.0f, 10.0f};
int d3snd_AmbientVolumes[7] = {0, 70, 70, 70, 70, 60};
char d3snd_AmbientSampleNames[6][25] =
	{"", "FliesstSchnell_l", "FliesstMittel_l", "FliesstLangsam_l", "Platsch_s", "Platsch_s"};
const unsigned int d3_TextureFramePeriods[10] = {15, 13, 11, 9, 8, 7, 5, 3, 2, 1};
int d3snd_SourceCount = 10;
unsigned int d3_AnimCacheBudget = 0x400000;
/* Flag bits, fill mode and, in Gold, the largest mip filter (D3D_RENDER_OPTIONS). */
#ifdef REBREW_GOLD
int d3_DefaultRenderStateFlags[3] = {350, 3, 2};
#else
int d3_DefaultRenderStateFlags[2] = {7, 3};
#endif
int d3_ActiveFogPaletteIndex = -1;
float d3_FogDistanceScale = 1.0f;
unsigned int d3_ModelDetailMode = 2;
char d3_AnimationBaseDir[256] = "animations/";
int d3_DefaultMipLevels = 8;
float d3snd_VoiceVolumeScale = 1.0f;
char d3_FloorDetailStep = 2;
float d3snd_AmbientVolumeScale = 0.7f;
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
unsigned int d3_FriedhofChatLastTick = 0xffffffff;
float d3_ProjectileTimeScale = 1.5f;
float d3_TerrainTraceClearance = 98.4252f;
float d3_DefaultParticleColor[4] = {0.0f, 0.0f, 1.0f, 25.0f};
#ifdef REBREW_GOLD
int d3_MaxLightingUpdateVerts = 512;
#else
int d3_MaxLightingUpdateVerts;
#endif
#ifdef REBREW_GOLD
int d3_MaxGeometryUpdateVerts = 128;
#else
int d3_MaxGeometryUpdateVerts;
#endif

#ifndef REBREW_GOLD
const char d3_FormatNameTable[12][12] = {
	"R8G8B8",
	"A8R8G8B8",
	"X8R8G8B8",
	"R5G6B5",
	"X1R5G5B5",
	"A1R5G5B5",
	"A4R4G4B4",
	"R3G3B2",
	"",
	"A8R3G3B2",
	"X4R4G4B4",
	"A2B10G10R10"
};
const int d3_FormatBitsPerPixel[12] = {24, 32, 32, 16, 16, 16, 16, 8, 0, 16, 16, 32};
int d3_DisplaySetupLastAdapter = -1;
float d3_GammaContrast[3] = {1.0f, 1.0f, 1.0f};
float d3_GammaExponent[3] = {1.0f, 1.0f, 1.0f};
float d3_CachedViewportWidth = -1.0f;
float d3_CachedViewportHeight = -1.0f;
float d3_CachedViewportX = -1.0f;
float d3_CachedViewportY = -1.0f;
float d3_CachedProjZNear = -1.0f;
float d3_CachedProjZFar = -1.0f;
float d3_CachedProjFov = -1.0f;
float d3_CachedProjAspect = -1.0f;
float d3_DefaultMaterialDiffuseR = 1.0f;
float d3_DefaultMaterialDiffuseG = 1.0f;
float d3_DefaultMaterialDiffuseB = 1.0f;
float d3_LightAtten2Base = 1.0f;
float d3_LightAtten2Scale = 1.0f;
float d3_DirLightPowerScale = 3.921569e-06f;
float d3_PointLightPowerScale = 0.039215688f;
char d3_DynamicLightSortEnabled = 1;
int d3_RenderVertexBufferCapacity = 4096;
#endif

#ifdef REBREW_GOLD
const char d3_FloorMipmapPrefixes[3][11] = {"", "_high_1", "_high_2"};
float d3_SceneFogDistance = 200.0f;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
float d3_CameraIntroOffsets[4][4] =
	{{-200.0f, 200.0f, -200.0f}, {-200.0f, 200.0f, 200.0f}, {200.0f, 200.0f, 200.0f}, {200.0f, 200.0f, -200.0f}};
char d3_DebugMouseAxisXEnabled = 1;
char d3_DebugMouseAxisYEnabled = 1;
#endif
