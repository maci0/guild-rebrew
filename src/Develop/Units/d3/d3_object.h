/* Proposed scene-slot declarations. Targets: GOLDTL and GOLD (same layout;
 * native table addresses differ). Replaces local Slot, Slot445f50,
 * d3_SaveSceneFile (GOLDTL 0x00446cd0) camera view and s_1041d80 views after their uses are reconciled.
 * Existing byte-array declaration is opt-in pending global binding review.
 * Resolved: removed transitive client_types.h include; local vector type keeps
 * x/y/z members; existing a/b/pal and f4/f8 member spellings are retained;
 * opt-in extern avoids conflict with the legacy Slot445f50 declaration. */
#ifndef D3_OBJECT_H
#define D3_OBJECT_H

#include "d3_d3d.h"

/* Compatible in layout with VECTOR3; convert explicitly at API boundaries. */
typedef struct D3_SCENE_VECTOR3 {
	float x; /* 0x00 */
	float y; /* 0x04 */
	float z; /* 0x08 */
} D3_SCENE_VECTOR3;
/* // SIZE 0x0c */

/* Inferred scene palette entry names; color is also accessed as bytes. */
typedef struct D3_SCENE_PALETTE_ENTRY {
	int color; /* 0x00: color word */
	float f4;  /* 0x04: interpolated scalar */
	float f8;  /* 0x08: interpolated scalar */
} D3_SCENE_PALETTE_ENTRY;
/* // SIZE 0x0c */

typedef struct D3_SCENE_SLOT {
	D3_SCENE_VECTOR3 a;            /* 0x00: first scene vector */
	D3_SCENE_VECTOR3 b;            /* 0x0c: second scene vector */
	D3_SCENE_PALETTE_ENTRY pal[6]; /* 0x18..0x5f */
} D3_SCENE_SLOT;
/* // SIZE 0x60 */

/* Enable only in converted TUs after removing incompatible local externs. */
#ifdef D3_SCENE_DECLARE_BYTE_VIEW
extern char d3_CurrentLightingPreset[];
#endif

/* Inferred names. Native extents are proven; unknown regions retain their bytes. */
typedef struct D3_DRAW_PART {
#ifdef REBREW_GOLD
	char unbekannt_000[0x10];
	char* name;
	char unbekannt_014[0x198 - 0x14];
#else
	char unbekannt_000[0x318];
	char* name;
	char unbekannt_31c[0x4a4 - 0x31c];
#endif
} D3_DRAW_PART;

/* Inferred auxiliary record view; native constructors establish four strides. */
typedef struct D3_OBJECT_AUX_SLOT {
	int unbekannt_000;
#ifndef REBREW_GOLD
	int unbekannt_004;
#endif
	struct D3_OBJECT* objekt;
	void* unbekannt_nach_objekt;
	char unbekannt_nach_zeiger[0x0c];
	int unbekannt_a;
	int unbekannt_b;
	int unbekannt_c;
#ifdef REBREW_GOLD
	char unbekannt_ende[0x80 - 0x24];
#else
	char unbekannt_ende[0x9c - 0x28];
#endif
} D3_OBJECT_AUX_SLOT;

typedef struct D3_OBJECT_DRAW_DATA {
	char unbekannt_000[0xf4];
	D3_DRAW_PART teile[4];
	D3_OBJECT_AUX_SLOT zusatz[4];
#ifdef REBREW_GOLD
	char unbekannt_954[0x96c - 0x954];
#else
	char unbekannt_15f4[0x163c - 0x15f4];
#endif
	unsigned char teile_anzahl;
	unsigned char flags;
	char unbekannt_ende[2];
} D3_OBJECT_DRAW_DATA;

typedef struct D3_OBJECT {
	char name[0x40];
	char unbekannt_040[0x1cc - 0x40];
	void* kontext;
	char unbekannt_1d0[0x1ec - 0x1d0];
	D3_OBJECT_DRAW_DATA* zeichendaten;
#ifndef REBREW_GOLD
	void* unbekannt_1f0;
#endif
	struct D3_OBJECT* naechstes;
	struct D3_OBJECT* voriges;
	struct D3_OBJECT* eltern;
	struct D3_OBJECT* kinder;
	char unbekannt_nach_kinder[0x10];
	unsigned char flags0;
#ifdef REBREW_GOLD
	unsigned char rest : 2;
#endif
	unsigned char zusatz_flag : 1;
	unsigned char darstellungsflag : 1;
#ifdef REBREW_GOLD
	unsigned char rest2 : 4;
#else
	unsigned char rest2 : 6;
#endif
	unsigned char flags2;
	unsigned char flags3;
#ifdef REBREW_GOLD
	int unbekannt_214;
#endif
	int art;
	int art_kopie;
	int scene_kind;
	int pick_mask;
} D3_OBJECT;

void d3_UnlinkObject(D3_OBJECT* object);
void d3_RemoveObjectFromList(D3_OBJECT* object);
char d3_DestroyObject(D3_OBJECT* object);
void d3_CleanupObjectDrawData(D3_OBJECT* object);
void d3_CleanupObjectAuxSlots(D3_OBJECT* object);

#ifdef REBREW_GOLD
void d3_BlendObjectMorphVertices(char* object, char* mesh, float* matrix);
/* Declaration views of the list sentinel and its pointer field at +0x1f4.
 * The sentinel's complete extent and storage owner remain unknown. */
/* ADDRESS: GOLD 0x00fc28f4 */
extern char* d3_SceneRootSentinelTail;
void d3_RegisterSceneObject(char* object);
#endif

