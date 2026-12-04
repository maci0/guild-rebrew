/* Proposed scene-slot declarations. Targets: GOLDTL and GOLD (same layout;
 * native table addresses differ). Replaces local Slot, Slot445f50,
 * fcn_00446cd0_Cam and s_1041d80 views after their uses are reconciled.
 * Existing byte-array declaration is opt-in pending global binding review.
 * Resolved: removed transitive client_types.h include; local vector type keeps
 * x/y/z members; existing a/b/pal and f4/f8 member spellings are retained;
 * opt-in extern avoids conflict with the legacy Slot445f50 declaration. */
#ifndef D3_OBJECT_H
#define D3_OBJECT_H

/* Compatible in layout with VECTOR3; convert explicitly at API boundaries. */
typedef struct D3_SCENE_VECTOR3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} D3_SCENE_VECTOR3;
/* // SIZE 0x0c */

/* Inferred scene palette entry names; color is also accessed as bytes. */
typedef struct D3_SCENE_PALETTE_ENTRY {
    int color;        /* 0x00: color word */
    float f4;     /* 0x04: interpolated scalar */
    float f8;     /* 0x08: interpolated scalar */
} D3_SCENE_PALETTE_ENTRY;
/* // SIZE 0x0c */

typedef struct D3_SCENE_SLOT {
    D3_SCENE_VECTOR3 a;                    /* 0x00: first scene vector */
    D3_SCENE_VECTOR3 b;                      /* 0x0c: second scene vector */
    D3_SCENE_PALETTE_ENTRY pal[6];   /* 0x18..0x5f */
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
    int unbekannt_220;
    int unbekannt_224;
} D3_OBJECT;

void d3_UnlinkObject(D3_OBJECT* object);
void d3_RemoveObjectFromList(D3_OBJECT* object);
char d3_DestroyObject(D3_OBJECT* object);
void d3_CleanupObjectDrawData(D3_OBJECT* object);
void d3_CleanupObjectAuxSlots(D3_OBJECT* object);

#ifdef REBREW_GOLD
/* Declaration views of the list sentinel and its pointer field at +0x1f4.
 * The sentinel's complete extent and storage owner remain unknown. */
