#ifndef SRC_DEVELOP_UNITS_D3_D3_STORAGE_H
#define SRC_DEVELOP_UNITS_D3_D3_STORAGE_H

#include "Units/d3/d3_d3d_device.h"

#include <stddef.h>

#if defined(REBREW_GOLD)
typedef struct D3_TEX_STATUSDATA {
	int d3_NextTextureId;
	void* d3_HiColorTextureBank;
	unsigned int d3_TextureCount;
	unsigned int d3_TextureScrollLastTick;
	unsigned int d3_HiColorTextureCount;
	int d3_SurfaceCacheCursor;
	int d3_TextureRootDir;
} D3_TEX_STATUSDATA;
typedef char check_d3_tex_StatusData_size[sizeof(D3_TEX_STATUSDATA) == 28 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_NextTextureId_off[offsetof(D3_TEX_STATUSDATA, d3_NextTextureId) == 0 ? 1 : -1];
typedef char
	check_d3_tex_StatusData_d3_HiColorTextureBank_off[offsetof(D3_TEX_STATUSDATA, d3_HiColorTextureBank) == 4 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_TextureCount_off[offsetof(D3_TEX_STATUSDATA, d3_TextureCount) == 8 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_TextureScrollLastTick_off
	[offsetof(D3_TEX_STATUSDATA, d3_TextureScrollLastTick) == 12 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_HiColorTextureCount_off
	[offsetof(D3_TEX_STATUSDATA, d3_HiColorTextureCount) == 16 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_SurfaceCacheCursor_off
	[offsetof(D3_TEX_STATUSDATA, d3_SurfaceCacheCursor) == 20 ? 1 : -1];
typedef char
	check_d3_tex_StatusData_d3_TextureRootDir_off[offsetof(D3_TEX_STATUSDATA, d3_TextureRootDir) == 24 ? 1 : -1];

typedef struct TS_TEXTURE_GLOBALS {
	float d3_TextureScrollUOffsets[32];
	float d3_TextureScrollVOffsets[32];
	D3_TEX_STATUSDATA status;
} TS_TEXTURE_GLOBALS;
typedef char check_ts_texture_Globals_size[sizeof(TS_TEXTURE_GLOBALS) == 284 ? 1 : -1];
typedef char check_ts_texture_Globals_d3_TextureScrollUOffsets_off
	[offsetof(TS_TEXTURE_GLOBALS, d3_TextureScrollUOffsets) == 0 ? 1 : -1];
typedef char check_ts_texture_Globals_d3_TextureScrollVOffsets_off
	[offsetof(TS_TEXTURE_GLOBALS, d3_TextureScrollVOffsets) == 128 ? 1 : -1];
typedef char check_ts_texture_Globals_status_off[offsetof(TS_TEXTURE_GLOBALS, status) == 256 ? 1 : -1];
extern unsigned int d3_TextureBankCount;
#define D3_TEXTURE_BANK_COUNT d3_TextureBankCount
extern TS_TEXTURE_GLOBALS ts_texture_Globals;
#define d3_tex_StatusData ts_texture_Globals.status
#else
typedef struct TS_TEXTURE_GLOBALS {
#if !defined(REBREW_GOLDDETL)
	unsigned int d3_TextureBankCount;
	unsigned char reserved_4[28];
#endif
	float d3_TextureScrollUOffsets[32];
	float d3_TextureScrollVOffsets[32];
} TS_TEXTURE_GLOBALS;
#if defined(REBREW_GOLDDETL)
typedef char check_ts_texture_Globals_size[sizeof(TS_TEXTURE_GLOBALS) == 256 ? 1 : -1];
typedef char check_ts_texture_Globals_d3_TextureScrollUOffsets_off
	[offsetof(TS_TEXTURE_GLOBALS, d3_TextureScrollUOffsets) == 0 ? 1 : -1];
typedef char check_ts_texture_Globals_d3_TextureScrollVOffsets_off
	[offsetof(TS_TEXTURE_GLOBALS, d3_TextureScrollVOffsets) == 128 ? 1 : -1];
typedef struct D3_TEXTURE_BANK_STATE {
	void* bank;
	unsigned int count;
} D3_TEXTURE_BANK_STATE;
typedef char check_d3_TextureBankState_size[sizeof(D3_TEXTURE_BANK_STATE) == 8 ? 1 : -1];
typedef char check_d3_TextureBankState_bank_off[offsetof(D3_TEXTURE_BANK_STATE, bank) == 0 ? 1 : -1];
typedef char check_d3_TextureBankState_count_off[offsetof(D3_TEXTURE_BANK_STATE, count) == 4 ? 1 : -1];
extern D3_TEXTURE_BANK_STATE d3_TextureBankState;
#define D3_TEXTURE_BANK_COUNT d3_TextureBankState.count
#else
typedef char check_ts_texture_Globals_size[sizeof(TS_TEXTURE_GLOBALS) == 288 ? 1 : -1];
typedef char
	check_ts_texture_Globals_d3_TextureBankCount_off[offsetof(TS_TEXTURE_GLOBALS, d3_TextureBankCount) == 0 ? 1 : -1];
typedef char check_ts_texture_Globals_d3_TextureScrollUOffsets_off
	[offsetof(TS_TEXTURE_GLOBALS, d3_TextureScrollUOffsets) == 32 ? 1 : -1];
typedef char check_ts_texture_Globals_d3_TextureScrollVOffsets_off
	[offsetof(TS_TEXTURE_GLOBALS, d3_TextureScrollVOffsets) == 160 ? 1 : -1];
#define D3_TEXTURE_BANK_COUNT ts_texture_Globals.d3_TextureBankCount
#endif
extern TS_TEXTURE_GLOBALS ts_texture_Globals;

typedef struct D3_TEX_STATUSDATA {
	int d3_NextTextureId;
	unsigned int d3_TextureCount;
	unsigned int d3_TextureScrollLastTick;
	int d3_TextureRootDir;
} D3_TEX_STATUSDATA;
typedef char check_d3_tex_StatusData_size[sizeof(D3_TEX_STATUSDATA) == 16 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_NextTextureId_off[offsetof(D3_TEX_STATUSDATA, d3_NextTextureId) == 0 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_TextureCount_off[offsetof(D3_TEX_STATUSDATA, d3_TextureCount) == 4 ? 1 : -1];
typedef char check_d3_tex_StatusData_d3_TextureScrollLastTick_off
	[offsetof(D3_TEX_STATUSDATA, d3_TextureScrollLastTick) == 8 ? 1 : -1];
typedef char
	check_d3_tex_StatusData_d3_TextureRootDir_off[offsetof(D3_TEX_STATUSDATA, d3_TextureRootDir) == 12 ? 1 : -1];
extern D3_TEX_STATUSDATA d3_tex_StatusData;
#endif

typedef struct D3_SHADOW_GLOBALS {
	char d3_ShadowMapEnabled[1];
	unsigned char reserved_1[3];
	unsigned int d3_ShadowMaxTextureSize;
} D3_SHADOW_GLOBALS;
typedef char check_d3_shadow_Globals_size[sizeof(D3_SHADOW_GLOBALS) == 8 ? 1 : -1];
typedef char
	check_d3_shadow_Globals_d3_ShadowMapEnabled_off[offsetof(D3_SHADOW_GLOBALS, d3_ShadowMapEnabled) == 0 ? 1 : -1];
typedef char check_d3_shadow_Globals_d3_ShadowMaxTextureSize_off
	[offsetof(D3_SHADOW_GLOBALS, d3_ShadowMaxTextureSize) == 4 ? 1 : -1];
extern D3_SHADOW_GLOBALS d3_shadow_Globals;

typedef struct D3_SHADOW_STORAGE {
	unsigned char d3_ShadowRenderEnabled;
	char d3_ShadowFormatFlag[1];
} D3_SHADOW_STORAGE;
typedef char check_d3_shadow_Storage_size[sizeof(D3_SHADOW_STORAGE) == 2 ? 1 : -1];
typedef char check_d3_shadow_Storage_d3_ShadowRenderEnabled_off
	[offsetof(D3_SHADOW_STORAGE, d3_ShadowRenderEnabled) == 0 ? 1 : -1];
typedef char
	check_d3_shadow_Storage_d3_ShadowFormatFlag_off[offsetof(D3_SHADOW_STORAGE, d3_ShadowFormatFlag) == 1 ? 1 : -1];
extern D3_SHADOW_STORAGE d3_shadow_Storage;

#if defined(REBREW_GOLD)
extern int d3_RasterHeightParam[6];
extern int d3_RasterHeightGrid;
#define D3_RASTER_HEIGHT_PARAM d3_RasterHeightParam
#define D3_RASTER_HEIGHT_GRID d3_RasterHeightGrid
#else
typedef struct D3_SCAN_STORAGE {
	int d3_RasterHeightParam;
	int d3_RasterHeightGrid;
} D3_SCAN_STORAGE;
typedef char check_d3_scan_Storage_size[sizeof(D3_SCAN_STORAGE) == 8 ? 1 : -1];
typedef char
	check_d3_scan_Storage_d3_RasterHeightParam_off[offsetof(D3_SCAN_STORAGE, d3_RasterHeightParam) == 0 ? 1 : -1];
typedef char
	check_d3_scan_Storage_d3_RasterHeightGrid_off[offsetof(D3_SCAN_STORAGE, d3_RasterHeightGrid) == 4 ? 1 : -1];
extern D3_SCAN_STORAGE d3_scan_Storage;
#define D3_RASTER_HEIGHT_PARAM d3_scan_Storage.d3_RasterHeightParam
#define D3_RASTER_HEIGHT_GRID d3_scan_Storage.d3_RasterHeightGrid
#endif

typedef struct D3_PARTICLE_STORAGE {
	char d3_SceneRenderListTailSentinel[796];
	void* tp_d3_RenderVertexBuffer;
} D3_PARTICLE_STORAGE;
typedef char check_d3_particle_Storage_size[sizeof(D3_PARTICLE_STORAGE) == 800 ? 1 : -1];
typedef char check_d3_particle_Storage_d3_SceneRenderListTailSentinel_off
	[offsetof(D3_PARTICLE_STORAGE, d3_SceneRenderListTailSentinel) == 0 ? 1 : -1];
typedef char check_d3_particle_Storage_tp_d3_RenderVertexBuffer_off
	[offsetof(D3_PARTICLE_STORAGE, tp_d3_RenderVertexBuffer) == 796 ? 1 : -1];
extern D3_PARTICLE_STORAGE d3_particle_Storage;

typedef struct D3_MIRROR_REFLECTION_STORAGE {
	float d3_ReflectionNormalMatrix[16];
	float d3_ReflectionMatrix[16];
} D3_MIRROR_REFLECTION_STORAGE;
typedef char check_d3_mirror_reflection_Storage_size[sizeof(D3_MIRROR_REFLECTION_STORAGE) == 128 ? 1 : -1];
typedef char check_d3_mirror_reflection_Storage_d3_ReflectionNormalMatrix_off
	[offsetof(D3_MIRROR_REFLECTION_STORAGE, d3_ReflectionNormalMatrix) == 0 ? 1 : -1];
typedef char check_d3_mirror_reflection_Storage_d3_ReflectionMatrix_off
	[offsetof(D3_MIRROR_REFLECTION_STORAGE, d3_ReflectionMatrix) == 64 ? 1 : -1];
extern D3_MIRROR_REFLECTION_STORAGE d3_mirror_reflection_Storage;

typedef struct D3_INTERFACE_GLOBALS {
	unsigned char d3_ActiveFogPalette[72];
	int d3_DebugLightAxisMode;
} D3_INTERFACE_GLOBALS;
typedef char check_d3_interface_Globals_size[sizeof(D3_INTERFACE_GLOBALS) == 76 ? 1 : -1];
typedef char check_d3_interface_Globals_d3_ActiveFogPalette_off
	[offsetof(D3_INTERFACE_GLOBALS, d3_ActiveFogPalette) == 0 ? 1 : -1];
typedef char check_d3_interface_Globals_d3_DebugLightAxisMode_off
	[offsetof(D3_INTERFACE_GLOBALS, d3_DebugLightAxisMode) == 72 ? 1 : -1];
extern D3_INTERFACE_GLOBALS d3_interface_Globals;

#if defined(REBREW_GOLDDETL)
typedef struct D3_FLOOR_GLOBALS {
	float d3_FloorCellAxisYX[3];
	unsigned char reserved_c[4];
	float d3_FloorCellAxisZ[3];
	unsigned char reserved_1c[4];
	float d3_FloorCellOriginX[3];
	unsigned char reserved_2c[4];
	float d3_FloorCellAxisXX[3];
	unsigned char reserved_3c[4];
} D3_FLOOR_GLOBALS;
typedef char check_d3_floor_Globals_size[sizeof(D3_FLOOR_GLOBALS) == 64 ? 1 : -1];
typedef char
	check_d3_floor_Globals_d3_FloorCellAxisYX_off[offsetof(D3_FLOOR_GLOBALS, d3_FloorCellAxisYX) == 0 ? 1 : -1];
typedef char check_d3_floor_Globals_d3_FloorCellAxisZ_off[offsetof(D3_FLOOR_GLOBALS, d3_FloorCellAxisZ) == 16 ? 1 : -1];
typedef char
	check_d3_floor_Globals_d3_FloorCellOriginX_off[offsetof(D3_FLOOR_GLOBALS, d3_FloorCellOriginX) == 32 ? 1 : -1];
typedef char
	check_d3_floor_Globals_d3_FloorCellAxisXX_off[offsetof(D3_FLOOR_GLOBALS, d3_FloorCellAxisXX) == 48 ? 1 : -1];
extern D3_FLOOR_GLOBALS d3_floor_Globals;
#else
typedef struct D3_FLOOR_GLOBALS {
	float d3_FloorCellAxisZ[3];
	unsigned char reserved_c[20];
	float d3_FloorCellOriginX;
	unsigned char reserved_24[12];
	float d3_FloorCellAxisXX;
	unsigned char reserved_34[12];
} D3_FLOOR_GLOBALS;
typedef char check_d3_floor_Globals_size[sizeof(D3_FLOOR_GLOBALS) == 64 ? 1 : -1];
typedef char check_d3_floor_Globals_d3_FloorCellAxisZ_off[offsetof(D3_FLOOR_GLOBALS, d3_FloorCellAxisZ) == 0 ? 1 : -1];
typedef char
	check_d3_floor_Globals_d3_FloorCellOriginX_off[offsetof(D3_FLOOR_GLOBALS, d3_FloorCellOriginX) == 32 ? 1 : -1];
typedef char
	check_d3_floor_Globals_d3_FloorCellAxisXX_off[offsetof(D3_FLOOR_GLOBALS, d3_FloorCellAxisXX) == 48 ? 1 : -1];
extern D3_FLOOR_GLOBALS d3_floor_Globals;
#endif

typedef struct D3_ROOTDATA {
#if defined(REBREW_GOLD)
	char d3_SceneRootSentinel[560];
	int d3_ViewportRect[4];
#else
	char d3_AnimListEndSentinel[360];
	unsigned char reserved_168[24];
	char d3_SceneRootSentinel[552];
	unsigned char reserved_3a8[8];
	int d3_ViewportRect[4];
#endif
} D3_ROOTDATA;
#if defined(REBREW_GOLD)
typedef char check_d3_RootData_size[sizeof(D3_ROOTDATA) == 576 ? 1 : -1];
typedef char check_d3_RootData_d3_SceneRootSentinel_off[offsetof(D3_ROOTDATA, d3_SceneRootSentinel) == 0 ? 1 : -1];
typedef char check_d3_RootData_d3_ViewportRect_off[offsetof(D3_ROOTDATA, d3_ViewportRect) == 560 ? 1 : -1];
#else
typedef char check_d3_RootData_size[sizeof(D3_ROOTDATA) == 960 ? 1 : -1];
typedef char check_d3_RootData_d3_AnimListEndSentinel_off[offsetof(D3_ROOTDATA, d3_AnimListEndSentinel) == 0 ? 1 : -1];
typedef char check_d3_RootData_d3_SceneRootSentinel_off[offsetof(D3_ROOTDATA, d3_SceneRootSentinel) == 384 ? 1 : -1];
typedef char check_d3_RootData_d3_ViewportRect_off[offsetof(D3_ROOTDATA, d3_ViewportRect) == 944 ? 1 : -1];
#endif
extern D3_ROOTDATA d3_RootData;

typedef struct D3_SCANHEADSTORAGE {
	int d3_RasterRowOffset;
	float d3_ProjectionScaleY;
	float d3_FogInvRange;
	unsigned char reserved_c[20];
	float d3_FrustumCornerRays[20];
	int d3_RasterVertexZ[3];
	float d3_SceneFogStart;
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
	unsigned char reserved_80[1024];
#endif
} D3_SCANHEADSTORAGE;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
typedef char check_d3_ScanHeadStorage_size[sizeof(D3_SCANHEADSTORAGE) == 128 ? 1 : -1];
#else
typedef char check_d3_ScanHeadStorage_size[sizeof(D3_SCANHEADSTORAGE) == 1152 ? 1 : -1];
#endif
typedef char
	check_d3_ScanHeadStorage_d3_RasterRowOffset_off[offsetof(D3_SCANHEADSTORAGE, d3_RasterRowOffset) == 0 ? 1 : -1];
typedef char
	check_d3_ScanHeadStorage_d3_ProjectionScaleY_off[offsetof(D3_SCANHEADSTORAGE, d3_ProjectionScaleY) == 4 ? 1 : -1];
typedef char check_d3_ScanHeadStorage_d3_FogInvRange_off[offsetof(D3_SCANHEADSTORAGE, d3_FogInvRange) == 8 ? 1 : -1];
typedef char check_d3_ScanHeadStorage_d3_FrustumCornerRays_off
	[offsetof(D3_SCANHEADSTORAGE, d3_FrustumCornerRays) == 32 ? 1 : -1];
typedef char
	check_d3_ScanHeadStorage_d3_RasterVertexZ_off[offsetof(D3_SCANHEADSTORAGE, d3_RasterVertexZ) == 112 ? 1 : -1];
typedef char
	check_d3_ScanHeadStorage_d3_SceneFogStart_off[offsetof(D3_SCANHEADSTORAGE, d3_SceneFogStart) == 124 ? 1 : -1];
extern D3_SCANHEADSTORAGE d3_ScanHeadStorage;

#if defined(REBREW_GOLD)
extern float d3_InvViewportZFar;
extern float d3_FogEnd;
extern int d3_RasterLeftXStep;
extern int d3_RasterLeftZ;
extern float d3_ViewportScreenHeight;
extern float d3_ViewportScreenWidth;
extern int d3_RasterRightXStep;
extern float d3_FogStart;
extern float d3_FrustumHalfFovX;
extern char d3_ModelListSentinel[516];
extern float d3_FrustumHalfFovY;
extern int d3_DefaultEffectMaterial[26];
extern char d3_ModelListTailSentinel[516];
extern void* g_633448;
#define D3_INV_VIEWPORT_ZFAR d3_InvViewportZFar
#define D3_FOG_END d3_FogEnd
#define D3_RASTER_LEFT_X_STEP d3_RasterLeftXStep
#define D3_RASTER_LEFT_Z d3_RasterLeftZ
#define D3_VIEWPORT_SCREEN_HEIGHT d3_ViewportScreenHeight
#define D3_VIEWPORT_SCREEN_WIDTH d3_ViewportScreenWidth
#define D3_RASTER_RIGHT_X_STEP d3_RasterRightXStep
#define D3_FOG_START d3_FogStart
#define D3_FRUSTUM_HALF_FOV_X d3_FrustumHalfFovX
#define D3_MODEL_LIST_SENTINEL d3_ModelListSentinel
#define D3_MODEL_LIST_END_SENTINEL (d3_ModelListTailSentinel + 4)
#define D3_FRUSTUM_HALF_FOV_Y d3_FrustumHalfFovY
#define D3_DEFAULT_EFFECT_MATERIAL (d3_DefaultEffectMaterial[0])
#define D3_FRAME_VERTEX_COUNT (*(int*) &g_633448)
#else
typedef struct D3_MODELLISTTABLES {
	int d3_CurrentSceneStat;
	int d3_FrameVertexCount;
	int d3_RenderedFaceCount;
	int d3_RasterLeftZStep;
	float d3_InvViewportZFar;
	float d3_FogEnd;
	float d3_ViewportAspectRatio;
	int d3_RasterLeftXStep;
	int d3_RasterLeftZ;
	float d3_ViewportScreenHeight;
	float d3_ViewportScreenWidth;
	int d3_RasterRightXStep;
	unsigned char reserved_30[16];
	char d3_ModelListEndSentinel[676];
	float d3_FogStart;
	float d3_FrustumHalfFovX;
	unsigned char reserved_2ec[20];
	char d3_ModelListSentinel[676];
	float d3_FrustumHalfFovY;
	unsigned char reserved_5a8[24];
	int d3_DefaultEffectMaterial;
	unsigned char reserved_5c4[100];
	void* d3_PlanarReflectionTarget;
	unsigned char reserved_62c[4];
} D3_MODELLISTTABLES;
typedef char check_d3_ModelListTables_size[sizeof(D3_MODELLISTTABLES) == 1584 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_CurrentSceneStat_off[offsetof(D3_MODELLISTTABLES, d3_CurrentSceneStat) == 0 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_FrameVertexCount_off[offsetof(D3_MODELLISTTABLES, d3_FrameVertexCount) == 4 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_RenderedFaceCount_off[offsetof(D3_MODELLISTTABLES, d3_RenderedFaceCount) == 8 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_RasterLeftZStep_off[offsetof(D3_MODELLISTTABLES, d3_RasterLeftZStep) == 12 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_InvViewportZFar_off[offsetof(D3_MODELLISTTABLES, d3_InvViewportZFar) == 16 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_FogEnd_off[offsetof(D3_MODELLISTTABLES, d3_FogEnd) == 20 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_ViewportAspectRatio_off
	[offsetof(D3_MODELLISTTABLES, d3_ViewportAspectRatio) == 24 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_RasterLeftXStep_off[offsetof(D3_MODELLISTTABLES, d3_RasterLeftXStep) == 28 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_RasterLeftZ_off[offsetof(D3_MODELLISTTABLES, d3_RasterLeftZ) == 32 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_ViewportScreenHeight_off
	[offsetof(D3_MODELLISTTABLES, d3_ViewportScreenHeight) == 36 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_ViewportScreenWidth_off
	[offsetof(D3_MODELLISTTABLES, d3_ViewportScreenWidth) == 40 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_RasterRightXStep_off[offsetof(D3_MODELLISTTABLES, d3_RasterRightXStep) == 44 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_ModelListEndSentinel_off
	[offsetof(D3_MODELLISTTABLES, d3_ModelListEndSentinel) == 64 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_FogStart_off[offsetof(D3_MODELLISTTABLES, d3_FogStart) == 740 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_FrustumHalfFovX_off[offsetof(D3_MODELLISTTABLES, d3_FrustumHalfFovX) == 744 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_ModelListSentinel_off
	[offsetof(D3_MODELLISTTABLES, d3_ModelListSentinel) == 768 ? 1 : -1];
typedef char
	check_d3_ModelListTables_d3_FrustumHalfFovY_off[offsetof(D3_MODELLISTTABLES, d3_FrustumHalfFovY) == 1444 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_DefaultEffectMaterial_off
	[offsetof(D3_MODELLISTTABLES, d3_DefaultEffectMaterial) == 1472 ? 1 : -1];
typedef char check_d3_ModelListTables_d3_PlanarReflectionTarget_off
	[offsetof(D3_MODELLISTTABLES, d3_PlanarReflectionTarget) == 1576 ? 1 : -1];
extern D3_MODELLISTTABLES d3_ModelListTables;
#define D3_INV_VIEWPORT_ZFAR d3_ModelListTables.d3_InvViewportZFar
#define D3_FOG_END d3_ModelListTables.d3_FogEnd
#define D3_RASTER_LEFT_X_STEP d3_ModelListTables.d3_RasterLeftXStep
#define D3_RASTER_LEFT_Z d3_ModelListTables.d3_RasterLeftZ
#define D3_VIEWPORT_SCREEN_HEIGHT d3_ModelListTables.d3_ViewportScreenHeight
#define D3_VIEWPORT_SCREEN_WIDTH d3_ModelListTables.d3_ViewportScreenWidth
#define D3_RASTER_RIGHT_X_STEP d3_ModelListTables.d3_RasterRightXStep
#define D3_FOG_START d3_ModelListTables.d3_FogStart
#define D3_FRUSTUM_HALF_FOV_X d3_ModelListTables.d3_FrustumHalfFovX
#define D3_MODEL_LIST_SENTINEL d3_ModelListTables.d3_ModelListSentinel
#define D3_MODEL_LIST_END_SENTINEL d3_ModelListTables.d3_ModelListEndSentinel
#define D3_FRUSTUM_HALF_FOV_Y d3_ModelListTables.d3_FrustumHalfFovY
#define D3_DEFAULT_EFFECT_MATERIAL d3_ModelListTables.d3_DefaultEffectMaterial
#define D3_FRAME_VERTEX_COUNT d3_ModelListTables.d3_FrameVertexCount
#endif

extern int d3_ScanVertexX[3];
typedef char check_d3_ScanVertexX_size[sizeof(d3_ScanVertexX) == 12 ? 1 : -1];

extern int d3_ScanVertexY[3];
typedef char check_d3_ScanVertexY_size[sizeof(d3_ScanVertexY) == 12 ? 1 : -1];

#if defined(REBREW_GOLD)
typedef struct D3_FRAMEDEPTHBUFFERS {
	unsigned char d3_SceneObjectHeadSentinel[552];
	float d3_ViewportY;
	unsigned char reserved_22c[4];
	float d3_FogStartSquared;
	int d3_RasterLeftX;
	float d3_FrameMaxDepth;
	int d3_RasterRightX;
	float d3_SceneFogEnd;
	float d3_FrameMinDepth;
	float d3_ProjectionDist;
} D3_FRAMEDEPTHBUFFERS;
typedef char check_d3_FrameDepthBuffers_size[sizeof(D3_FRAMEDEPTHBUFFERS) == 588 ? 1 : -1];
typedef char check_d3_FrameDepthBuffers_d3_SceneObjectHeadSentinel_off
	[offsetof(D3_FRAMEDEPTHBUFFERS, d3_SceneObjectHeadSentinel) == 0 ? 1 : -1];
typedef char check_d3_FrameDepthBuffers_d3_ViewportY_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_ViewportY) == 552 ? 1 : -1];
typedef char check_d3_FrameDepthBuffers_d3_FogStartSquared_off
	[offsetof(D3_FRAMEDEPTHBUFFERS, d3_FogStartSquared) == 560 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_RasterLeftX_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_RasterLeftX) == 564 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_FrameMaxDepth_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_FrameMaxDepth) == 568 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_RasterRightX_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_RasterRightX) == 572 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_SceneFogEnd_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_SceneFogEnd) == 576 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_FrameMinDepth_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_FrameMinDepth) == 580 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_ProjectionDist_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_ProjectionDist) == 584 ? 1 : -1];
#else
typedef struct D3_FRAMEDEPTHBUFFERS {
	unsigned char d3_SceneObjectHeadSentinel[552];
	float d3_ViewportY;
	float d3_FogStartSquared;
	int d3_RasterLeftX;
	float d3_FrameMaxDepth;
	int d3_RasterRightX;
	float d3_SceneFogEnd;
	float d3_FrameMinDepth;
	float d3_ProjectionDist;
	int d3_FrameFaceCount;
	unsigned char reserved_24c[20];
} D3_FRAMEDEPTHBUFFERS;
typedef char check_d3_FrameDepthBuffers_size[sizeof(D3_FRAMEDEPTHBUFFERS) == 608 ? 1 : -1];
typedef char check_d3_FrameDepthBuffers_d3_SceneObjectHeadSentinel_off
	[offsetof(D3_FRAMEDEPTHBUFFERS, d3_SceneObjectHeadSentinel) == 0 ? 1 : -1];
typedef char check_d3_FrameDepthBuffers_d3_ViewportY_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_ViewportY) == 552 ? 1 : -1];
typedef char check_d3_FrameDepthBuffers_d3_FogStartSquared_off
	[offsetof(D3_FRAMEDEPTHBUFFERS, d3_FogStartSquared) == 556 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_RasterLeftX_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_RasterLeftX) == 560 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_FrameMaxDepth_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_FrameMaxDepth) == 564 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_RasterRightX_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_RasterRightX) == 568 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_SceneFogEnd_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_SceneFogEnd) == 572 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_FrameMinDepth_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_FrameMinDepth) == 576 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_ProjectionDist_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_ProjectionDist) == 580 ? 1 : -1];
typedef char
	check_d3_FrameDepthBuffers_d3_FrameFaceCount_off[offsetof(D3_FRAMEDEPTHBUFFERS, d3_FrameFaceCount) == 584 ? 1 : -1];
#endif
extern D3_FRAMEDEPTHBUFFERS d3_FrameDepthBuffers;

#if defined(REBREW_GOLD)
typedef struct D3_SCENECTXDATA {
	char d3_Universes[63488];
	unsigned char reserved_f800[8];
	float d3_ViewportX;
	unsigned char reserved_f80c[8];
	float d3_ViewportZNear;
	int d3_RasterSpanZStep;
	float d3_FogCutoffZ;
	unsigned char reserved_f820[4];
	float d3_ViewportHeightF;
	float d3_ViewportWidthF;
	unsigned char reserved_f82c[20];
	unsigned char d3_InitConfig[88];
	unsigned char reserved_f898[8];
	char d3_AnimListSentinel[356];
	unsigned char reserved_fa04[20];
	float d3_ViewportHalfHeight;
	float d3_ViewportHalfFovY;
	unsigned char reserved_fa20[56];
	float d3_ViewportHalfWidth;
	float d3_ViewportCenterX;
	float d3_ViewportHalfFovX;
} D3_SCENECTXDATA;
typedef char check_d3_SceneCtxData_size[sizeof(D3_SCENECTXDATA) == 64100 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_Universes_off[offsetof(D3_SCENECTXDATA, d3_Universes) == 0 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_ViewportX_off[offsetof(D3_SCENECTXDATA, d3_ViewportX) == 63496 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_ViewportZNear_off[offsetof(D3_SCENECTXDATA, d3_ViewportZNear) == 63508 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_RasterSpanZStep_off[offsetof(D3_SCENECTXDATA, d3_RasterSpanZStep) == 63512 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_FogCutoffZ_off[offsetof(D3_SCENECTXDATA, d3_FogCutoffZ) == 63516 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHeightF_off[offsetof(D3_SCENECTXDATA, d3_ViewportHeightF) == 63524 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportWidthF_off[offsetof(D3_SCENECTXDATA, d3_ViewportWidthF) == 63528 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_InitConfig_off[offsetof(D3_SCENECTXDATA, d3_InitConfig) == 63552 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_AnimListSentinel_off[offsetof(D3_SCENECTXDATA, d3_AnimListSentinel) == 63648 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfHeight_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfHeight) == 64024 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfFovY_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfFovY) == 64028 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfWidth_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfWidth) == 64088 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportCenterX_off[offsetof(D3_SCENECTXDATA, d3_ViewportCenterX) == 64092 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfFovX_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfFovX) == 64096 ? 1 : -1];
#else
typedef struct D3_SCENECTXDATA {
	char d3_Universes[63232];
	int g_10529c0;
	float d3_ViewportX;
	float d3_ViewportZNear;
	int d3_RasterSpanZStep;
	float d3_FogCutoffZ;
	float d3_ViewportHeightF;
	float d3_ViewportWidthF;
	unsigned char reserved_f71c[4];
	unsigned char d3_InitConfig[88];
	unsigned char reserved_f778[8];
	char d3_AnimListSentinel[360];
	unsigned char reserved_f8e8[4];
	int d3_RenderedVertexCount;
	int d3_CurrentSceneAuxStat;
	float d3_ViewportHalfHeight;
	float d3_ViewportHalfFovY;
	float d3_ViewportHalfWidth;
	float d3_ViewportCenterX;
	float d3_ViewportHalfFovX;
} D3_SCENECTXDATA;
typedef char check_d3_SceneCtxData_size[sizeof(D3_SCENECTXDATA) == 63752 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_Universes_off[offsetof(D3_SCENECTXDATA, d3_Universes) == 0 ? 1 : -1];
typedef char check_d3_SceneCtxData_g_10529c0_off[offsetof(D3_SCENECTXDATA, g_10529c0) == 63232 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_ViewportX_off[offsetof(D3_SCENECTXDATA, d3_ViewportX) == 63236 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_ViewportZNear_off[offsetof(D3_SCENECTXDATA, d3_ViewportZNear) == 63240 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_RasterSpanZStep_off[offsetof(D3_SCENECTXDATA, d3_RasterSpanZStep) == 63244 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_FogCutoffZ_off[offsetof(D3_SCENECTXDATA, d3_FogCutoffZ) == 63248 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHeightF_off[offsetof(D3_SCENECTXDATA, d3_ViewportHeightF) == 63252 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportWidthF_off[offsetof(D3_SCENECTXDATA, d3_ViewportWidthF) == 63256 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_InitConfig_off[offsetof(D3_SCENECTXDATA, d3_InitConfig) == 63264 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_AnimListSentinel_off[offsetof(D3_SCENECTXDATA, d3_AnimListSentinel) == 63360 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_RenderedVertexCount_off
	[offsetof(D3_SCENECTXDATA, d3_RenderedVertexCount) == 63724 ? 1 : -1];
typedef char check_d3_SceneCtxData_d3_CurrentSceneAuxStat_off
	[offsetof(D3_SCENECTXDATA, d3_CurrentSceneAuxStat) == 63728 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfHeight_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfHeight) == 63732 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfFovY_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfFovY) == 63736 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfWidth_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfWidth) == 63740 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportCenterX_off[offsetof(D3_SCENECTXDATA, d3_ViewportCenterX) == 63744 ? 1 : -1];
typedef char
	check_d3_SceneCtxData_d3_ViewportHalfFovX_off[offsetof(D3_SCENECTXDATA, d3_ViewportHalfFovX) == 63748 ? 1 : -1];
#endif
extern D3_SCENECTXDATA d3_SceneCtxData;

typedef struct D3_D3D_STORAGE {
	D3_DISPLAY_CONFIG d3_RenderQualityFlags;
	float d3_CachedMaterialAlpha;
} D3_D3D_STORAGE;
typedef char check_d3_d3d_Storage_size[sizeof(D3_D3D_STORAGE) == 12 ? 1 : -1];
typedef char
	check_d3_d3d_Storage_d3_RenderQualityFlags_off[offsetof(D3_D3D_STORAGE, d3_RenderQualityFlags) == 0 ? 1 : -1];
typedef char
	check_d3_d3d_Storage_d3_CachedMaterialAlpha_off[offsetof(D3_D3D_STORAGE, d3_CachedMaterialAlpha) == 8 ? 1 : -1];
extern D3_D3D_STORAGE d3_d3d_Storage;

#pragma pack(push, 1)
typedef struct D3_D3D_GLOBALS {
	float d3_ProjectionMatrix[16];
	char d3_CachedMaterialFlags;
} D3_D3D_GLOBALS;
#pragma pack(pop)
typedef char check_d3_d3d_Globals_size[sizeof(D3_D3D_GLOBALS) == 65 ? 1 : -1];
typedef char check_d3_d3d_Globals_d3_ProjectionMatrix_off[offsetof(D3_D3D_GLOBALS, d3_ProjectionMatrix) == 0 ? 1 : -1];
typedef char
	check_d3_d3d_Globals_d3_CachedMaterialFlags_off[offsetof(D3_D3D_GLOBALS, d3_CachedMaterialFlags) == 64 ? 1 : -1];
extern D3_D3D_GLOBALS d3_d3d_Globals;

typedef struct D8_VESA_STORAGE {
	unsigned long d3_LastReleaseRefCount;
	int d3d_DeviceType;
} D8_VESA_STORAGE;
typedef char check_d8_vesa_Storage_size[sizeof(D8_VESA_STORAGE) == 8 ? 1 : -1];
typedef char
	check_d8_vesa_Storage_d3_LastReleaseRefCount_off[offsetof(D8_VESA_STORAGE, d3_LastReleaseRefCount) == 0 ? 1 : -1];
typedef char check_d8_vesa_Storage_d3d_DeviceType_off[offsetof(D8_VESA_STORAGE, d3d_DeviceType) == 4 ? 1 : -1];
extern D8_VESA_STORAGE d8_vesa_Storage;

#if defined(REBREW_GOLD)
typedef struct D3D_ZBUFFER_STATE {
	D3D_TEX_FORMATS used;
	D3D_RENDER_OPTIONS applied;
} D3D_ZBUFFER_STATE;
typedef char check_d3d_UsedZBufferFormat_size[sizeof(D3D_ZBUFFER_STATE) == 92 ? 1 : -1];
typedef char check_d3d_UsedZBufferFormat_used_off[offsetof(D3D_ZBUFFER_STATE, used) == 0 ? 1 : -1];
typedef char check_d3d_UsedZBufferFormat_applied_off[offsetof(D3D_ZBUFFER_STATE, applied) == 80 ? 1 : -1];
extern D3D_ZBUFFER_STATE d3d_UsedZBufferFormat;
extern int d3_ScreenHeight;
extern int d3_ScreenWidth;
#define D3_SCREEN_WIDTH d3_ScreenWidth
#define D3_SCREEN_HEIGHT d3_ScreenHeight
#else
typedef struct D8_VESA_GLOBALS {
	char d3d_PresentParams[52];
	unsigned char reserved_34[12];
	int d3_ScreenWidth;
	int d3_ScreenHeight;
	unsigned char reserved_48[4];
	int d3_RenderPixelFormat;
	unsigned char reserved_50[16];
} D8_VESA_GLOBALS;
typedef char check_d8_vesa_Globals_size[sizeof(D8_VESA_GLOBALS) == 96 ? 1 : -1];
typedef char check_d8_vesa_Globals_d3d_PresentParams_off[offsetof(D8_VESA_GLOBALS, d3d_PresentParams) == 0 ? 1 : -1];
typedef char check_d8_vesa_Globals_d3_ScreenWidth_off[offsetof(D8_VESA_GLOBALS, d3_ScreenWidth) == 64 ? 1 : -1];
typedef char check_d8_vesa_Globals_d3_ScreenHeight_off[offsetof(D8_VESA_GLOBALS, d3_ScreenHeight) == 68 ? 1 : -1];
typedef char
	check_d8_vesa_Globals_d3_RenderPixelFormat_off[offsetof(D8_VESA_GLOBALS, d3_RenderPixelFormat) == 76 ? 1 : -1];
extern D8_VESA_GLOBALS d8_vesa_Globals;
#define D3_SCREEN_WIDTH d8_vesa_Globals.d3_ScreenWidth
#define D3_SCREEN_HEIGHT d8_vesa_Globals.d3_ScreenHeight
#endif

#endif /* SRC_DEVELOP_UNITS_D3_D3_STORAGE_H */