#ifndef REBREW_SERVER
int FindTableEntryIndex(int value, int* p);
int PreloadAnim(char*** arg1, char** arg2);
void cut_CleanupCombatScene(int dlg);
char d3_CollectConquerNode(int node);
char d3_DisposeSceneContext(int idx);
char d3_InterpolateObjectKeyframe(char* interpObj, unsigned int keyIndex, float keyFraction);
unsigned char d3_PickObjectSurfaceUV(float x, float y, int obj, int index, float* outx, float* outy);
short d3_ReleaseBackBuffer(void);
char d3_ResetGraphicsDevice(void);
void d3_SelectShadowTextureFormat(
	unsigned int minSize,
	unsigned int maxSize,
	int unused2,
	int unused3,
	char formatFlag,
	char tryAdditionalModes,
	int shadowDepth
);
void d3_SetObjectBasePath(int path);
char d3_SetSubObjectVisibleCallback(char* o, char on);
unsigned char d3_StepParticleEmitter(void* emitterArg, unsigned int tick);
int d3_UpdateCameraFromMouse(void);
int d3_UpdateRockDebrisParticles(char* obj, int now);
char d3sm_FindNearestValidCell(int grid, int startCol, int startRow, int* outCol, int* outRow);
char d3_AccumulateObjectMemorySize(int object, int* state);
char d3_CollectEnemyWareNode(char* node, char* entity);
void d3_CopyOctreePalette(char* out_palette);
int d3_GetSceneMemorySize(int mask, int flags, char keep);
void d3_ReadAnimFramePose(int unused, char* obj, int idx, int* a, int* b);
#endif

#ifndef REBREW_SERVER
void d3_DispatchBinaryChunks(void* stream, int* table, int kind, void* extra);
void d3_ResetMorphExt(char* a, int v);
char d3_SetObjectColorBytes(char* object, char* rgb);
char d3_SetTextureFormatAndReload(char* a, int v);
#endif

#ifndef REBREW_SERVER
void d3_ReparentFackelLights(int x);
char d3_UpdateBloodSprayParticles(char* emitter, int timeNow);
void d3_InitBuildingSceneAnimRates(char* o);
void d3_ReleaseTerrainSurfaces(char* o);
#endif

#ifndef REBREW_SERVER
void d3snd_PlayNamedSceneSound(char* p);
void d3_SaveFloor(void* stream, char* model);
void d3_SetSubtreeColor(char* e, unsigned char r, unsigned char g, unsigned char b);
int d3_AlignObjectToTerrain(char* self, int arg1, int arg2);
char d3_BindAnimTrackNodes(char* obj);
char d3_FormatModelVariantName(char* baseName, int altName, int mode, char* key, char* val);
void d3_ResetRenderStates(unsigned char* flags);
int d3_ResolveSceneObjectProtoId(char* obj);
#if !defined(REBREW_GOLD)
void d3_SetObjectColorRgb(char* p, unsigned char r, unsigned char g, unsigned char b);
#endif
#endif

#ifndef REBREW_SERVER
int d3snd_SelectVoiceCode(unsigned value, int mode);
void d3_ResetMemoryCountFlags(unsigned int flags);
char d3_InterpolateSceneFog(unsigned int slotA, unsigned int slotB, float t);
#endif

#ifndef REBREW_SERVER
struct Ent;
char d3_ReparentObject(struct Ent* e, struct Ent* parent);
int d3_ApplyGammaRamp(void);
void d3_SetScaledMaterial(float scale, float* v, unsigned int color, char tint);
void d3_SetObjectPosition(char* o, int* v);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
void d3snd_StopObjectVoice(char* sound_obj);
#endif