/* ADDRESS: GOLD 0x00fc2700 */
extern char d3_SceneRootSentinel[];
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
void d3_SelectShadowTextureFormat(unsigned int minSize, unsigned int maxSize, int unused2, int unused3, char formatFlag, char tryAdditionalModes, int shadowDepth);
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
char d3_UpdateBloodSprayParticles(char* a0, int timeNow);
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
void d3_SetObjectColorRgb(char* p, unsigned char r, unsigned char g, unsigned char b);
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
void PrepareFloorWater(char* e);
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
int d3_ApplyLobbySceneUpdate(char* rec, char* out);
void d3_ApplySceneLightingPreset(void);
char d3_ApplyWimpelTextureCallback(char* obj, char* building);
void d3_AssignOctreePalette(int node_idx, int level);
extern float d3_BasisUpX;
extern float d3_BasisUpZ;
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
extern int * d3_CachedTerrainMap;
int d3_CalcMeshBinarySize(char* mesh, char* obj);
char d3_CalcObjectBoundingSphere(char* obj, char* cam, float* center, float* radius);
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
void d3_ClearObjectDrawRecord(char* record);
void d3_ClearObjectOverlayCoords(char* object);
void d3_ClearScene(void);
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
int d3_ComputeObjectFootprintCorners(char* obj, float a1, float* a2, float* a3, float* a4, float* a5);
void d3_ComputeObjectWorldBounds(float* minBounds, float* maxBounds, char* obj);
int d3_ComputeTriangleHeightRange(void* obj, void* a, void* b, void* c, void* d, void* e);
float d3_ComputeYawToTarget(char* obj, float* target);
void d3_ConvertSurfaceFormat(void* destination, void* dstPalette, void* source, void* srcPalette);
int d3_CreateDeviceTexture(int size, int a2, int a3, void** out, unsigned char levels);
char d3_CreatePennantAtFlagDummy(char* e, char* o);
void d3_CreateRenderVertexBuffers(void);
void d3_CreateSceneCameras(void);
void d3_CreateSceneRain(int a1);
int d3_CreateSceneTexture(char* name, int texSize, char mipFlag, int colorKey, unsigned char flagBit0, unsigned char frameDelay, unsigned int fmtMode, unsigned int palPtr, char noMipmaps);
void d3_CreateTextureSurface(char* obj, int b, int c);
char d3_DeinitUniverse(int flags);
void d3_DestroyActiveSky(void);
void d3_DestroyAllEffects(void);
void d3_DestroyEffect(char* object);
void d3_DestroyEntityWimpelNodes(char* e);
void d3_DestroyFloor(char* scene);
void d3_DestroySceneRain(void);
void d3_DestroySceneSlotObjects(void);
void d3_DestroySky(char* owner);
void d3_DestroySkyLayer(void);
void d3_DestroySkySystem(void);
void d3_DestroySunRayObject(char* p);
extern unsigned int d3_DisplayAdapterCount;
extern char d3_DisplaySetupAdapterCombo[];
void d3_EncodeTextureFlags(unsigned char *s, unsigned char *p, unsigned char *q);
void d3_EndCameraAndUiMode(void);
void d3_EndScenePass(void);
float d3_EvalHermiteSpline(float p0, float p1, float m0, float m1, float t);
void d3_FillFlatTriangleRows(int rows);
void d3_FillWaterRegion(unsigned char* regionen, int breite, int x, int y, int alte_region, int neue_region);
char* d3_FindEventName(int eventId);
int d3_FindFreeSceneContext(void);
char* d3_FindFreeSceneEntry(void);
char* d3_FindModelByName(char* name);
char* d3_FindNearestConquerNode(char* e);
int d3_FindNearestPaletteColor(int r, int g, int b);
int d3_FindSceneEventId(const char* name);
char* d3_FindSceneObjectAtScreenPoint(float a, float b, int flags, int mask);
int d3_FindSceneObjectByName(int a1, int flags);
char* d3_FindSceneObjectGold(char* o, int flags, char* ptr, char* name);
char* d3_FindTextureFrame(int index, char frame);
extern unsigned char d3_FloorMipmapEnabled;
extern int d3_FogColor;
char* d3_FormatDisplayMode(int* mode, char* buf);
char d3_FormatMeshAssetNames(char* a, char* b, int n, char* da, char* db);
extern int d3_FoundSceneObject;
extern int d3_FrameFaceCount;
extern int d3_FrameVertexCount;
void d3_FreeEventGfxSlot(int* s);
void d3_FreeOctreeNodes(void);
void d3_FreeTable7e1d60(void);
extern float d3_GammaBrightness[3];
extern float d3_GammaContrast[3];
extern float d3_GammaExponent[3];
void d3_GenerateEnvironmentTexCoords(char* object, char* mesh);
void d3_GetAnimFrameOffset(char* obj, char* data, int idx, int unused, float* out);
int d3_GetAnimMemorySize(char* a);
int d3_GetAnimSize(char* o);
void * d3_GetDefaultParticleColor(void);
int d3_GetFloorWaterType(int* g, int x, int y);
int d3_GetFormatBpp(int format);
int d3_GetMeshMemorySize(char* a);
float d3_GetModelRadius(int unused, char* node);
int d3_GetObjectVerticalBounds(char* e, float* lo, float* hi);
char* d3_GetSceneEntry(int a1);
int d3_GetScenePresetCount(unsigned int a);
void* d3_GetSceneState(void);
void d3_HandleCameraLevelKey(void);
char d3_HandleDebugCameraHotkeys(void);
void d3_InflateObject(char* object);
void d3_InitFloorTileCache(unsigned int count);
void d3_InitOctreeTables(void);
void d3_InitRenderVertexBuffer(void);
void d3_InitSceneObject(char* o);
void d3_InitSceneState(int clientId, int sessionParam);
void d3_InitSnowMipMaps(void);
void d3_InitTextures(unsigned int n, int levels);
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
char* d3_LookupSceneEntry(int id);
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
unsigned int d3_PackSurfaceRgb(unsigned int r, unsigned int g, unsigned int b);
int d3_PanCameraFromInput(void);
char d3_ParseDisplayMode(char* str, int* mode);
int d3_PerturbParticleVelocity(float* p, float spread, float* dir, float lift, float* up, float scale);
char d3_PickClosestObjectCallback(char* e, char* ctx);
char* d3_PickRandomSceneObjectByName(char* name);
void d3_PlaceBuildingProxyBoxes(char* name);
void d3_PrecacheAllSceneTextures(int flag);
void d3_PrecacheTexture(void* texture);
void d3_PreloadLowPolyAnims(char* obj, int n, ...);
void d3_PresentFrame(void);
void d3_ProjectNodeShadows(char* node);
extern float d3_ProjectionDist;
extern float d3_ProjectionScaleY;
void d3_PruneEventGfxSlots(void);
extern void * d3_RainVertexBuffer;
extern int d3_RasterHeightParam;
extern int d3_RasterLeftX;
extern int d3_RasterLeftZ;
void d3_RasterizeFlatHeightSpan(int z, int dz, int mode, int w, unsigned char* dst);
void d3_RasterizeTriangleSpans(int count, int stride, unsigned char flags, int unused, int startY);
void d3_RebuildSceneQuadtreeAndLighting(void);
void d3_RebuildWorldScene(void);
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
void d3_ReleaseTexture(int obj);
void d3_ReleaseTextureInterface(char* p);
void d3_ReleaseUnusedSceneObjects(void);
void d3_ReleaseVertexBufferPtr(void);
char d3_ReloadTexture(char* a);
void d3_RemoveObjectAnimation(char* o, char* name);
extern void * d3_RenderNodePool;
extern int d3_RenderedFaceCount;
extern int d3_RenderedVertexCount;
void d3_ResetActionTimers(void);
void d3_ResetFloorTileCache(void);
void d3_ResetSceneAuxSlots(void);
void d3_ResetWorldSceneState(void);
int d3_RestoreDeviceResources(void);
void d3_SafeReleaseSceneResource(int resource);
float d3_SampleAverageTerrainHeight(float* pos);
char d3_SampleHeightmap(float* tex, float* pt, int* outx, int* outy, float* out);
void d3_SaveSceneLightingPreset(int idx);
extern float d3_SavedCameraPosZ;
char d3_ScaleNodeIntensityCallback(char* p, float* q);
void d3_ScaleSurface(void* destination, void* source);
extern float d3_SceneAmbientColorB;
extern float d3_SceneAmbientColorG;
extern char d3_SceneEntries[];
extern int d3_SceneLightingColors[];
extern char d3_SceneObjectSentinel[];
extern char * d3_SceneRenderListHead;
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
void d3_SetObjectColor(char* obj, char r, char g, char b);
char d3_SetObjectColorCallback(char* a, int* v);
void d3_SetObjectGreyTint(int a1, int enabled);
void d3_SetObjectGroundPosition(char* obj, float* pos);
void d3_SetRenderMaterialState(unsigned char alpha, unsigned char flags, int color, unsigned char test, unsigned char cull);
int d3_SetSceneLightColor(int* a, int* b, int* c);
void d3_SetTextureDir(int a);
void d3_SetViewportAndProjection(float fov, float aspect, float width, float height, float x, float y, float znear, float zfar);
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
float d3_Smoothstep(float lo, float hi, float x);
extern void * d3_SnowVertexBuffer;
int* d3_SpawnBlutEffect(int unused, int mode, int v0, int v1, int v2, int v3);
char* d3_SpawnCityMapMarker(char* name);
char* d3_SpawnCityMarkerObject(char* name);
char* d3_SpawnObject(int kind, char* name);
void d3_StopCameraFlight(void);
extern int d3_TerrainLayerSurfaceTypes[8];
extern char d3_TerrainSurfaceNames[15][9];
int d3_TestCooperativeLevel(void);
extern unsigned int d3_TextureBankCount;
char d3_ToggleObjectHighlightCallback(char* a, char on);
char d3_ToggleSceneObjFlag(char* e, int flag);
void d3_TransformToObjectSpace(char* o, float* v, float* out);
void d3_TransposeMatrix4x4(int* src, int* dst);
void d3_UnlinkEffect(char* node);
void d3_UnlinkFromRenderList(char* node);
void d3_UnlinkSkyLayer(char* owner, char* n);
int d3_UnlockSurface(void* surface);
int d3_UnlockSurfaceHandle(void* obj);
char d3_UpdateAnimatedTextures(char* o, unsigned int t);
void d3_UpdateBuildingInteriorState(void);
void d3_UpdateBuildingView(unsigned char* building, int queryId);
void d3_UpdateBuildingWimpelTextures(int idx);
void d3_UpdateCameraAtScreenEdges(void);
int d3_UpdateCameraController(void);
void d3_UpdateCannonAimMatrices(char* obj);
void d3_UpdateConquerFlag(int* orderRecord);
void d3_UpdateDaylightPhase(char* now);
void d3_UpdateFloorLighting(char* a0);
int d3_UpdateMineExplosions(void);
void d3_UpdateObjectHierarchyLighting(char* a);
void d3_UpdateObjectLodAndLighting(char* o);
void d3_UpdateObjectLodMesh(void *obj);
void d3_UpdateObjectTrackPose(int obj);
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
void d3_VisitObjectAttachments(int a, int b);
void d3_VisitSceneMeshesNoop(void);
extern unsigned char d3_WindowedModeFlag;
void d3_WrapEulerAnglesPi(float* a, float* b, float* oa, float* ob);
float d3_WrapYawDelta(int left, int right);
void d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void d3d_CreateSquareTexture(unsigned int size, unsigned int* format, void** surface, void** texture, unsigned int paletteCount, unsigned char* rgb, unsigned int requestedLevels);
extern void * d3d_Device;
extern int d3d_LastResult;
extern char d3d_PresentParams[];
void d3d_ReleaseRenderDevice(void);
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection);
void d3d_SetBlendAndAlphaState(char blend, char additive, unsigned int test);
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
extern float d3snd_WindSoundVol;
extern char * d3sndw_SlotStates;
extern char * d3sndw_SlotWaterIds;
extern double dbl_4_0;
extern int dd_ComResult;
void dd_DrawLine16(int x, int y, int endX, int endY, unsigned short color);
extern int dd_DriverCount;
char dd_LockDrawingBuffer(void);
void dd_PresentDrawingBuffer(void);
void dd_UnlockDrawingBuffer(void);
int ecmd_KillObject(void* objectRef);
extern char d3_EditorModeEnabled;
extern char str_space[];
extern int g_6b8af0;
extern char init_SceneContextIndices[];
extern short io_ActiveCursorY;
extern short io_PolledCursorY;
extern char str_D_develop_Units_d3_d3_d3d_c[];
#endif


