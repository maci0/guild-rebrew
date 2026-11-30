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
extern char g_1041d80[];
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

void __cdecl d3_UnlinkObject(D3_OBJECT* object);
void __cdecl d3_RemoveObjectFromList(D3_OBJECT* object);
char __cdecl d3_DestroyObject(D3_OBJECT* object);
void __cdecl d3_CleanupObjectDrawData(D3_OBJECT* object);
void __cdecl d3_CleanupObjectAuxSlots(D3_OBJECT* object);

#ifdef REBREW_GOLD
/* Declaration views of the list sentinel and its pointer field at +0x1f4.
 * The sentinel's complete extent and storage owner remain unknown. */
/* ADDRESS: GOLD 0x00fc2700 */
extern char d3_SceneRootSentinel[];
/* ADDRESS: GOLD 0x00fc28f4 */
extern char* d3_SceneRootSentinelTail;
void __cdecl d3_RegisterSceneObject(char* object);
#endif

#ifndef REBREW_SERVER
int __cdecl FindTableEntryIndex(int value, int* p);
int __cdecl PreloadAnim(char*** arg1, char** arg2);
void __cdecl cut_CleanupCombatScene(int dlg);
char __cdecl d3_CollectConquerNode(int node);
char __cdecl d3_DisposeSceneContext(int idx);
char __cdecl d3_InterpolateObjectKeyframe(char* interpObj, unsigned int keyIndex, float keyFraction);
unsigned char __cdecl d3_PickObjectSurfaceUV(float x, float y, int obj, int index, float* outx, float* outy);
short __cdecl d3_ReleaseBackBuffer(void);
char __cdecl d3_ResetGraphicsDevice(void);
void __cdecl d3_SelectShadowTextureFormat(unsigned int minSize, unsigned int maxSize, int unused2, int unused3, char formatFlag, char tryAdditionalModes, int shadowDepth);
void __cdecl d3_SetObjectBasePath(int path);
char __cdecl d3_SetSubObjectVisibleCallback(char* o, char on);
unsigned char __cdecl d3_StepParticleEmitter(void* emitterArg, unsigned int tick);
int __cdecl d3_UpdateCameraFromMouse(void);
int __cdecl d3_UpdateRockDebrisParticles(char* obj, int now);
char __cdecl d3sm_FindNearestValidCell(int grid, int startCol, int startRow, int* outCol, int* outRow);
char __cdecl d3_AccumulateObjectMemorySize(int object, int* state);
char __cdecl d3_CollectEnemyWareNode(char* node, char* entity);
void __cdecl d3_CopyOctreePalette(char* out_palette);
int __cdecl d3_GetSceneMemorySize(int mask, int flags, char keep);
void __cdecl d3_ReadAnimFramePose(int unused, char* obj, int idx, int* a, int* b);
#endif

#ifndef REBREW_SERVER
void __cdecl d3_DispatchBinaryChunks(void* stream, int* table, int kind, void* extra);
void __cdecl d3_ResetMorphExt(char* a, int v);
char __cdecl d3_SetObjectColorBytes(char* object, char* rgb);
char __cdecl d3_SetTextureFormatAndReload(char* a, int v);
#endif

#ifndef REBREW_SERVER
void __cdecl d3_ReparentFackelLights(int x);
char __cdecl d3_UpdateBloodSprayParticles(char* a0, int timeNow);
void __cdecl d3_InitBuildingSceneAnimRates(char* o);
void __cdecl d3_ReleaseTerrainSurfaces(char* o);
#endif

#ifndef REBREW_SERVER
void __cdecl d3snd_PlayNamedSceneSound(char* p);
void __cdecl d3_SaveFloor(void* stream, char* model);
void __cdecl d3_SetSubtreeColor(char* e, unsigned char r, unsigned char g, unsigned char b);
int __cdecl d3_AlignObjectToTerrain(char* self, int arg1, int arg2);
char __cdecl d3_BindAnimTrackNodes(char* obj);
char __cdecl d3_FormatModelVariantName(char* baseName, int altName, int mode, char* key, char* val);
void __cdecl d3_ResetRenderStates(unsigned char* flags);
int __cdecl d3_ResolveSceneObjectProtoId(char* obj);
void __cdecl d3_SetObjectColorRgb(char* p, unsigned char r, unsigned char g, unsigned char b);
#endif

#ifndef REBREW_SERVER
int __cdecl d3snd_SelectVoiceCode(unsigned value, int mode);
void __cdecl d3_ResetMemoryCountFlags(unsigned int flags);
char __cdecl d3_InterpolateSceneFog(unsigned int slotA, unsigned int slotB, float t);
#endif

#ifndef REBREW_SERVER
struct Ent;
char __cdecl d3_ReparentObject(struct Ent* e, struct Ent* parent);
int __cdecl d3_ApplyGammaRamp(void);
void __cdecl d3_SetScaledMaterial(float scale, float* v, unsigned int color, char tint);
void __cdecl d3_SetObjectPosition(char* o, int* v);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
void __cdecl d3snd_StopObjectVoice(char* sound_obj);
#endif

#endif