#ifndef REBREW_SERVER
int CompareVector3WithinTolerance(float* a, float* b, float eps);
void InitColorTable(void);
extern int LightingUpdateCount;
void d3_InitSkyLayer(char* textureName);
void ch_SetLowPolyMode(unsigned char mode);
void cut_StartSceneCutscene(char* sceneName);
int cut_UpdateActiveBombs(void);
void d3_AccumulateAnimDelta(char* node, char* an, int t, int key, int flags);
char d3_AccumulateObjectBounds(char* o, float* bb);
void d3_AcquireBackBuffer(void);
int d3_AcquireCachedShadowTexture(int a, char b, unsigned int key, unsigned int stamp, int unused);
int d3_AcquireSlot170(int id);
void d3_AddFLChunk(char* name, char flag);
void d3_AdjustCameraHeight(void);
int d3_AllocOctreeNodes(void);
void d3_AllocRenderVertexBuffer(void);
void d3_AllocShadowTextures(void);
unsigned int d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap);
void d3_AnimateCameraToNode(char* node, int duration);
void d3_AnimateCameraToObject(char* entity);
void d3_AnimateCameraToStoredTransform(void);
void d3_ApplyAnimDelta(char* node, char* anim, int from, int to, int flags);
void d3_ApplyGraphicsOptions(void);
char d3_ApplyLightingVectorsToObject(char* e);
int lb_ExLobbyClientCommand(char* rec, char* out);
void d3_ApplySceneLightingPreset(void);
char d3_ApplyWimpelTextureCallback(char* obj, char* building);
void d3_AssignOctreePalette(int node_idx, int level);
extern const float d3_BasisUpX;
extern const float d3_BasisUpZ;
void d3_BeginSelectionBox(void);
extern int d3_BinaryChunkDepth;
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows);
void d3_BuildEulerRotationMatrix(float* a, float* m);
void d3_BuildFloorBlendWeights(unsigned char* output, unsigned int size);
void d3_BuildFloorGeometry(int* floor);
void d3_BuildFloorTileAtlasCoordinates(float* output);
int d3_BuildOctreeHistogram(unsigned char* pixels, unsigned int count);
extern signed char d3_BuildingCategorySceneIndices[];
extern int* d3_CachedTerrainMap;
int d3_CalcMeshBinarySize(char* mesh, char* obj);
char d3_ComputeObjectBoundingSphere(char* obj, char* cam, float* center, float* radius);
void d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj);
int d3_CalcParticleSphereMass(float a, float b, float* out);
void d3_CalcSpeedRangeFromMass(float x, float y, char* s, float* out);
void d3_CalculateMeshNormals(char* m);
void d3_CalculateTriangleNormal(float* a, float* b, float* c, float* n);
extern int d3_CameraAnimating;
extern float d3_CameraHeightFraction;
extern int d3_CameraHorizontalIndex;
extern float d3_CameraTargetRotZ;
extern int d3_CameraVerticalStep;
float d3_ClampNormalizeFloat(float x);
char d3_ClassifyBuildingSceneObject(char* o);
void d3_ClassifyMeshClipFlags(unsigned char mask, char* vertices, int vertex_count, char* faces, int face_count);
void d3_ClearActionTimers(void);
void d3_ClearAllSceneContexts(void);
void d3_ClearDisplayAdapterList(void);
void d3_ReleaseObjectResources(char* record);
void d3_ClearAuxSlotState(char* object);
void d3_ClearSceneState(void);
void d3_ClearSceneObjectCache(void);
void d3_ClearSceneState(void);
void d3_ClearSelectionBox(void);
void d3_CollectCombatArenaMarkers(void);
void d3_CollectFlaggedObjects(void);
int d3_CollectMatchingSceneObjects(char* name, int* list);
char d3_CollectPrefixSceneObjects(char* e, char* pfx);
void d3_CollectSceneLights(int ctx, unsigned char mask);
int d3_CompareLightWeightDesc(float* lhs, float* rhs);
char d3_ComputeObjectBoundingSphere(char* obj, char* cam, float* center, float* radius);
char d3_ComputeObjectBounds(char* e, float* lo, float* hi);
int d3_ComputeObjectFootprintCorners(
	char* obj,
	float height_limit,
	float* min_x_min_z,
	float* max_x_min_z,
	float* max_x_max_z,
	float* min_x_max_z
);
void d3_ComputeObjectWorldBounds(float* minBounds, float* maxBounds, char* obj);
int d3_ComputeTriangleHeightRange(void* obj, void* a, void* b, void* c, void* d, void* e);
float d3_ComputeYawToTarget(char* obj, float* target);
void d3_ConvertSurfaceFormat(void* destination, void* dstPalette, void* source, void* srcPalette);
int d3_CreateDeviceTexture(
	int edge_length,
	int format,
	int usage,
	void** texture_out,
	unsigned char additional_mip_levels
);
char d3_CreatePennantAtFlagDummy(char* e, char* o);
void d3_CreateRenderVertexBuffers(void);
void d3_CreateSceneCameras(void);
void d3_CreateSceneRain(int count);
int d3_CreateSceneTexture(
	char* name,
	int texSize,
	char mipFlag,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	unsigned int fmtMode,
	unsigned int palPtr,
	char noMipmaps
);
void d3_CreateTextureSurface(char* obj, int b, int c);
char d3_DeinitUniverse(int flags);
void d3_DestroyAllEffects(void);
void d3_FreeMeshObject(char* object);
void d3_DestroyEntityWimpelNodes(char* e);
void d3_DestroyFloor(char* scene);
void d3_DestroySceneRain(void);
void d3_DestroySceneSlotObjects(void);
void d3_FreeSkyDome(char* owner);
void d3_DestroySkyLayer(void);
void d3_DestroySkySystem(void);
void d3_DestroySunRayObject(char* p);
extern unsigned int d3_DisplayAdapterCount;
extern char d3_DisplaySetupAdapterCombo[];
void d3_EndCameraAndUiMode(void);
void d3_EndScenePass(void);
float d3_EvalHermiteSpline(float p0, float p1, float m0, float m1, float t);
void d3_FillFlatTriangleRows(int rows);
void d3_FillWaterRegion(
	unsigned char* regionen,
	int breite,
	int x,
	int y,
	unsigned char alte_region,
	unsigned char neue_region
);
char* d3_FindEventName(int eventId);
int d3_FindFreeSceneContext(void);
char* lb_FindFreePlayerRecord(void);
char* d3_FindCachedModel(const char* name);
char* d3_FindNearestConquerNode(char* e);
int d3_FindNearestPaletteColor(int r, int g, int b);
int d3_FindSceneEventId(const char* name);
char* d3_FindSceneObjectAtScreenPoint(float a, float b, int flags, int mask);
int d3_FindSceneObjectByName(int search_name, int flags);
char* d3_FindSceneObject(char* o, int flags, char* ptr, char* name);
#if defined(REBREW_GOLD)
char* d3_FindTextureVariant(int index, char frame);
#endif
extern unsigned char d3_FloorMipmapEnabled;
extern int d3_FogColor;
char* d3_FormatDisplayMode(int* mode, char* buf);
extern int d3_FoundSceneObject;
extern int d3_FrameFaceCount;
extern int d3_FrameVertexCount;
void d3_FreeEventGfxSlot(int* s);
void d3_FreeOctreeNodes(void);
void main_ReleasePreloadedSampleBanks(void);
extern float d3_GammaBrightness[3];
extern float d3_GammaContrast[3];
extern float d3_GammaExponent[3];
void d3_GenerateEnvironmentTexCoords(char* object, char* mesh);
void d3_GetAnimFrameOffset(char* obj, char* data, int idx, int unused, float* out);
int d3_GetAnimMemorySize(char* a);
int d3_GetAnimSize(char* o);
void* d3_GetDefaultParticleColor(void);
int d3_GetFloorWaterType(int* g, int x, int y);
int d3_GetFormatBpp(int format);
int d3_GetMeshMemorySize(char* a);
float d3_GetModelRadius(int unused, char* node);
int d3_GetObjectVerticalBounds(char* e, float* lo, float* hi);
char* lb_GetPlayerRecord(int sceneId);
int d3_GetScenePresetCount(unsigned int a);
void* lb_GetSessionState(void);
void d3_HandleCameraLevelKey(void);
char d3_HandleDebugCameraHotkeys(void);
void d3_InflateObject(char* object);
void d3_InitFloorTileCache(unsigned int count);
void d3_InitOctreeTables(void);
void d3_InitRenderVertexBuffer(void);
void d3_InitSceneObject(char* o);
void lb_InitLobby(int clientId, int sessionParam);
void d3_InitSnowMipMaps(void);
#if defined(REBREW_GOLD)
void d3_InitTextures(int textures, int hicol, int flags, int mode);
#else
void d3_InitTextures(unsigned int n, int levels);
#endif
void d3_InterpolateByteSpan(unsigned char* buf, int x0, int x1, unsigned char c0, unsigned char c1);
char d3_InterpolateObjectSlotCallback(int obj, float* slotPos);
void d3_InvalidateDeviceResources(void);
void d3_InvalidateFloorChunks(char* obj);
char d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit);
char d3_IsFloorBlockUniform(int* img, int x, int y, int n);
void d3_LerpVec3(float* start, float* end, float t, float* out);
int d3_LoadFloorTextureMipmaps(char* floor, char* name, int slot);
char* d3_LoadObjectAnim(char* path, char* object, char loop);
char d3_LoadSavedDisplayConfig(unsigned int* adapter, int* mode);
int d3_LoadSceneAndTerrain(void* stream);
char* lb_FindPlayerRecord(int id);
int d3_MapWaterRangeIndex(char* a, int x, int id, unsigned char tag);
char d3_MatchObjectByNameAndPos(char* e, char* obj);
char d3_MatchObjectTypeMask(int which, unsigned int flags);
int d3_MatchSceneObjectCallback(char* obj, char** state);
void d3_MatrixToEulerAngles(float* m, float* e);
void d3_MultiplyAffineMatrices(float* a, float* b, float* out);
extern char d3_NegPi[];
void d3_NormalizeVector(float* v);
extern char* d3_ObjectListHead;
extern unsigned char d3_OctreePalette[3][0x100];
unsigned int d2_PackColorForPixelFormat(unsigned int r, unsigned int g, unsigned int b);
int d3_PanCameraFromInput(void);
char d3_ParseDisplayMode(char* str, int* mode);
int d3_PerturbParticleVelocity(float* p, float spread, float* dir, float lift, float* up, float scale);
char d3_PickClosestObjectCallback(char* e, char* ctx);
char* d3_PickRandomSceneObjectByName(char* name);
void d3_PlaceBuildingProxyBoxes(char* name);
#if !defined(REBREW_GOLD)
void d3_PrecacheAllSceneTextures(int flag);
#endif
void d3_PrecacheTexture(void* texture);
void d3_PreloadLowPolyAnims(char* obj, int n, ...);
void d3_PresentFrame(void);
void d3_ProjectNodeShadows(char* node);
extern float d3_ProjectionDist;
extern float d3_ProjectionScaleY;
void d3_PruneEventGfxSlots(void);
extern void* d3_RainVertexBuffer;
extern int d3_RasterHeightParam;
extern int d3_RasterLeftX;
extern int d3_RasterLeftZ;
void d3_RasterizeFlatHeightSpan(int z, int dz, int mode, int w, unsigned char* dst);
void d3_RasterizeTriangleSpans(int count, int stride, unsigned char flags, int unused, int startY);
void d3_RebuildSceneQuadtreeAndLighting(void);
void d3_RebuildWorldScene(void);
#if !defined(REBREW_GOLD)
void d3_ReadMeshTimeIndex(void* stream, char* out);
void d3_SkipMatDword(void* stream);
#endif
void d3_ReduceOctreeColors(unsigned int limit);
void d3_RefreshBuildingPennants(void);
void d3_ReleaseAllRenderTextures(void);
void d3_ReleaseAllShadowTextures(void);
void d3_ReleaseAnim(char* a, char force);
void d3_ReleaseGraphicsInterfaces(void);
void d3_ReleaseLightSlot(int id);
void d3_ReleaseMeshSlotTextures(char* s);
void d3_ReleaseRenderVertexBuffer(void);
void d3_ReleaseRenderVertexBuffers(void);
void d3_ReleaseSceneSlotById(int k);
int d3_ReleaseSlot170(int id);
#if !defined(REBREW_GOLD)
void d3_ReleaseTexture(int obj);
#endif
void d3_ReleaseTextureInterface(char* p);
void d3_ReleaseUnusedSceneObjects(void);
void d3_ReleaseVertexBufferPtr(void);
char d3_ReloadTexture(char* a);
void d3_RemoveObjectAnimation(char* o, char* name);
extern void* d3_RenderNodePool;
extern int d3_RenderedFaceCount;
extern int d3_RenderedVertexCount;
void d3_ResetActionTimers(void);
void d3_ResetFloorTileCache(void);
void d3_ResetSceneAuxSlots(void);
void d3_ResetWorldSceneState(void);
int d3_RestoreDeviceResources(void);
void d3_SafeReleaseSceneResource(int resource);
float d3_SampleAverageTerrainHeight(float* pos);
char d3sm_3D2SuperMap(float* tex, float* pt, int* outx, int* outy, float* out);
void d3_SaveSceneLightingPreset(int idx);
extern float d3_SavedCameraPosZ;
char d3_ScaleNodeIntensityCallback(char* p, float* q);
void d3_ScaleSurface(void* destination, void* source);
extern float d3_SceneAmbientColorB;
extern float d3_SceneAmbientColorG;
extern char lb_PlayerRecords[];
extern int d3_SceneLightingColors[];
/* ADDRESS: GOLD 0x00fc2700 */
extern char d3_SceneRootSentinel[];
extern char* d3_SceneRenderListHead;
extern int d3_SceneRenderLock;
void d3_ScheduleActionTimer(char* owner, int duration, int arg);
char* d3_SelectBaseMorphSlot(char* a);
int d3_SelectDisplayMode(int count, char* list);
void d3_SelectTavernCardTableCity(void);
extern int d3_SelectionBoxActive;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
void d3_SetActiveCamera(char* camera);
void d3_SetAnimDir(int a);
void d3_SetAnimFrame(int object, char* animState, int index);
void d3_SetCameraHeightFraction(float t);
void d3_SetExteriorLightingDefaults(void);
void d3_SetFloorDetailLevel(char* floor, unsigned char level, char update);
void d3_SetFloorMipmapping(unsigned char v);
void d3_SetFloorRenderFlags(char a, char b);
void d3_SetFog(float fog_start, float fog_end, int fog_color);
void d3_SetFogRange(float a, float b);
void d3_SetGammaParams(float* brightness, float* contrast, float* gamma);
void d3_SetIdentityMatrix4x4(float* m);
void d3_SetInteriorLightingDefaults(void);
void d3_SetNodePositionXYZ(int node, int x, int y, int z);
#if defined(REBREW_GOLD)
void d3_SetObjectColorRgb(char* obj, char r, char g, char b);
#endif
char d3_SetObjectColorCallback(char* a, int* v);
void d3_SetObjectGreyTint(int object_address, int enabled);
void d3_SetObjectGroundPosition(char* obj, float* pos);
void d3_SetRenderMaterialState(
	unsigned char alpha,
	unsigned char flags,
	int color,
	unsigned char test,
	unsigned char cull
);
int d3_SetSceneLightColor(int* a, int* b, int* c);
void d3_SetViewportAndProjection(
	float fov,
	float aspect,
	float width,
	float height,
	float x,
	float y,
	float znear,
	float zfar
);
void d3_SetupLeftEdgeStep(int topIdx, int botIdx);
void d3_SetupRightEdgeStep(int topIdx, int botIdx);
void d3_Shutdown(void);
void d3_ShutdownFinalNoop(void);
void d3_ShutdownFloorTileCache(void);
void d3_ShutdownFloorTiles(void);
void d3_ShutdownNoop(void);
void d3_ShutdownSurfaceCache(void);
void d3_ShutdownTextures(void);
float d3_SignedPlanarAngle(float* a, float* b);
void d3_SkipVector3(void* r);
float d3_Smoothstep(float lo, float hi, float x);
extern void* d3_SnowVertexBuffer;
int* d3_SpawnBlutEffect(
	int attached_scene_object,
	int mode,
	int z_velocity_scale,
	int spray_speed_spread,
	int y_velocity_scale,
	int vertical_spawn_base
);
char* d3_SpawnCityMapMarker(char* name);
char* d3_SpawnCityMarkerObject(char* name);
char* d3_SpawnObject(int kind, char* name);
void d3_StopCameraFlight(void);
extern int d3_TerrainLayerSurfaceTypes[8];
extern const char d3_TerrainSurfaceNames[15][9];
int d3_TestCooperativeLevel(void);
extern unsigned int d3_TextureBankCount;
char d3_ToggleObjectHighlightCallback(char* a, char on);
char d3_ToggleSceneObjFlag(char* e, int flag);
void d3_TransformToObjectSpace(char* o, float* v, float* out);
void d3_TransposeMatrix4x4(int* src, int* dst);
char* d3_GetNextSceneNode(char* node);
void d3_UnlinkFromRenderList(char* node);
void d3_RemoveSkyLayer(char* owner, char* n);
int d3_UnlockSurface(void* surface);
int d2_UnlockSurface(void* obj);
char d3_UpdateAnimatedTextures(char* o, unsigned int t);
void d3_UpdateBuildingInteriorState(void);
void d3_UpdateBuildingView(unsigned char* building, int queryId);
void d3_UpdateBuildingWimpelTextures(int idx);
void d3_UpdateCameraAtScreenEdges(void);
int d3_UpdateCameraController(void);
void d3_UpdateCannonAimMatrices(char* obj);
void d3_UpdateConquerFlag(int* orderRecord);
void d3_UpdateDaylightPhase(char* now);
#if !defined(REBREW_GOLD)
void d3_UpdateFloorLighting(char* floor_data);
#endif
int d3_UpdateMineExplosions(void);
void d3_UpdateObjectHierarchyLighting(char* a);
void d3_UpdateObjectLodAndLighting(char* o);
void d3_UpdateObjectLodMesh(void* obj);
void d3_UpdateObjectAnimPose(int obj);
void d3_UpdateSceneLightFlickers(void);
char d3_UpdateSceneObjectAnimCallback(char* o, void* ctx);
unsigned char d3_UpdateSceneObjectLodAndBounds(char* o);
void d3_UpdateSceneOverlayObjects(void);
void d3_UpdateSunRays(char* object);
void d3_UpdateTerrainSeasonTextures(void);
void d3_UpdateTextureScrollOffsets(unsigned int now);
void d3_UpdateViewFrustum(void);
void d3_UpdateWeatherAndSkyBlend(void);
extern int d3_ViewportBottom;
extern float d3_ViewportCenterX;
extern float d3_ViewportCenterY;
extern int d3_ViewportRect[4];
extern int d3_ViewportRight;
extern float d3_ViewportZNear;
extern float d3_ViewportZFar;
extern float d3_ViewportScreenWidth;
extern float d3_ViewportScreenHeight;
void d3_VisitObjectAttachments(int a, int b);
void d3_VisitSceneMeshesNoop(void);
extern unsigned char d3_WindowedModeFlag;
void d3_WrapEulerAnglesPi(float* a, float* b, float* oa, float* ob);
float d3_WrapYawDelta(int left, int right);
void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_CreateSquareTexture(
	unsigned int size,
	unsigned int* format,
	void** surface,
	void** texture,
	unsigned int paletteCount,
	unsigned char* rgb,
	unsigned int requestedLevels
);
extern char d3d_PresentParams[];
void d3d_ReleaseRenderDevice(void);
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection);
void d3d_SetBlendAndAlphaState(unsigned char blend, unsigned char additive, unsigned char test);
void d3d_SetTexturePaletteAndColorKey(unsigned int* desc, void* surface, unsigned int count, unsigned char* rgb);
extern void* d3d_VertexBuffer;
void d3e_ReadSceneEvents(void* r);
void d3sm_BuildFromTerrain(int* text, int* fmt);
void d3sm_Destroy(char* object);
int d3sm_GetCellMaterial(int x, int y, int* img);
int d3sm_GetSceneSuperMap(char* scene);
unsigned int d3snd_AcquireAmbientVoice(int sampleIndex, int* cacheSlot);
void d3snd_FreeObjectSoundBanks(void);
void* d3snd_GetLastTrackedVoice(void);
void* d3snd_GetObjectVoiceStatus(char* sound_obj);
void d3snd_PlaySelectedObjectClickSound(void);
void d3snd_PlayWorkerOrderVoice(void);
extern float* d3snd_ProbeSinTable;
void d3snd_SetVoiceFlag0x10(int* a, int b);
extern int d3snd_SoundEnabled;
void d3snd_StopAllAmbientVoices(void);
void d3snd_StopAllObjectSounds(void);
extern float d3snd_AmbientRanges[6];
extern char* d3sndw_SlotStates;
extern char* d3sndw_SlotWaterIds;
extern double dbl_4_0;
extern int dd_ComResult;
#if defined(REBREW_GOLD)
void dd_DrawLine16(int x, int y, int endX, int endY, int color);
#else
void dd_DrawLine16(int x, int y, int endX, int endY, unsigned short color);
#endif
extern int dd_DriverCount;
char dd_LockDrawingBuffer(void);
void dd_PresentDrawingBuffer(void);
void dd_UnlockDrawingBuffer(void);
int ecmd_KillObject(void* objectRef);
extern char d3_EditorModeEnabled;
extern const char str_space[];
extern int d3_TextureReloadResetState;
extern char init_SceneContextIndices[];
extern short io_ActiveCursorY;
extern short io_PolledCursorY;
extern char str_D_develop_Units_d3_d3_d3d_c[];
int AttachAnimLoopedToAll(char** name, char** name2, int* a, int* b);
int CameraFlightEnhanced(
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5,
	int* waypoint_name_6
);
int CreateObjectGroupAtDummy(char** name, char** a);
int* CreateParticle(int* a1);
int CreateRain(int* arg);
int DetachAnimFromAll(char** args);
int GetObjectHandle(int* id);
int NewCameraFlight(
	int* script_duration,
	int* waypoint_name_1,
	int* waypoint_name_2,
	int* waypoint_name_3,
	int* waypoint_name_4,
	int* waypoint_name_5,
	int* waypoint_name_6
);
int RenameObject(int* destinationNameRef, int* sourceNameRef);
int SelectAllTextureSets(char** args, char* pflag);
void d3_FillVertexRecordValues(int val, int n, int* out);
int d3_FindMappedVertex(char* p, int position, int kind, unsigned char value);
void d3_FreeSlotBufferTables(void);
void d3_RefreshFloorTexturesIfPresent(int a);
unsigned char d3_RefreshObjectEffects(int obj, int* pair);
void d3_ResetObjectAnimationContext(unsigned char* a, int b);
void d3_SetFloorTextureMode(unsigned char c);
void d3_SetFloorTextureResolution(unsigned int n);
void gfx_UnpackPixelRgb(int wert, unsigned char* ziel_0, unsigned char* ziel_1, unsigned char* ziel_2);
#endif