#ifndef REBREW_SERVER
int __cdecl CompareVector3WithinTolerance(float* a, float* b, float eps);
void __cdecl InitColorTable(void);
extern int LightingUpdateCount;
void __cdecl PrepareFloorWater(char* e);
int __cdecl ch_DestroyCharacter(char* obj);
void __cdecl ch_SetLowPolyMode(unsigned char mode);
void __cdecl cut_StartSceneCutscene(char* sceneName);
int __cdecl cut_UpdateActiveBombs(void);
void __cdecl d3_AccumulateAnimDelta(char* node, char* an, int t, int key, int flags);
char __cdecl d3_AccumulateObjectBounds(char* o, float* bb);
void __cdecl d3_AcquireBackBuffer(void);
int __cdecl d3_AcquireCachedShadowTexture(int a, char b, unsigned int key, unsigned int stamp, int unused);
int __cdecl d3_AcquireSlot170(int id);
void __cdecl d3_AddFLChunk(char* name, char flag);
void __cdecl d3_AdjustCameraHeight(void);
int __cdecl d3_AllocOctreeNodes(void);
void __cdecl d3_AllocRenderVertexBuffer(void);
void __cdecl d3_AllocShadowTextures(void);
unsigned int __cdecl d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap);
void __cdecl d3_AnimateCameraToNode(char* node, int duration);
void __cdecl d3_AnimateCameraToObject(char* entity);
void __cdecl d3_AnimateCameraToStoredTransform(void);
void __cdecl d3_ApplyAnimDelta(char* node, char* anim, int from, int to, int flags);
void __cdecl d3_ApplyGraphicsOptions(void);
char __cdecl d3_ApplyLightingVectorsToObject(char* e);
int __cdecl d3_ApplyLobbySceneUpdate(char* rec, char* out);
void __cdecl d3_ApplySceneLightingPreset(void);
char __cdecl d3_ApplyWimpelTextureCallback(char* obj, char* building);
void __cdecl d3_AssignOctreePalette(int node_idx, int level);
extern float d3_BasisUpX;
extern float d3_BasisUpZ;
void __cdecl d3_BeginSelectionBox(void);
extern int d3_BinaryChunkDepth;
void __cdecl d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);
void __cdecl d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows);
void __cdecl d3_BuildEulerRotationMatrix(float* a, float* m);
void __cdecl d3_BuildFloorBlendWeights(unsigned char* output, unsigned int size);
void __cdecl d3_BuildFloorGeometry(int* floor);
void __cdecl d3_BuildFloorTileAtlasCoordinates(float* output);
int __cdecl d3_BuildOctreeHistogram(unsigned char* pixels, unsigned int count);
extern signed char d3_BuildingCategorySceneIndices[];
extern int * d3_CachedTerrainMap;
int __cdecl d3_CalcMeshBinarySize(char* mesh, char* obj);
char __cdecl d3_CalcObjectBoundingSphere(char* obj, char* cam, float* center, float* radius);
void __cdecl d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj);
int __cdecl d3_CalcParticleSphereMass(float a, float b, float* out);
void __cdecl d3_CalcSpeedRangeFromMass(float x, float y, char* s, float* out);
void __cdecl d3_CalculateMeshNormals(char* m);
void __cdecl d3_CalculateTriangleNormal(float* a, float* b, float* c, float* n);
extern int d3_CameraAnimating;
extern float d3_CameraHeightFraction;
extern int d3_CameraHorizontalIndex;
extern float d3_CameraTargetRotZ;
extern int d3_CameraVerticalStep;
float __cdecl d3_ClampNormalizeFloat(float x);
char __cdecl d3_ClassifyBuildingSceneObject(char* o);
void __cdecl d3_ClassifyMeshClipFlags(unsigned char mask, char* vertices, int vertex_count, char* faces, int face_count);
void __cdecl d3_ClearActionTimers(void);
void __cdecl d3_ClearAllSceneContexts(void);
void __cdecl d3_ClearDisplayAdapterList(void);
void __cdecl d3_ClearObjectDrawRecord(char* record);
void __cdecl d3_ClearObjectOverlayCoords(char* object);
void __cdecl d3_ClearScene(void);
void __cdecl d3_ClearSceneObjectCache(void);
void __cdecl d3_ClearSceneState(void);
void __cdecl d3_ClearSelectionBox(void);
void __cdecl d3_CollectCombatArenaMarkers(void);
void __cdecl d3_CollectFlaggedObjects(void);
int __cdecl d3_CollectMatchingSceneObjects(char* name, int* list);
char __cdecl d3_CollectPrefixSceneObjects(char* e, char* pfx);
void __cdecl d3_CollectSceneLights(int ctx, unsigned char mask);
int __cdecl d3_CompareLightWeightDesc(float* lhs, float* rhs);
char __cdecl d3_ComputeObjectBoundingSphere(char* obj, char* cam, float* center, float* radius);
char __cdecl d3_ComputeObjectBounds(char* e, float* lo, float* hi);
int __cdecl d3_ComputeObjectFootprintCorners(char* obj, float a1, float* a2, float* a3, float* a4, float* a5);
void __cdecl d3_ComputeObjectWorldBounds(float* minBounds, float* maxBounds, char* obj);
int __cdecl d3_ComputeTriangleHeightRange(void* obj, void* a, void* b, void* c, void* d, void* e);
float __cdecl d3_ComputeYawToTarget(char* obj, float* target);
void __cdecl d3_ConvertSurfaceFormat(void* destination, void* dstPalette, void* source, void* srcPalette);
int __cdecl d3_CreateDeviceTexture(int size, int a2, int a3, void** out, unsigned char levels);
void __cdecl d3_CreateEntityFlagPennant(char* e);
char __cdecl d3_CreatePennantAtFlagDummy(char* e, char* o);
void __cdecl d3_CreateRenderVertexBuffers(void);
void __cdecl d3_CreateSceneCameras(void);
void __cdecl d3_CreateSceneRain(int a1);
int __cdecl d3_CreateSceneTexture(char* name, int texSize, char mipFlag, int colorKey, unsigned char flagBit0, unsigned char frameDelay, unsigned int fmtMode, unsigned int palPtr, char noMipmaps);
void __cdecl d3_CreateTextureSurface(char* obj, int b, int c);
char __cdecl d3_DeinitUniverse(int flags);
void __cdecl d3_DestroyActiveSky(void);
void __cdecl d3_DestroyAllEffects(void);
void __cdecl d3_DestroyEffect(char* object);
void __cdecl d3_DestroyEntityWimpelNodes(char* e);
void __cdecl d3_DestroyFloor(char* scene);
void __cdecl d3_DestroySceneRain(void);
void __cdecl d3_DestroySceneSlotObjects(void);
void __cdecl d3_DestroySky(char* owner);
void __cdecl d3_DestroySkyLayer(void);
void __cdecl d3_DestroySkySystem(void);
void __cdecl d3_DestroySunRayObject(char* p);
extern unsigned int d3_DisplayAdapterCount;
extern char d3_DisplaySetupAdapterCombo[];
void __cdecl d3_EncodeTextureFlags(unsigned char *s, unsigned char *p, unsigned char *q);
void __cdecl d3_EndCameraAndUiMode(void);
void __cdecl d3_EndScenePass(void);
float __cdecl d3_EvalHermiteSpline(float p0, float p1, float m0, float m1, float t);
void __cdecl d3_FillFlatTriangleRows(int rows);
void __cdecl d3_FillWaterRegion(unsigned char* regionen, int breite, int x, int y, int alte_region, int neue_region);
char* __cdecl d3_FindAnimByName(const char* name);
char* __cdecl d3_FindEventName(int eventId);
int __cdecl d3_FindFreeSceneContext(void);
char* __cdecl d3_FindFreeSceneEntry(void);
char* __cdecl d3_FindModelByName(char* name);
char* __cdecl d3_FindNearestConquerNode(char* e);
int __cdecl d3_FindNearestPaletteColor(int r, int g, int b);
int __cdecl d3_FindSceneEventId(const char* name);
char* __cdecl d3_FindSceneObjectAtScreenPoint(float a, float b, int flags, int mask);
int __cdecl d3_FindSceneObjectByName(int a1, int flags);
char* __cdecl d3_FindSceneObjectGold(char* o, int flags, char* ptr, char* name);
char* __cdecl d3_FindTextureFrame(int index, char frame);
extern unsigned char d3_FloorMipmapEnabled;
extern int d3_FogColor;
char* __cdecl d3_FormatDisplayMode(int* mode, char* buf);
char __cdecl d3_FormatMeshAssetNames(char* a, char* b, int n, char* da, char* db);
extern int d3_FoundSceneObject;
extern int d3_FrameFaceCount;
extern int d3_FrameVertexCount;
void __cdecl d3_FreeEventGfxSlot(int* s);
void __cdecl d3_FreeOctreeNodes(void);
void __cdecl d3_FreeTable7e1d60(void);
extern float d3_GammaBrightness[3];
extern float d3_GammaContrast[3];
extern float d3_GammaExponent[3];
void __cdecl d3_GenerateEnvironmentTexCoords(char* object, char* mesh);
void __cdecl d3_GetAnimFrameOffset(char* obj, char* data, int idx, int unused, float* out);
int __cdecl d3_GetAnimMemorySize(char* a);
int __cdecl d3_GetAnimSize(char* o);
void * __cdecl d3_GetDefaultParticleColor(void);
int __cdecl d3_GetFloorWaterType(int* g, int x, int y);
int __cdecl d3_GetFormatBpp(int format);
int __cdecl d3_GetMeshMemorySize(char* a);
float __cdecl d3_GetModelRadius(int unused, char* node);
int __cdecl d3_GetObjectVerticalBounds(char* e, float* lo, float* hi);
char* __cdecl d3_GetSceneEntry(int a1);
int __cdecl d3_GetScenePresetCount(unsigned int a);
void* __cdecl d3_GetSceneState(void);
void __cdecl d3_HandleCameraLevelKey(void);
char __cdecl d3_HandleDebugCameraHotkeys(void);
void __cdecl d3_InflateObject(char* object);
void __cdecl d3_InitFloorTileCache(unsigned int count);
void __cdecl d3_InitOctreeTables(void);
void __cdecl d3_InitRenderVertexBuffer(void);
void __cdecl d3_InitSceneObject(char* o);
void __cdecl d3_InitSceneState(int clientId, int sessionParam);
void __cdecl d3_InitSnowMipMaps(void);
void __cdecl d3_InitTextures(unsigned int n, int levels);
void __cdecl d3_InterpolateByteSpan(unsigned char* buf, int x0, int x1, unsigned char c0, unsigned char c1);
char __cdecl d3_InterpolateObjectSlotCallback(int obj, float* slotPos);
void __cdecl d3_InvalidateDeviceResources(void);
void __cdecl d3_InvalidateFloorChunks(char* obj);
char __cdecl d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit);
char __cdecl d3_IsFloorBlockUniform(int* img, int x, int y, int n);
void __cdecl d3_LerpVec3(float* start, float* end, float t, float* out);
int __cdecl d3_LoadFloorTextureMipmaps(char* floor, char* name, int slot);
char* __cdecl d3_LoadObjectAnim(char* path, char* object, char loop);
char __cdecl d3_LoadSavedDisplayConfig(unsigned int* adapter, int* mode);
int __cdecl d3_LoadSceneAndTerrain(void* stream);
char* __cdecl d3_LookupSceneEntry(int id);
int __cdecl d3_MapWaterRangeIndex(char* a, int x, int id, unsigned char tag);
char __cdecl d3_MatchObjectByNameAndPos(char* e, char* obj);
char __cdecl d3_MatchObjectTypeMask(int which, unsigned int flags);
int __cdecl d3_MatchSceneObjectCallback(char* obj, char** state);
void __cdecl d3_MatrixToEulerAngles(float* m, float* e);
void __cdecl d3_MultiplyAffineMatrices(float* a, float* b, float* out);
extern char d3_NegPi[];
void __cdecl d3_NormalizeVector(float* v);
extern char* d3_ObjectListHead;
extern unsigned char d3_OctreePalette[3][0x100];
unsigned int __cdecl d3_PackSurfaceRgb(unsigned int r, unsigned int g, unsigned int b);
int __cdecl d3_PanCameraFromInput(void);
char __cdecl d3_ParseDisplayMode(char* str, int* mode);
int __cdecl d3_PerturbParticleVelocity(float* p, float spread, float* dir, float lift, float* up, float scale);
char __cdecl d3_PickClosestObjectCallback(char* e, char* ctx);
char* __cdecl d3_PickRandomSceneObjectByName(char* name);
void __cdecl d3_PlaceBuildingProxyBoxes(char* name);
void __cdecl d3_PrecacheAllSceneTextures(int flag);
void __cdecl d3_PrecacheTexture(void* texture);
void __cdecl d3_PreloadLowPolyAnims(char* obj, int n, ...);
void __cdecl d3_PresentFrame(void);
void __cdecl d3_ProjectNodeShadows(char* node);
extern float d3_ProjectionDist;
extern float d3_ProjectionScaleY;
void __cdecl d3_PruneEventGfxSlots(void);
extern void * d3_RainVertexBuffer;
extern int d3_RasterHeightParam;
extern int d3_RasterLeftX;
extern int d3_RasterLeftZ;
void __cdecl d3_RasterizeFlatHeightSpan(int z, int dz, int mode, int w, unsigned char* dst);
void __cdecl d3_RasterizeTriangleSpans(int count, int stride, unsigned char flags, int unused, int startY);
void __cdecl d3_RebuildSceneQuadtreeAndLighting(void);
void __cdecl d3_RebuildWorldScene(void);
void __cdecl d3_ReduceOctreeColors(unsigned int limit);
void __cdecl d3_RefreshBuildingPennants(void);
void __cdecl d3_ReleaseAllRenderTextures(void);
void __cdecl d3_ReleaseAllShadowTextures(void);
void __cdecl d3_ReleaseAnim(char* a, char force);
void __cdecl d3_ReleaseGraphicsInterfaces(void);
void __cdecl d3_ReleaseLightSlot(int id);
void __cdecl d3_ReleaseMeshSlotTextures(char* s);
void __cdecl d3_ReleaseRenderVertexBuffer(void);
void __cdecl d3_ReleaseRenderVertexBuffers(void);
void __cdecl d3_ReleaseSceneSlotById(int k);
int __cdecl d3_ReleaseSlot170(int id);
void __cdecl d3_ReleaseTexture(int obj);
void __cdecl d3_ReleaseTextureInterface(char* p);
void __cdecl d3_ReleaseUnusedSceneObjects(void);
void __cdecl d3_ReleaseVertexBufferPtr(void);
char __cdecl d3_ReloadTexture(char* a);
void __cdecl d3_RemoveObjectAnimation(char* o, char* name);
extern void * d3_RenderNodePool;
extern int d3_RenderedFaceCount;
extern int d3_RenderedVertexCount;
void __cdecl d3_ResetActionTimers(void);
void __cdecl d3_ResetFloorTileCache(void);
void __cdecl d3_ResetSceneAuxSlots(void);
void __cdecl d3_ResetWorldSceneState(void);
int __cdecl d3_RestoreDeviceResources(void);
void __cdecl d3_SafeReleaseSceneResource(int resource);
float __cdecl d3_SampleAverageTerrainHeight(float* pos);
char __cdecl d3_SampleHeightmap(float* tex, float* pt, int* outx, int* outy, float* out);
void __cdecl d3_SaveSceneLightingPreset(int idx);
extern float d3_SavedCameraPosZ;
char __cdecl d3_ScaleNodeIntensityCallback(char* p, float* q);
void __cdecl d3_ScaleSurface(void* destination, void* source);
extern float d3_SceneAmbientColorB;
extern float d3_SceneAmbientColorG;
extern char d3_SceneEntries[];
extern int d3_SceneLightingColors[];
extern char d3_SceneObjectSentinel[];
extern char * d3_SceneRenderListHead;
extern int d3_SceneRenderLock;
void __cdecl d3_ScheduleActionTimer(char* owner, int duration, int arg);
char* __cdecl d3_SelectBaseMorphSlot(char* a);
int __cdecl d3_SelectDisplayMode(int count, char* list);
void __cdecl d3_SelectTavernCardTableCity(void);
extern int d3_SelectionBoxActive;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
void __cdecl d3_SetActiveCamera(char* camera);
void __cdecl d3_SetAnimDir(int a);
void __cdecl d3_SetAnimFrame(int object, char* animState, int index);
void __cdecl d3_SetCameraHeightFraction(float t);
void __cdecl d3_SetExteriorLightingDefaults(void);
void __cdecl d3_SetFloorDetailLevel(char* floor, unsigned char level, char update);
void __cdecl d3_SetFloorMipmapping(unsigned char v);
void __cdecl d3_SetFloorRenderFlags(char a, char b);
void __cdecl d3_SetFog(float fog_start, float fog_end, int fog_color);
void __cdecl d3_SetFogRange(float a, float b);
void __cdecl d3_SetGammaParams(float* brightness, float* contrast, float* gamma);
void __cdecl d3_SetIdentityMatrix4x4(float* m);
void __cdecl d3_SetInteriorLightingDefaults(void);
void __cdecl d3_SetNodePositionXYZ(int node, int x, int y, int z);
void __cdecl d3_SetObjectColor(char* obj, char r, char g, char b);
char __cdecl d3_SetObjectColorCallback(char* a, int* v);
void __cdecl d3_SetObjectGreyTint(int a1, int enabled);
void __cdecl d3_SetObjectGroundPosition(char* obj, float* pos);
void __cdecl d3_SetRenderMaterialState(unsigned char alpha, unsigned char flags, int color, unsigned char test, unsigned char cull);
int __cdecl d3_SetSceneLightColor(int* a, int* b, int* c);
void __cdecl d3_SetTextureDir(int a);
void __cdecl d3_SetViewportAndProjection(float fov, float aspect, float width, float height, float x, float y, float znear, float zfar);
void __cdecl d3_SetupLeftEdgeStep(int topIdx, int botIdx);
void __cdecl d3_SetupRightEdgeStep(int topIdx, int botIdx);
void __cdecl d3_Shutdown(void);
void __cdecl d3_ShutdownFinalNoop(void);
void __cdecl d3_ShutdownFloorTileCache(void);
void __cdecl d3_ShutdownFloorTiles(void);
void __cdecl d3_ShutdownNoop(void);
void __cdecl d3_ShutdownSurfaceCache(void);
void __cdecl d3_ShutdownTextures(void);
float __cdecl d3_SignedPlanarAngle(float* a, float* b);
float __cdecl d3_Smoothstep(float lo, float hi, float x);
extern void * d3_SnowVertexBuffer;
int* __cdecl d3_SpawnBlutEffect(int unused, int mode, int v0, int v1, int v2, int v3);
char* __cdecl d3_SpawnCityMapMarker(char* name);
char* __cdecl d3_SpawnCityMarkerObject(char* name);
char* __cdecl d3_SpawnObject(int kind, char* name);
void __cdecl d3_StopCameraFlight(void);
extern int d3_TerrainLayerSurfaceTypes[8];
extern char d3_TerrainSurfaceNames[15][9];
int __cdecl d3_TestCooperativeLevel(void);
extern unsigned int d3_TextureBankCount;
char __cdecl d3_ToggleObjectHighlightCallback(char* a, char on);
char __cdecl d3_ToggleSceneObjFlag(char* e, int flag);
void __cdecl d3_TransformToObjectSpace(char* o, float* v, float* out);
void __cdecl d3_TransposeMatrix4x4(int* src, int* dst);
void __cdecl d3_UnlinkEffect(char* node);
void __cdecl d3_UnlinkFromRenderList(char* node);
void __cdecl d3_UnlinkSkyLayer(char* owner, char* n);
int __cdecl d3_UnlockSurface(void* surface);
int __cdecl d3_UnlockSurfaceHandle(void* obj);
char __cdecl d3_UpdateAnimatedTextures(char* o, unsigned int t);
void __cdecl d3_UpdateBuildingInteriorState(void);
void __cdecl d3_UpdateBuildingView(unsigned char* building, int queryId);
void __cdecl d3_UpdateBuildingWimpelTextures(int idx);
void __cdecl d3_UpdateCameraAtScreenEdges(void);
int __cdecl d3_UpdateCameraController(void);
void __cdecl d3_UpdateCannonAimMatrices(char* obj);
void __cdecl d3_UpdateConquerFlag(int* orderRecord);
void __cdecl d3_UpdateDaylightPhase(char* now);
void __cdecl d3_UpdateFloorLighting(char* a0);
int __cdecl d3_UpdateMineExplosions(void);
void __cdecl d3_UpdateObjectHierarchyLighting(char* a);
void __cdecl d3_UpdateObjectLodAndLighting(char* o);
void __cdecl d3_UpdateObjectLodMesh(void *obj);
void __cdecl d3_UpdateObjectTrackPose(int obj);
void __cdecl d3_UpdateSceneLightFlickers(void);
char __cdecl d3_UpdateSceneObjectAnimCallback(char* o, void* ctx);
unsigned char __cdecl d3_UpdateSceneObjectLodAndBounds(char* o);
void __cdecl d3_UpdateSceneOverlayObjects(void);
void __cdecl d3_UpdateSunRays(char* object);
void __cdecl d3_UpdateTerrainSeasonTextures(void);
void __cdecl d3_UpdateTextureScrollOffsets(unsigned int now);
void __cdecl d3_UpdateViewFrustum(void);
void __cdecl d3_UpdateWeatherAndSkyBlend(void);
extern int d3_ViewportBottom;
extern float d3_ViewportCenterX;
extern float d3_ViewportCenterY;
extern int d3_ViewportRight;
extern float d3_ViewportZNear;
void __cdecl d3_VisitObjectAttachments(int a, int b);
void __cdecl d3_VisitSceneMeshesNoop(void);
extern unsigned char d3_WindowedModeFlag;
void __cdecl d3_WrapEulerAnglesPi(float* a, float* b, float* oa, float* ob);
float __cdecl d3_WrapYawDelta(int left, int right);
void __cdecl d3d_BeginScene(unsigned char fog, int color, unsigned char light);
void __cdecl d3d_CreateSquareTexture(unsigned int size, unsigned int* format, void** surface, void** texture, unsigned int paletteCount, unsigned char* rgb, unsigned int requestedLevels);
extern void * d3d_Device;
extern int d3d_LastResult;
extern char d3d_PresentParams[];
void __cdecl d3d_ReleaseRenderDevice(void);
int __stdcall d3d_SelectDepthPixelFormat(unsigned int* format, unsigned int* selection);
void __cdecl d3d_SetBlendAndAlphaState(char blend, char additive, unsigned int test);
void __cdecl d3d_SetTexturePaletteAndColorKey(unsigned int* desc, void* surface, unsigned int count, unsigned char* rgb);
extern void* d3d_VertexBuffer;
void __cdecl d3e_ReadSceneEvents(void* r);
void __cdecl d3sm_BuildFromTerrain(int* text, int* fmt);
void __cdecl d3sm_Destroy(char* object);
int __cdecl d3sm_GetCellMaterial(int x, int y, int* img);
int __cdecl d3sm_GetSceneSuperMap(char* scene);
unsigned int __cdecl d3snd_AcquireAmbientVoice(int sampleIndex, int* cacheSlot);
void __cdecl d3snd_FreeObjectSoundBanks(void);
void* __cdecl d3snd_GetLastTrackedVoice(void);
void* __cdecl d3snd_GetObjectVoiceStatus(char* sound_obj);
void __cdecl d3snd_PlaySelectedObjectClickSound(void);
void __cdecl d3snd_PlayWorkerOrderVoice(void);
extern float* d3snd_ProbeSinTable;
void __cdecl d3snd_SetVoiceFlag0x10(int* a, int b);
extern int d3snd_SoundEnabled;
void __cdecl d3snd_StopAllAmbientVoices(void);
void __cdecl d3snd_StopAllObjectSounds(void);
extern float d3snd_WindSoundVol;
extern char * d3sndw_SlotStates;
extern char * d3sndw_SlotWaterIds;
extern double dbl_4_0;
extern int dd_ComResult;
void __cdecl dd_DrawLine16(int x, int y, int endX, int endY, unsigned short color);
extern int dd_DriverCount;
char __cdecl dd_LockDrawingBuffer(void);
void __cdecl dd_PresentDrawingBuffer(void);
void __cdecl dd_UnlockDrawingBuffer(void);
int __cdecl ecmd_KillObject(void* objectRef);
extern char g_633438;
extern char g_662d18[];
extern int g_6b8af0;
extern char init_SceneContextIndices[];
extern short io_ActiveCursorY;
extern short io_PolledCursorY;
extern char str_D_develop_Units_d3_d3_d3d_c[];
extern char str_space[];
#endif

#endif