#ifndef REBREW_SERVER
int ch_DestroyCharacter(char* obj);
extern unsigned short* cut_CombatDefenderEntity;
void d3_AcquireCachedSurface(void* tex, unsigned int paletteCount, unsigned char* rgb);
extern int d3_ActiveFogPaletteIndex;
extern int d3_ActiveRain;
extern int d3_ActiveSky;
extern unsigned char d3_AdditiveBlendActive;
extern void* d3_AlphaRenderListHead;
extern unsigned char d3_AlphaTestActive;
extern unsigned int d3_AnimCacheBudget;
extern char* d3_AnimListTail;
extern char d3_AnimationBaseDir[];
extern unsigned char d3_AnisotropicFilterEnabled;
void d3_AttachCachedModelParts(char* object, int texture_set_destination, char* asset_name);
extern int d3_AuxiliaryFrameStat;
extern const float d3_BasisUpY;
extern float d3_CachedMaterialAlpha;
extern int d3_CachedMaterialColor;
extern char d3_CachedMaterialFlags;
extern float d3_CachedProjAspect;
extern float d3_CachedProjFov;
extern float d3_CachedProjZFar;
extern float d3_CachedProjZNear;
extern float d3_CachedViewportHeight;
extern float d3_CachedViewportWidth;
extern float d3_CachedViewportX;
extern float d3_CachedViewportY;
extern int d3_CamDragLastMouseX;
extern int d3_CamDragLastMouseY;
extern int d3_CamDragRestoreCursorX;
extern int d3_CamDragRestoreCursorY;
extern int d3_CamDragSavedMouseBottom;
extern int d3_CamDragSavedMouseLeft;
extern int d3_CamDragSavedMouseRight;
extern int d3_CamDragSavedMouseTop;
extern float d3_CamLastTrackedPosX;
extern float d3_CamLastTrackedPosY;
extern float d3_CamLastTrackedPosZ;
extern int d3_CamMovedThisFrame;
extern int d3_CamOrbitAnchorX;
extern int d3_CamOrbitAnchorY;
extern float d3_CamOrbitBaseY;
extern int d3_CamOrbitDragActive;
extern float d3_CamOrbitStartHeightFrac;
extern float d3_CamOrbitStartPitchFrac;
extern float d3_CamOrbitStartYaw;
extern int d3_CamPanDragActive;
extern int d3_CameraAnimDuration;
extern int d3_CameraEdgeScrollCooldown;
extern float d3_CameraHeightStep;
extern float d3_CameraMaxHeight;
extern float d3_CameraMaxPitch;
extern float d3_CameraMinHeight;
extern float d3_CameraMinPitch;
extern int d3_CameraPanActive;
extern float d3_CameraPanSpeedScale;
extern float d3_CameraPitchFraction;
extern float d3_CameraTargetRotY;
extern unsigned int d3_CapsMaxTextureDim;
extern unsigned char* d3_CloudSkyLayer;
extern char* d3_CollectedNodes[];
extern char* d3_CombatFlagObjects[];
extern unsigned char d3_CullDisabled;
extern char* d3_CulledObjectListHead;
extern char d3_CurrentLightingPreset[];
extern int d3_CurrentTick;
extern int d3_CutsceneSkyDome;
extern int d3_CutsceneSkyLayer;
extern char d3_D3DViewport[];
extern float d3_DaylightCloudFactor;
extern char d3_DaylightLampStage;
extern int d3_DaylightLightingFrozen;
extern float d3_FloorCellProjectedCorners[8][20];
extern float d3_DaylightPhaseFraction;
extern int d3_DaylightPhaseIndex;
extern int d3_DebugLightAxisMode;
extern char d3_DebugMouseAxisXEnabled;
extern char d3_DebugMouseAxisYEnabled;
extern int d3_DebugObjLastMouseX;
extern int d3_DebugObjLastMouseY;
extern int d3_DebugObjLeftDragActive;
extern int d3_DebugObjRightDragActive;
extern int d3_DebugSelectedNode;
extern int d3_DefaultEffectMaterial;
extern float d3_DefaultMaterialDiffuseB;
extern float d3_DefaultMaterialDiffuseG;
extern float d3_DefaultMaterialDiffuseR;
extern int d3_DefaultMipLevels;
extern float d3_DefaultParticleColor[4];
extern int d3_DefaultRenderStateFlags[];
extern int d3_DirLightCount;
extern float d3_DirLightPowerScale;
extern void* d3_Direct3D8;
extern int d3_DisplaySetupLastAdapter;
extern char d3_DynamicLightSortEnabled;
void d3_EvictOrCacheSurface(void* tex);
extern int d3_FackelSlotCount;
extern char* d3_FackelSlots[];
extern char d3_FlInfoChunkTable[];
extern float d3_FloorCellAxisXX;
extern float d3_FloorCellAxisXY;
extern float d3_FloorCellAxisXZ;
extern float d3_FloorCellAxisYX;
extern float d3_FloorCellAxisYY;
extern float d3_FloorCellAxisYZ;
extern float d3_FloorCellOriginX;
extern float d3_FloorCellOriginY;
extern float d3_FloorCellOriginZ;
extern char d3_FloorDetailStep;
extern char d3_FloorFogClampEnabled;
extern int d3_FloorGeometryDirty;
extern float d3_FloorLightFalloffTable[1024];
extern int d3_FloorTileTexResolution;
void d3_FlushRenderQueues(void);
extern char* d3_FocusedEntityObject;
extern float d3_FogCutoffZ;
extern int d3_FogDensitySetting;
extern float d3_FogDistanceScale;
extern float d3_FogEnd;
extern float d3_FogInvRange;
extern float d3_FogStart;
extern float d3_FogStartSquared;
extern char d3_FogEnabled;
extern float d3_FrameMaxDepth;
extern float d3_FrameMinDepth;
extern int d3_FrameUpdatedObjectCount;
extern int d3_FreeCamLastMouseX;
extern int d3_FreeCamLastMouseY;
void d3_FreeObjectInflatedBanks(char* object);
extern unsigned int d3_FriedhofChatLastTick;
extern float d3_FrustumHalfFovX;
extern float d3_FrustumHalfFovY;
extern float d3_FrustumPlanes[24];
void d3_GetObjectEulerRotation(void* obj, int out_angles);
extern char d3_Initialized;
extern float d3_InvViewportZFar;
char d3_InvalidateNodeRenderCacheCallback(char* a, char b);
extern int d3_LastDaylightContextIndex;
extern int d3_LastDaylightPhaseIndex;
extern int d3_LastDaylightTimelinePos;
extern int d3_LastFrameFaceCount;
extern unsigned int d3_LastSceneScriptTick;
extern int d3_LastStormHour;
extern float d3_LightAtten0Base;
extern float d3_LightAtten0Scale;
extern float d3_LightAtten1Base;
extern float d3_LightAtten1Scale;
extern float d3_LightAtten2Base;
extern float d3_LightAtten2Scale;
extern void* d3_LineVertexBuffer;
void d3_SetFloorRenderMode(int obj, unsigned char tag, unsigned char flag);
struct LB_SESSION_STATE;
extern struct LB_SESSION_STATE lb_SessionState;
extern int d3_MaxGeometryUpdateVerts;
extern int d3_MaxLightingUpdateVerts;
extern unsigned int d3_MaxTextureWidth;
extern unsigned char d3_MissingLodFlag;
extern unsigned int d3_ModelDetailMode;
extern int d3_NextTextureId;
extern char d3_ObjectHasActiveSlotFound;
extern void* d3_OctreeAuxBuffer;
extern unsigned int d3_OctreeHeapSize;
extern unsigned short d3_OctreeMortonB[256];
extern unsigned short d3_OctreeMortonG[256];
extern unsigned short d3_OctreeMortonR[256];
extern int d3_OctreePaletteCount;
extern unsigned int* d3_OctreeSqDiffTable;
extern int d3_OctreeSqDistCenter[];
extern int d3_OctreeTablesInitialized;
extern unsigned char d3_OptCameraLimits;
extern unsigned char d3_OptCharacterDetail;
extern unsigned char d3_OptFloorMipmapping;
extern void* d3_OverlayFont;
extern int d3_PointLightCount;
extern float d3_PointLightPowerScale;
extern int d3_PrefixObjectCount;
extern char** d3_PrefixObjectList;
extern float d3_ProjectileTimeScale;
extern char d3_QuadViewEnabled;
extern char d3_QuadtreeLinkPool[];
extern char d3_QuadtreeNodePool[];
extern int d3_RasterHeightGrid;
extern int d3_RasterLeftXStep;
extern int d3_RasterLeftZStep;
extern int d3_RasterRightX;
extern int d3_RasterRightXStep;
extern int d3_RasterRowOffset;
extern int d3_RasterSpanZStep;
extern int d3_RasterVertexX[];
extern int d3_RasterVertexY[];
extern int d3_RasterVertexZ[];
extern float d3_ReflectionMatrix[16];
extern float d3_ReflectionNormalMatrix[16];
extern char d3_ReflectionPassActive;
void d3_ReloadFloorTextureMipmaps(char* floor);
extern char d3_RenderAmbientOnly;
extern int d3_RenderPixelFormat;
extern int d3_RenderVertexBufferCapacity;
extern int d3_RenderVertexBufferCursor;
extern unsigned int d3_RenderVertexFvf;
extern unsigned int d3_RenderVertexStride;
void d3_ResetSkyDomeNormals(char* sky, char flags);
extern char d3_ResolvedAssetPath[];
extern char d3_ResolvedTexturePathBuf[];
extern float d3_SavedCameraPosY;
extern int d3_SceneCellTree;
extern char d3_SceneContextSwitched;
extern float d3_SceneFogEnd;
extern float d3_SceneFogStart;
extern char d3_SceneObjectHeadSentinel;
extern unsigned char d3_SceneObjectTailSentinelFlags;
extern unsigned char d3_ScenePassFogActive;
extern int d3_ScreenHeight;
extern int d3_ScreenWidth;
extern char d3_ShadowFormatFlag[];
extern unsigned char d3_ShadowFormatHasAlpha;
extern char d3_ShadowFormatSupported;
extern int d3_ShadowLightCount;
extern char* d3_ShadowLightListHead;
extern char d3_ShadowMapEnabled[];
extern unsigned int d3_ShadowMaxTextureSize;
extern unsigned char d3_ShadowRenderEnabled;
extern void** d3_ShadowRenderToSurfaces[];
extern const float d3_ShadowSizeThresholds[2];
extern int d3_ShadowSupermapDepth;
extern int d3_ShadowTextureFormat;
extern const char d3_FloorMipmapPrefixes[3][11];
extern const char d3_FormatNameTable[12][12];
extern char d3_LightingEnabled;
extern float d3_SceneFogDistance;
extern int d3_SceneFogFlags;
extern int d3_SceneFogMode;
extern const unsigned int d3_TextureFramePeriods[10];
extern const float d3_TwoPi;
extern int d3snd_AmbientVolumes[7];
extern unsigned char d3_SphereEnvMapActive;
extern float d3_SummerAmbientColorPresets[7][4];
extern char d3_TerrainDetailSetting;
extern float d3_TerrainTraceClearance;
extern unsigned char d3_TextureMipSkip;
extern int d3_TextureRootDir;
extern int d3_TextureScrollLastTick;
extern const float d3_TextureScrollSpeeds[15];
extern float d3_TextureScrollUOffsets[32];
extern float d3_TextureScrollVOffsets[32];
extern int d3_UniverseStateFlags;
void d3_UpdateBuildingSceneScripts(unsigned char* building);
extern char* d3_ViewedBuildingRecord;
extern float d3_ViewportAspectRatio;
extern int d3_ViewportBottom_2;
extern float d3_ViewportHalfFovX;
extern float d3_ViewportHalfFovY;
extern float d3_ViewportHalfHeight;
extern float d3_ViewportHalfWidth;
extern float d3_ViewportHeightF;
extern int d3_ViewportLeft_2;
extern int d3_ViewportRight_2;
extern int d3_ViewportTop_2;
extern float d3_ViewportWidthF;
extern float d3_ViewportX;
extern float d3_ViewportY;
extern char* d3_VisibleObjectListHead;
extern unsigned char d3_WBufferEnabled;
extern unsigned char* d3_WeatherSkyLayer;
extern float d3_WinterAmbientColorPresets[7][4];
extern char d3_ZeroRotationVec4[];
extern unsigned int d3d_CapsFVFCaps;
extern unsigned int d3d_CapsMaxActiveLights;
extern int d3d_CapsMaxAnisotropy;
extern int d3d_CapsRasterCaps;
extern int d3e_EventHandlerResolver;
extern int d3snd_ActiveAmbientVoiceCount;
extern int d3snd_ActiveAmbientVoices[];
extern int d3snd_AmbientLastScene;
extern int d3snd_AmbientLastUpdateTick;
extern int d3snd_AmbientVoiceSlotA;
extern int d3snd_AmbientVoiceSlotB;
extern float d3snd_AmbientVolumeScale;
extern int d3snd_BookSampleBank;
extern int d3snd_CartSampleBank;
extern int d3snd_DoorRoomSampleBank;
extern int d3snd_FanfareActive;
extern int d3snd_FootstepSampleBank;
extern int d3snd_ObjectClickSampleBank;
extern int* d3snd_RainDripVoice;
extern int* d3snd_RainHeavyFarVoice;
extern int* d3snd_RainHeavyNearVoice;
extern int d3snd_RainLastSeason;
extern int d3snd_RainLastUpdateHour;
extern int d3snd_RainLastUpdateSlice;
extern short d3snd_RainLastUpdateTail;
extern int d3snd_RainLastUpdateTime;
extern int* d3snd_RainLightFarVoice;
extern int* d3snd_RainLightNearVoice;
extern int* d3snd_RainMediumFarVoice;
extern int* d3snd_RainMediumNearVoice;
extern int d3snd_RainSampleBank;
extern int d3snd_ShopGreetingSampleBank;
extern char* d3snd_SystemSampleBank;
extern int d3snd_ThunderSampleBank;
extern unsigned int d3snd_VoiceQueueLastTick;
extern int d3snd_VoiceQueuePaused;
extern float d3snd_VoiceVolumeScale;
extern int d3snd_WindGustLastTick;
extern int d3snd_WindSampleBank;
extern int d3snd_WorkerClickNoiseBank;
extern int d3snd_WorkerOrderSampleBank;
void dd_ReleaseDisplayResources(void);
#endif

#endif
