#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "Develop/Units/d2.v1/d2_capacity.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/client_types.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/units_storage.h"

#include <math.h>

typedef unsigned char u8;

/* Inferred private view: only the index and 56-byte copy extent are known. */
struct DATENSATZ_KOPIE {
	int index;
	unsigned char unbekannt_04[52];
};

/* The effect node's world matrix sits at 0x18c; the three terms of each
   rotated component pick one matrix column out of it. */
struct D3_CANNON_CAMERA_NODE {
	char pad0[0x18c];
	float worldMatrix[16];
};

/* SIZE 0x10 */
struct offer {
	int id;
	int pad4;
	int kind;
	float val;
};

/* SIZE 0x38 */
struct deal {
	int state;
	int pad4;
	struct offer e[3];
};

typedef struct {
	float f00, f04, f08;
} D2_CANNON_SHOT_PARAM;

typedef struct {
	float x;
	float y;
	float z;
} Vec3;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

/* 0x68 bytes; layout shared with d3_SpawnPhysicsParticle's particle record. */
typedef struct {
	Vec4 cur;    /* 0x00 */
	Vec4 start;  /* 0x10 */
	Vec3 pos;    /* 0x20 */
	float pad2c; /* 0x2c */
	Vec3 origin; /* 0x30 */
	float pad3c; /* 0x3c */
	Vec4 color;  /* 0x40 */
	float area;  /* 0x50 */
	float mass;  /* 0x54 */
	int pad58;   /* 0x58 */
	int active;  /* 0x5c */
	int time;    /* 0x60 */
	int age;     /* 0x64 */
} Particle;

/* Client object that drives one cannon explosion. */
typedef struct {
	Vec3 pos; /* 0x00 */
	float pad0c[6];
	Vec3 dir1; /* 0x24 */
	float pad30;
	Vec3 dir2; /* 0x34 */
	float pad40;
	Vec3 dir3; /* 0x44 */
	float pad50[15];
	int frame0; /* 0x8c */
	int frame1; /* 0x90 */
	int frame2; /* 0x94 */
	float pad98[2];
	int mode; /* 0xa0 */
	float pada4[3];
	int slot0; /* 0xb0 */
	int slot1; /* 0xb4 */
} Emitter;

typedef struct {
	int f0;
	float f4;
	int f8;
	int fc;
} KANONE_HIT_SLOT;
/* SIZE 0x10 */

typedef struct {
	int head0;
	int head4;
	KANONE_HIT_SLOT s[3];
} KANONE_HIT_GROUP;
/* SIZE 0x38 */

#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[2];
	int kind;
	char pad1c[0x28 - 0x1c];
	int focused;
	int highlighted;
	char pad30[0x38 - 0x30];
	int invisible;
	char pad3c[0x40 - 0x3c];
	int owner_form;
	char pad44[0x4c - 0x44];
	int value_05c;
	char pad50[0x5c - 0x50];
	int centered;
	char pad60[0x1c0 - 0x60];
	int flags_1d0;
	char pad1c4[0x2ec - 0x1c4];
} D2_CONTROL_TL;
typedef struct D2_WIN {
	char pad00[0x04];
	short left;
	char pad06[0x26c - 0x06];
	int slot;
	char pad270[0x3c4 - 0x270];
} D2_WIN;
#define KANONE_ELEM_CAP 0x300
#else
#define KANONE_ELEM_CAP d2_ELEMENT_CAPACITY
#endif

int d2_DealSummaryDirty = 0;
/* No code names these 4 bytes of .bss in any client. */
int d2_KanoneUnused1 = 0;
extern int d2_DialogButtonAction, d2_DirtyMaxX, d2_DirtyMaxY, d2_DirtyMinX, d2_DirtyMinY, d2_CurrentElementId,
	d3_ViewportLeft_2, d3_ViewportTop_2, d3_ViewportRight_2, d3_ViewportBottom_2, d3_CurrentContextIndex, d3_ActiveSky,
	d2_ScreenSurface, d2_DialogCloseRequested, main_LoopFlags;
extern int d2_ActiveCannonUiState[8];
extern const float d2_CannonBarrelBasePos[3];
extern const char d3_ZeroRotationVec4[];
extern float d3_ViewportZFar;
extern const float d3_UnitAxisVectors[8];
extern const float d3_BasisUpX;
extern char* gm_CityEntity;
extern const float gm_CannonShotParameters[5][3];

void* memset(void*, int, unsigned int);
int gm_LookupSlot170ByKey(int);
int cm_SendSlotAddNCta(char*);
int MASTER(int, unsigned int);
void gm_SetSlotCallback(int, void*, void*);
void d2_SetOverlayAnimation(int, int);
void sv_ClearObjectSelection(void);
void* d2_CreateFade(int, int, int, int, int, int, int);
void d3_SetViewVolume(float, float, float, float, float, float, float, int, int);
void d3_SelectUniverse(int, char);
void d3sky_Invalidate(char*, char);
void d3_ComputeObjectWorldBounds(float*, float*, char*);
void d3r_World(char*, float*, float*);
char* d3_CreateObject(int, const float*, float*, char*);
int d3t_StartAnimation(char*, char*, int);
int gfx_Clear(void*);
char d3_SetObjectVisible(char*, char);
char d3_SetObjectTreeVisible(int, unsigned char);
void he_SetGfxInfoEnabledByKey(int, int);
void d2_DestroyForm(int);
void d2_ShowStatusBanner(char*);
void d3_SetObjectPosition(void*, float*);
void d3_SetObjectAngle(void*, float*);
void d3_UpdateSceneDetailLevel(int, int);
void d3_PrecacheTextures(int);
#if defined(REBREW_GOLD)
void vMatInverse(int* src, int* dst);
#define TRANSPOSE_MATRIX(out, in) vMatInverse((int*) (in), (int*) (out))
#else
extern void __stdcall D3DXMatrixTranspose(float*, float*);
#define TRANSPOSE_MATRIX D3DXMatrixTranspose
#endif
void d3r_WorldNormal(int, const void*, void*);
int d2_GetControlValue(int);
int d2_SetForm(int, int);
void d2_SetFormVisibility(int, int);
int io_Text(char*, ...);
float gm_CalcArtilleryVolleyCost(int, int, int);
void gm_GetArtilleryLimits(char*, int*, int*);
void d2_SetElementValue(int, ...);
void d2_SetElementEnabled(int, int);
int gm_CanFireCannonShot(char*, int, int, int, int*, int*);
float gm_GetNormalizedWeatherStrength(void);
void d2_SetElementFont(int, int);
void io_sprintf(char*, char*, ...);
int gm_GetSeasonTreasury(char*, unsigned char);
int gm_SendCannonVolleys(
	char* building,
	char* payer,
	unsigned int* firstPayload,
	unsigned int* secondPayload,
	unsigned int* thirdPayload,
	float priority,
	int hpDelta,
	unsigned int goldCost
);
int d3_SpawnPhysicsParticle(Particle* o, Vec3* pos, Vec3* dir, float speed, float b, float a);
int evt_OpenScript(const char* name);
int evt_RunScriptWithCommandline(int h, int a, int b, int c, int d, int e);
int sb_PlayPrioritizedVoice(char* bank, const char* name, int prio, int loop, int pan, int vol, int a);
int d2_CreateElement(int x, int y, int resourceId);
#if defined(REBREW_GOLD)
void d2_PositionControl(short x, short y, int id);
int d2_AddElementToWindow(short x, short y, int image, int window);
int d2_LoadForm(short x, short y, char* name);
#else
void d2_PositionControl(int x, int y, int id);
int d2_AddElementToWindow(int x, int y, int image, int win);
int d2_LoadForm(int x, int y, char* text);
#endif
void d2_CenterForm(int k, int flags);
void d2_SetValueGaugeLabel(int id, int value);
void d2_SetValueGaugeStepLabels(int slot, int n, ...);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);

int d2_OnKanoneSlotUpdate(struct DATENSATZ_KOPIE* datensatz);
void d2_UpdateKanoneCamera(char* o, float dt);
void d3_UpdateCannonAimCamera(D2_CANNON_STATE* o);
void d3_UpdateCannonAimMatrices(char* obj);
int d2_CheckKanoneFireInput(D2_CANNON_STATE* o);
void d2_UpdateDealSummaryLog(char* w);
void d2_UpdateKanoneDialog(char* obj, D2_CANNON_STATE* panel, char* cannon);
float d2_CalcKanoneProgress(float* a);
void d2_SwitchKanoneMode(int obj, D2_CANNON_STATE* state, int res, int selectedIndex, int loopMask);
void d2_FireKanone(Emitter* emitter, char* building);
void d2_ResetKanoneHitTable(void);
void d2_CreateCannonControls(D2_CANNON_STATE* w, int cannon);

static const float flt_quarter_pi = 0.7853982f;
static const float flt_neg_twelfth_pi = -0.2617994f;
/* Limits of the barrel pitch, in radians. */
static const float d3_CannonPitchMin = -0.61086524f;
static const float d3_CannonPitchMax = 0.78539819f;
static const float d3_CannonPitchRest = 0.0f;
extern const float flt_7874_0;

#define KANONE_TBL_START ((int) d2_TemplatePool.d2_Forms + 0x1a0)
#define KANONE_TBL_END (KANONE_TBL_START + 48 * KANONE_TBL_STRIDE)
#if defined(REBREW_GOLD)
#define KANONE_TBL_STRIDE 0x2ac
#else
#define KANONE_TBL_STRIDE 0x2bc
#endif

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define VEC_SCALE(out, v, scale)                                                                                       \
	(out).x = (v).x * (scale);                                                                                         \
	(out).y = (v).y * (scale);                                                                                         \
	(out).z = (v).z * (scale)

#define VEC_ADD(out, a, b)                                                                                             \
	(out).x = (a).x + (b).x;                                                                                           \
	(out).y = (a).y + (b).y;                                                                                           \
	(out).z = (a).z + (b).z

__inline static void vec_scale(float* d, const float* a, float s)
{
	d[0] = s * a[0];
	d[1] = s * a[1];
	d[2] = s * a[2];
}

__inline static void vec_add(float* d, const float* b)
{
	d[0] += b[0];
	d[1] += b[1];
	d[2] += b[2];
}

/* ADDRESS: GOLDTL 0x00586bd0 */
/* ADDRESS: GOLDDETL 0x0056c890 */
/* ADDRESS: GOLDDE 0x0057e230 */
/* ADDRESS: GOLD 0x0057e4f0 */
int d2_OnKanoneSlotUpdate(struct DATENSATZ_KOPIE* datensatz)
{
	if (datensatz == 0) {
		return 0;
	}
	if (datensatz->index < 0 || datensatz->index >= 3) {
		return 0;
	}
	((struct DATENSATZ_KOPIE*) d2_kanone_Storage.d2_KanoneHitTable)[datensatz->index] = *datensatz;
	d2_DealSummaryDirty = 1;
	return 1;
}

/* ADDRESS: GOLDTL 0x00586c10 */
/* ADDRESS: GOLDDETL 0x0056c8d0 */
/* ADDRESS: GOLDDE 0x0057e270 */
void d2_RunKanoneUI(BUILDING_RECORD* obj)
{
	int flags;
	int tbl;
	int count;
	float v[4];
	unsigned int elapsedTicks;
	int saved[4];
	int g28;
	float p[4];
	int S[57];
	D2_CANNON_STATE* S_record = (D2_CANNON_STATE*) S;
	float f0[4];
	float f1[4];
	unsigned short idx[KANONE_ELEM_CAP];
	char* res;
	char* sp;
	int id;
	int i;
	int* g;
	float dt;

	flags = hud_State.main_LoopFlags;
	*(u8*) ((int) &control_QueueBuffers.ctr_KeyDown + 0x2f) = 0;
	memset(S, 0, sizeof(S));
	flags |= 0x80;
	S_record->prev_frame_tick.s32 = gm_GameTicks;
	if (obj->scene_object.s32 == 0) {
		return;
	}

	res = (char*) gm_LookupSlot170ByKey(obj->entity_id.s32);
	if (res == 0) {
		id = cm_SendSlotAddNCta((char*) obj);
		if (id != -1) {
			do {
				i = cm_GetCommandStatus(id);
				if (i == 0) {
					MASTER(i, 0x20007);
				}
			} while (i == 0);
		}
		res = (char*) gm_LookupSlot170ByKey(obj->entity_id.s32);
		if (res == 0) {
			return;
		}
	}

	gm_SetSlotCallback(
		obj->entity_id.s32,
		(void*) d2_OnKanoneSlotUpdate,
		(void*) ((int) d2_kanone_Storage.d2_KanoneState)
	);
	flags = (flags & 0xffffdef7) | 0x10000;
	g = (int*) d3_ActiveCamera;
	p[0] = *(float*) ((char*) g + 0x4c);
	p[1] = *(float*) ((char*) g + 0x50);
	p[2] = *(float*) ((char*) g + 0x54);
	v[0] = *(float*) ((char*) g + 0x84);
	v[1] = *(float*) ((char*) g + 0x88);
	v[2] = *(float*) ((char*) g + 0x8c);
	saved[2] = d2_BoundsBlock.d2_DirtyMinX;
	saved[0] = d2_BoundsBlock.d2_DirtyMaxX;
	saved[1] = d2_BoundsBlock.d2_DirtyMaxY;
	saved[3] = d2_BoundsBlock.d2_DirtyMinY;
	g28 = d3_CurrentContextIndex;

	d2_SetOverlayAnimation(0, 0);
	sv_ClearObjectSelection();
	ResetDisplayCounters();
	d2_ResetUiInputAndBounds();
	d2_InsideBuildingActive.active = 0;
	d2_mouse_TailRegistry.d2_HoverTextBuffer[0] = 0;
	sp = d2_CreateFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		((int) "BLACK"),
		0x5a,
		1
	);
	while (!(*(u8*) sp & 4)) {
		MASTER(0, flags | 0x100);
	}

	count = 0;
	for (tbl = KANONE_TBL_START; tbl < KANONE_TBL_END; tbl += KANONE_TBL_STRIDE) {
		if (*(int*) (tbl - 0x10) == 0) {
			continue;
		}
		if (*(int*) tbl == 0) {
			continue;
		}
		for (id = 0; id < KANONE_ELEM_CAP; id++) {
			if (((D2_CONTROL_TL*) d2_GuiElementTable)[id].kind == 0) {
				continue;
			}
			if (((D2_CONTROL_TL*) d2_GuiElementTable)[id].owner_form != tbl - 0x1a0) {
				continue;
			}
			if (((D2_CONTROL_TL*) d2_GuiElementTable)[id].invisible != 0) {
				continue;
			}
			idx[count++] = id;
			((D2_CONTROL_TL*) d2_GuiElementTable)[id].invisible = 1;
		}
	}

	d3_SetViewVolume(
		d2_ViewportWidth,
		(float) (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - 150.0f,
		0.0f,
		75.0f,
		d3_SceneCtxData.d3_ViewportZNear,
		d3_ViewportZFar,
		d3_FrameDepthBuffers.d3_ProjectionDist,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
	);
	i = 0;
	d2_BoundsBlock.d2_DirtyMinX = 0;
	d2_BoundsBlock.d2_DirtyMaxX = d2_ViewportWidth;
	d2_BoundsBlock.d2_DirtyMaxY = 0x4b;
	d2_BoundsBlock.d2_DirtyMinY = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - 0x4b;
	d2_UpdateHudVisibility(0);
	g = (int*) d3_ActiveCamera;
	p[0] = *(float*) ((char*) g + 0x4c);
	p[1] = *(float*) ((char*) g + 0x50);
	p[2] = *(float*) ((char*) g + 0x54);
	v[0] = *(float*) ((char*) g + 0x84);
	v[1] = *(float*) ((char*) g + 0x88);
	v[2] = *(float*) ((char*) g + 0x8c);
	d3_SelectUniverse(0, 0);
	if (d3_ActiveSky != 0) {
		d3sky_Invalidate((char*) d3_ActiveSky, 1);
	}

	d3_ComputeObjectWorldBounds(f0, f1, (char*) obj->scene_object.s32);
	if (d2_ActiveCannonUiState[0] != obj->entity_id.s32) {
		d2_ActiveCannonUiState[0] = obj->entity_id.s32;
		d2_ActiveCannonUiState[5] = 0;
		d2_ActiveCannonUiState[6] = 0;
		d2_ActiveCannonUiState[7] = 0;
		d2_ActiveCannonUiState[2] = *(int*) &v[0];
		d2_ActiveCannonUiState[3] = *(int*) &v[1];
		d2_ActiveCannonUiState[4] = *(int*) &v[2];
	}

	d3r_World((char*) obj->scene_object.s32, (float*) (obj->scene_object.p + 0x4c), (float*) S);
	dt = (f1[1] - f0[1]) * 0.800000012f;
	S_record->pitch.s32 = d2_ActiveCannonUiState[2];
	S_record->yaw.s32 = d2_ActiveCannonUiState[3];
	S_record->roll.s32 = d2_ActiveCannonUiState[4];
	S_record->pos_y += dt;
	{
		float anchor[3];
		anchor[1] = S_record->yaw.f32;
		anchor[2] = S_record->roll.f32;
		anchor[0] = 0.0f;
		S_record->carriage_obj = d3_CreateObject(0, d3_ZeroVec4, anchor, (char*) "KANONE_UNTERBAU_Aa");
	}
	*(char**) ((char*) S + 0x8c) = d3_CreateObject(
		(int) S_record->carriage_obj,
		d3_ZeroVec4,
		(float*) ((int) d3_ZeroRotationVec4),
		(char*) "KANONE_ROHR_Aa"
	);
	S_record->barrel_double_obj.p = d3_CreateObject(
		(int) S_record->carriage_obj,
		d3_ZeroVec4,
		(float*) ((int) d3_ZeroRotationVec4),
		(char*) "KANONE_DOPPEL_ROHR_Aa"
	);
	S_record->barrel_triple_obj.p = d3_CreateObject(
		(int) S_record->carriage_obj,
		d3_ZeroVec4,
		(float*) ((int) d3_ZeroRotationVec4),
		(char*) "KANONE_DREIFACH_ROHR_Aa"
	);
	S_record->barrel_mode = d2_ActiveCannonUiState[7];
	S_record->zoom_factor = 0.0f;
	d3_SetObjectPosition(S_record->carriage_obj, (float*) S);
	d3_SetObjectAngle(S_record->carriage_obj, (float*) ((char*) S + 0x10));
	S_record->pennant_obj = d3_CreateObject(
		(int) S_record->carriage_obj,
		(float*) ((int) d2_CannonBarrelBasePos),
		(float*) ((int) d3_ZeroRotationVec4),
		(char*) "AO_KANONE_WIMPEL_Aa"
	);
	d3t_StartAnimation(S_record->pennant_obj, (char*) "_ADDON\\AO_KANONE_WIMPEL_Aa.baf", 1);
#if defined(REBREW_GOLD)
	*(u8*) (S_record->pennant_obj + 0x212) = (((u8) (S_record->pennant_obj)[0x212] & 0xf7) | 4);
	*(u8*) (S_record->pennant_obj + 0x212) |= 0x40;
	*(u8*) (S_record->pennant_obj + 0x211) &= 0xfd;
#else
	*(u8*) (S_record->pennant_obj + 0x216) = (((u8) (S_record->pennant_obj)[0x216] & 0xfd) | 1);
	*(u8*) (S_record->pennant_obj + 0x216) |= 0x10;
	*(u8*) (S_record->pennant_obj + 0x214) &= 0x7f;
#endif
	gfx_Clear((void*) d2_ScreenSurface);
	MASTER(0, 0x86);
	gfx_Clear((void*) d2_ScreenSurface);
	d2_DestroyFade(sp);

	sp = d2_CreateFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		((int) "BLACK"),
		0x5a,
		0xa
	);
	d2_CreateCannonControls(S_record, (int) res);
	d2_UpdateKanoneDialog((char*) obj, S_record, res);
	if (S_record->barrel_mode > S_record->max_barrel_mode) {
		S_record->barrel_mode = S_record->max_barrel_mode;
	}
	for (i = 0; i < 3; i++) {
		d3_SetObjectVisible(*(char**) ((char*) S + 0x8c + i * 4), 0);
	}
	d3_SetObjectVisible(*(char**) ((char*) S + 0x8c + S_record->barrel_mode * 4), 1);
	d3_SetObjectTreeVisible(obj->scene_object.s32, 0);
	he_SetGfxInfoEnabledByKey(obj->scene_object.s32, 0);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	d3_UpdateCannonAimMatrices((char*) S);
	*(int*) (d2_kanone_Storage.d2_KanoneHitTable + 0x70) = -1;
	*(int*) (d2_kanone_Storage.d2_KanoneHitTable + 0x38) = -1;
	*(int*) (d2_kanone_Storage.d2_KanoneHitTable + 0x0) = -1;
	while (MASTER((int) d2_RunKanoneUI, 0x2656c7)) {
		d2_UpdateHudVisibility(0);
		S_record->cur_frame_tick.u32 = gm_GameTicks;
		elapsedTicks = S_record->cur_frame_tick.u32 - S_record->prev_frame_tick.u32;
		dt = (float) elapsedTicks * 0.013513514f;
		if (*(int*) (res + 4) == 0 &&
			((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
			 (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == S_record->close_button_id))) {
			d2_DialogCloseRequested = 1;
		}
		else {
			d2_UpdateKanoneCamera((char*) S, dt);
			d3_UpdateCannonAimCamera(S_record);
			d2_UpdateKanoneDialog((char*) obj, S_record, res);
			d2_UpdateDealSummaryLog((char*) S);
			if (*(int*) (res + 4) == 0) {
				if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
					if (d2_CurrentElementId == S_record->single_barrel_btn_id) {
						d2_SwitchKanoneMode((int) obj, S_record, (int) res, 0, 0x2656c7);
					}
					else if (d2_CurrentElementId == S_record->double_barrel_btn_id) {
						d2_SwitchKanoneMode((int) obj, S_record, (int) res, 1, 0x2656c7);
					}
					else if (d2_CurrentElementId == S_record->triple_barrel_btn_id) {
						d2_SwitchKanoneMode((int) obj, S_record, (int) res, 2, 0x2656c7);
					}
				}
				if (*(int*) (res + 4) == 0 && d2_CheckKanoneFireInput(S_record)) {
					d2_FireKanone((Emitter*) S, (char*) obj);
					*(int*) (d2_kanone_Storage.d2_KanoneHitTable + 0x70) = -1;
					*(int*) (d2_kanone_Storage.d2_KanoneHitTable + 0x38) = -1;
					*(int*) (d2_kanone_Storage.d2_KanoneHitTable + 0x0) = -1;
				}
			}
		}
		S_record->prev_frame_tick.s32 = S_record->cur_frame_tick.s32;
	}

	d2_ShowStatusBanner("");
	sp = d2_CreateFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		((int) "BLACK"),
		0x5a,
		1
	);
	while (!(*(u8*) sp & 4)) {
		MASTER(0, flags);
	}
	d2_DestroyForm(S_record->bottom_form_id);
	d2_DestroyForm(S_record->top_form_id);
	d2_DestroyForm(S_record->result_form_id);
	d2_DestroyElement(S_record->top_frame_elem_id);
	d2_DestroyElement(S_record->bottom_frame_elem_id);
	if (S_record->barrel_single_obj != 0) {
		d3_KillObject((D3_OBJECT*) S_record->barrel_single_obj);
	}
	if (S_record->barrel_double_obj.s32 != 0) {
		d3_KillObject((D3_OBJECT*) S_record->barrel_double_obj.s32);
	}
	if (S_record->barrel_triple_obj.s32 != 0) {
		d3_KillObject((D3_OBJECT*) S_record->barrel_triple_obj.s32);
	}
	if (S_record->pennant_obj != 0) {
		d3_KillObject((D3_OBJECT*) S_record->pennant_obj);
	}
	if (S_record->carriage_obj != 0) {
		d3_KillObject((D3_OBJECT*) S_record->carriage_obj);
	}
	d3_SetObjectTreeVisible(obj->scene_object.s32, 1);
	he_SetGfxInfoEnabledByKey(obj->scene_object.s32, 1);
	for (i = 0; i < count; i++) {
		((D2_CONTROL_TL*) d2_GuiElementTable)[idx[i]].invisible = 0;
	}
	d3_SetViewVolume(
		(d3_ViewportRight_2 - d3_ViewportLeft_2),
		(d3_ViewportBottom_2 - d3_ViewportTop_2),
		d3_ViewportLeft_2,
		d3_ViewportTop_2,
		d3_SceneCtxData.d3_ViewportZNear,
		d3_ViewportZFar,
		d3_FrameDepthBuffers.d3_ProjectionDist,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight))
	);
	d2_BoundsBlock.d2_DirtyMinX = saved[2];
	d2_BoundsBlock.d2_DirtyMaxX = saved[0];
	d2_BoundsBlock.d2_DirtyMaxY = saved[1];
	d2_BoundsBlock.d2_DirtyMinY = saved[3];
	d2_UpdateHudVisibility(1);
	d2_RestoreHudPanels();
	d3_SelectUniverse(g28, 0);
	if (d3_ActiveSky != 0) {
		d3sky_Invalidate((char*) d3_ActiveSky, 1);
	}
	d3_SetObjectPosition((char*) d3_ActiveCamera, p);
	d3_SetObjectAngle((char*) d3_ActiveCamera, v);
	d3_UpdateSceneDetailLevel((int) d3_CurrentFloor, 0);
	d3_PrecacheTextures(1);
	d2_DestroyFade(sp);
	d2_CreateFade(
		0,
		0,
		d2_ViewportWidth,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)),
		((int) "BLACK"),
		0x5a,
		0xa
	);
	gm_SetSlotCallback(obj->entity_id.s32, 0, 0);
}

/* ADDRESS: GOLDTL 0x005875c0 */
/* ADDRESS: GOLDDETL 0x0056d280 */
/* ADDRESS: GOLDDE 0x0057ec40 */
void d2_UpdateKanoneCamera(char* o, float dt)
{
	int drow;
	int dcol;
	int v;
	int h;
	float pitch;
#ifdef REBREW_GOLD
	short cursor_y;
	short screen_h;
#endif

	v = 0;
	h = 0;
	if (*(int*) (o + 0x7c) != 0) {
		return;
	}
	if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x18)) != 0) {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) + dt * 0.8f;
	}
	else {
		*(float*) (o + 0x20) = *(float*) (o + 0x20) - dt * 1.6f;
	}
	*(float*) (o + 0x20) = (*(float*) (o + 0x20) > 1.0f ? 1.0f : *(float*) (o + 0x20)) > 0.0f
							   ? (*(float*) (o + 0x20) > 1.0f ? 1.0f : *(float*) (o + 0x20))
							   : 0.0f;
#ifdef REBREW_GOLD
	cursor_y = *(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2);
	screen_h = *(volatile short*) (&d2_BoundsBlock.d2_ScreenHeight);
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0) {
		if (cursor_y < 0x50) {
			goto reset_drag;
		}
		if (cursor_y > screen_h - 0x50) {
#else
	if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x10)) != 0) {
		if ((*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) < 0x50) {
			goto reset_drag;
		}
		if ((*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) >
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - 0x50) {
#endif
		reset_drag:
			*(int*) (o + 0x88) = 0;
			goto tail;
		}
		if (*(int*) (o + 0x88) == 0) {
			*(int*) (o + 0x80) = io_MouseTable.io_ActiveCursorX;
			*(int*) (o + 0x84) = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
			*(int*) (o + 0x88) = 1;
			*(float*) (o + 0x60) = 0;
			*(float*) (o + 0x5c) = 0;
			*(float*) (o + 0x58) = 0;
			*(float*) (o + 0x54) = 0;
			goto tail;
		}
	}
	else if (*(int*) (o + 0x88) == 1) {
		*(int*) (o + 0x88) = 0;
		goto tail;
	}
	if (*(int*) (o + 0x88) == 1) {
		drow = io_MouseTable.io_ActiveCursorX - *(int*) (o + 0x80);
		dcol = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) - *(int*) (o + 0x84);
		*(int*) (o + 0x80) = io_MouseTable.io_ActiveCursorX;
		pitch = *(float*) (o + 0x10) - (float) dcol * 0.008333334f;
		*(int*) (o + 0x84) = (*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2));
		*(float*) (o + 0x10) = pitch;
		*(float*) (o + 0x14) = *(float*) (o + 0x14) - (float) drow * 0.011111111f;
		goto tail;
	}

#ifdef REBREW_GOLD
	if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0xc8)) != 0 || cursor_y <= 5) {
		v = 1;
	}
	if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0xd0)) != 0 || cursor_y >= screen_h - 5) {
#else
	if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0xc8)) != 0 ||
		(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) <= 5) {
		v = 1;
	}
	if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0xd0)) != 0 ||
		(*(short*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x2)) >=
			(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - 5) {
#endif
		v--;
	}
	if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0xcb)) != 0 || io_MouseTable.io_ActiveCursorX <= 5) {
		h = 1;
	}
	if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0xcd)) != 0 ||
		io_MouseTable.io_ActiveCursorX >= d2_ViewportWidth - 10) {
		h--;
	}
	if (*(float*) (o + 0x54) != 0.0f) {
		if (h == 0) {
			if (*(float*) (o + 0x54) < 0.0f) {
				*(float*) (o + 0x54) = *(float*) (o + 0x54) + dt * 0.8f;
				*(float*) (o + 0x54) = *(float*) (o + 0x54) < 0.0f ? *(float*) (o + 0x54) : 0.0f;
			}
			else {
				*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * 0.8f;
				*(float*) (o + 0x54) = *(float*) (o + 0x54) > 0.0f ? *(float*) (o + 0x54) : 0.0f;
			}
			goto h_set;
		}
	}
	else if (h == 0) {
		goto h_end;
	}
	if (h > 0) {
		if (*(float*) (o + 0x54) < 0.0f) {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) + dt * 0.8f;
		}
		else {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) + dt * 0.25f;
		}
		*(float*) (o + 0x54) = MIN(*(float*) (o + 0x54), 1.0f);
	}
	else {
		if (*(float*) (o + 0x54) > 0.0f) {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * 0.8f;
		}
		else {
			*(float*) (o + 0x54) = *(float*) (o + 0x54) - dt * 0.25f;
		}
		*(float*) (o + 0x54) = *(float*) (o + 0x54) > -1.0f ? *(float*) (o + 0x54) : -1.0f;
	}
h_set:
	*(float*) (o + 0x5c) = dt * *(float*) (o + 0x54) * 1.5f;
h_end:
	if (*(float*) (o + 0x58) != 0.0f) {
		if (v == 0) {
			if (*(float*) (o + 0x58) < 0.0f) {
				*(float*) (o + 0x58) = *(float*) (o + 0x58) + dt * 0.8f;
				*(float*) (o + 0x58) = *(float*) (o + 0x58) < 0.0f ? *(float*) (o + 0x58) : 0.0f;
			}
			else {
				*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * 0.8f;
				*(float*) (o + 0x58) = *(float*) (o + 0x58) > 0.0f ? *(float*) (o + 0x58) : 0.0f;
			}
			goto v_set;
		}
	}
	else if (v == 0) {
		goto v_end;
	}
	if (v > 0) {
		if (*(float*) (o + 0x58) < 0.0f) {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) + dt * 0.8f;
		}
		else {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) + dt * 0.25f;
		}
		*(float*) (o + 0x58) = MIN(*(float*) (o + 0x58), 1.0f);
	}
	else {
		if (*(float*) (o + 0x58) > 0.0f) {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * 0.8f;
		}
		else {
			*(float*) (o + 0x58) = *(float*) (o + 0x58) - dt * 0.25f;
		}
		*(float*) (o + 0x58) = *(float*) (o + 0x58) > -1.0f ? *(float*) (o + 0x58) : -1.0f;
	}
v_set:
	*(float*) (o + 0x60) = dt * *(float*) (o + 0x58) * 0.8f;
v_end:
	*(float*) (o + 0x10) = *(float*) (o + 0x60) + *(float*) (o + 0x10);
	*(float*) (o + 0x14) = *(float*) (o + 0x5c) + *(float*) (o + 0x14);

tail:
	if (*(float*) (o + 0x10) < flt_neg_twelfth_pi || *(float*) (o + 0x10) > flt_quarter_pi) {
		*(float*) (o + 0x10) = MIN(MAX(*(float*) (o + 0x10), flt_neg_twelfth_pi), flt_quarter_pi);
		*(float*) (o + 0x58) = 0;
	}
	*(float*) (o + 0x14) = fmod(*(float*) (o + 0x14), 6.2831855f);
}

/* ADDRESS: GOLDTL 0x00587a50 */
/* ADDRESS: GOLDDETL 0x0056d710 */
/* ADDRESS: GOLDDE 0x0057f0e0 */
void d3_UpdateCannonAimCamera(D2_CANNON_STATE* o)
{
	float delta[4];
	float pos[4];
	float f;
	float d1;
	float iv_scale;
	float u;
	int i;
	const float* base = d2_CannonBarrelBasePos;

	{
		float rot[4];
		void** p;

		rot[1] = o->yaw.f32;
		rot[2] = 0.0f;
		rot[0] = 0.0f;
		d3_SetObjectAngle(o->carriage_obj, rot);

		rot[0] = o->pitch.f32;
		rot[2] = 0.0f;
		rot[1] = 0.0f;
		p = (void**) &o->barrel_single_obj;
		i = 3;
		do {
			d3_SetObjectAngle(*p, rot);
			p++;
			i--;
		} while (i);
	}

	{
		float rot[4] = {0.0f, 0.0f, 0.0f};
		float m[16];
		void* c;

		c = d3_GetDefaultParticleColor();
		TRANSPOSE_MATRIX(m, ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix);
		rot[1] = vGetYAngleBetween((int) d3_UnitAxisVectors, (int) c) - 1.5707964f - o->yaw.f32;
		rot[0] = rot[2] = 0.0f;
		d3_SetObjectAngle(o->pennant_obj, rot);
	}

	if (o->recoil_active == 0) {
		d3_UpdateCannonAimMatrices((char*) o);
	}

	{
		float v[4];

		pos[0] = ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[0] * d3_UnitAxisVectors[0] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[4] * d3_UnitAxisVectors[1] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[8] * d3_UnitAxisVectors[2];
		pos[1] = ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[1] * d3_UnitAxisVectors[0] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[5] * d3_UnitAxisVectors[1] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[9] * d3_UnitAxisVectors[2];
		pos[2] = ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[2] * d3_UnitAxisVectors[0] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[6] * d3_UnitAxisVectors[1] +
				 ((struct D3_CANNON_CAMERA_NODE*) o->carriage_obj)->worldMatrix[10] * d3_UnitAxisVectors[2];
		vNormalize(pos);

		v[0] = pos[0] * 30.0f;
		v[1] = pos[1] * 30.0f;
		v[2] = pos[2] * 30.0f;
		pos[0] = o->pitch.f32;
		pos[1] = o->yaw.f32;
		pos[2] = o->roll.f32;
		v[0] = o->pos_x - v[0];
		v[1] = o->pos_y - v[1];
		v[2] = o->pos_z - v[2];
		v[1] = v[1] + 20.0f;

		d1 = (pos[0] - d3_CannonPitchMin) / (d3_CannonPitchMax - d3_CannonPitchMin);
		f = (pos[0] - flt_neg_twelfth_pi) / (flt_quarter_pi - flt_neg_twelfth_pi);
		iv_scale = (float) d2_GetControlValue(o->powder_gauge_id) * 0.01f;
		u = (0.5f - 0.25f * iv_scale) * f;
		v[1] = (u * o->zoom_factor + d1) * 30.0f + v[1];
		u = 1.0f - o->zoom_factor;
		u = (float) sqrt(u) * 0.3f + u * 0.7f;
		u = u + iv_scale * o->zoom_factor * 0.5f;
		pos[0] = u * (d3_CannonPitchRest - d3_CannonPitchMin) * f + d3_CannonPitchMin;

		delta[0] = o->aim_dir_x;
		delta[1] = o->aim_dir_y;
		delta[2] = o->aim_dir_z;
		vec_scale(delta, delta, (f * ((iv_scale * f * 0.5f + 1.0f) * 1450.0f) + 50.0f) * o->zoom_factor);
		v[0] = delta[0] + v[0];
		v[1] = delta[1] + v[1];
		v[2] = delta[2] + v[2];
		d3_SetObjectPosition(d3_ActiveCamera, v);
		d3_SetObjectAngle(d3_ActiveCamera, pos);
	}

	if (o->recoil_active == 0) {
		d3_UpdateCannonAimMatrices((char*) o);
	}
	if (o->recoil_active != 0) {
		if (o->recoil_start_tick.u32 + 0x54 <= o->cur_frame_tick.u32) {
			o->recoil_start_tick.s32 = o->recoil_active = 0;
			d3_SetObjectPosition(o->pennant_obj, (float*) base);
		}
		else {
			float w[4];

			if (o->recoil_start_tick.u32 + 4 > o->cur_frame_tick.u32) {
				f = (float) (o->cur_frame_tick.u32 - o->recoil_start_tick.u32) * 0.25f;
			}
			else {
				u = 1.0f - (float) (o->cur_frame_tick.u32 - o->recoil_start_tick.u32 - 4) * 0.0125f;
				f = u * u;
			}
			pos[0] = o->aim_dir_x;
			pos[2] = o->aim_dir_z;
			pos[1] = 0.0f;
			vNormalize(pos);
			u = 1.0f;
			if (o->pitch.f32 > 0.0f) {
				u = 1.0f - o->pitch.f32 / d3_CannonPitchMax;
			}
			pos[0] = (float) (u * f * 50.0f) * pos[0];
			pos[1] = (float) (u * f * 50.0f) * pos[1];
			pos[2] = (float) (u * f * 50.0f) * pos[2];
			pos[0] = o->pos_x - pos[0];
			pos[1] = o->pos_y - pos[1];
			pos[2] = o->pos_z - pos[2];
			d3_SetObjectPosition(o->carriage_obj, pos);
			w[0] = d3_UnitAxisVectors[0];
			w[1] = d3_UnitAxisVectors[1];
			w[2] = d3_UnitAxisVectors[2];
			w[0] = (float) (u * f * 50.0f) * w[0];
			w[1] = (float) (u * f * 50.0f) * w[1];
			w[2] = (float) (u * f * 50.0f) * w[2];
			vec_add(w, base);
			d3_SetObjectPosition(o->pennant_obj, w);
			return;
		}
	}
	d3_SetObjectPosition(o->carriage_obj, (float*) o);
}

/* ADDRESS: GOLDDETL 0x0056dc00 */
/* ADDRESS: GOLDDE 0x0057f5d0 */
void d3_UpdateCannonAimMatrices(char* obj)
{
	d3r_WorldNormal(*(int*) (obj + 0x8c), d3_UnitAxisVectors, obj + 0x24);
	d3r_WorldNormal(*(int*) (obj + 0x8c), &d3_BasisUpX, obj + 0x44);
	d3r_WorldNormal(*(int*) (obj + 0x8c), (d3_UnitAxisVectors + 4), obj + 0x34);
}

/* ADDRESS: GOLDDETL 0x0056dc50 */
/* ADDRESS: GOLDDE 0x0057f620 */
int d2_CheckKanoneFireInput(D2_CANNON_STATE* o)
{
	if (o->recoil_active == 0 && !(o->zoom_factor > 0.01f)) {
		if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == o->fire_button_id) {
			(*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x32)) = 0;
			o->recoil_start_tick.s32 = o->cur_frame_tick.s32;
			o->recoil_active = 1;
			return 1;
		}
		if ((*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x32)) != 0) {
			(*(char*) ((char*) control_QueueBuffers.ctr_KeyDown + 0x32)) = 0;
			o->recoil_start_tick.s32 = o->cur_frame_tick.s32;
			o->recoil_active = 1;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0056dcc0 */
/* ADDRESS: GOLDDE 0x0057f690 */
void d2_UpdateDealSummaryLog(char* w)
{
	int i;
	int cnt;
	BUILDING_RECORD* o;
	int j;
	int msg;

	cnt = 0;
	if (*(unsigned int*) (w + 0x70) + 0x15e > gm_GameTicks) {
		return;
	}
	*(unsigned int*) (w + 0x70) = gm_GameTicks;
	d2_SetForm(*(int*) (w + 0x74), 0);
	for (i = 0; i < 3; i++) {
		if (((struct deal*) d2_kanone_Storage.d2_KanoneHitTable)[i].state != i) {
			continue;
		}
		d2_DealSummaryDirty = 1;
		for (j = 0; j < 3; j++) {
			gm_FindById((void**) (&o), 0, 0, ((struct deal*) d2_kanone_Storage.d2_KanoneHitTable)[i].e[j].id);
			if (o == 0) {
				break;
			}
			msg = 0x4071;
			if (((struct deal*) d2_kanone_Storage.d2_KanoneHitTable)[i].e[j].kind == 1) {
				msg = 0x4073;
				if (!(((struct deal*) d2_kanone_Storage.d2_KanoneHitTable)[i].e[j].val > 25.0f)) {
					msg = 0x4072;
				}
			}
			if (j != 0) {
				io_Text((char*) ((int) "$A"));
			}
			else {
				io_Text((char*) ((int) "$C"));
			}
			if (o->slot_index.u16 != 0xffff &&
				&((ENTITY_RECORD*) spiel_ActorSlots.gm_EntitySlotTable)[o->slot_index.u16] !=
					((ENTITY_RECORD*) gm_CityEntity)) {
				io_Text((char*) (0x406d), o->slot_index.u16, o, msg);
			}
			else {
				io_Text((char*) (0x406c), o, msg);
			}
			cnt++;
		}
		if (cnt != 0) {
			d2_DealSummaryDirty = 0;
			((struct deal*) d2_kanone_Storage.d2_KanoneHitTable)[i].state = -1;
			d2_SetFormVisibility(*(int*) (w + 0x74), 1);
			return;
		}
		if (d2_DealSummaryDirty != 0) {
			d2_DealSummaryDirty = 0;
			((struct deal*) d2_kanone_Storage.d2_KanoneHitTable)[i].state = -1;
			io_Text((char*) ((int) "$C"));
			io_Text((char*) (0x406e));
			d2_SetFormVisibility(*(int*) (w + 0x74), 1);
			return;
		}
	}
	d2_SetFormVisibility(*(int*) (w + 0x74), 0);
	d2_DealSummaryDirty = 0;
}

#if defined(REBREW_GOLD)
/* Updates the artillery UI gauges, barrel-mode buttons, and cost/treasury text. */
/* ADDRESS: GOLD 0x0057fb50 */
/* ADDRESS: GOLDDE 0x0057f890 */
void d2_UpdateKanoneDialog(char* obj, D2_CANNON_STATE* panel, char* cannon)
{
	int level;
	int percent;
	int max;
	int rec;
	int show;
	unsigned int ap_cost;
	unsigned int gold_cost;
	float f;
	char text[64];

	level = d2_GetControlValue(panel->ammo_gauge_id);
	percent = d2_GetControlValue(panel->powder_gauge_id);
	f = gm_CalcArtilleryVolleyCost(level, percent, 1);
	gm_GetArtilleryLimits(obj, (int*) (((char*) panel) + 0xdc), (int*) (((char*) panel) + 0xe0));
	max = panel->max_ammo_level;
	if (max < level) {
		level = max;
	}
	d2_SetElementValue(panel->ammo_gauge_id, 0, max, level);
	d2_SetElementEnabled(panel->double_barrel_btn_id, 1 <= panel->max_barrel_mode);
	d2_SetElementEnabled(panel->triple_barrel_btn_id, 2 <= panel->max_barrel_mode);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->single_barrel_btn_id].highlighted = panel->barrel_mode == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->double_barrel_btn_id].highlighted = panel->barrel_mode == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->triple_barrel_btn_id].highlighted = panel->barrel_mode == 2;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->single_barrel_btn_id].focused = panel->barrel_mode == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->double_barrel_btn_id].focused = panel->barrel_mode == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->triple_barrel_btn_id].focused = panel->barrel_mode == 2;
	rec = gm_CanFireCannonShot(
		(char*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
		level,
		percent,
		panel->barrel_mode + 1,
		(int*) &ap_cost,
		(int*) &gold_cost
	);
	show = panel->zoom_factor <= 0.01f && rec != 0 && *(float*) (cannon + 8 + panel->barrel_mode * 4) >= f &&
		   (*(unsigned char*) (cannon + 4) & 2) == 0;
	d2_SetElementEnabled(panel->fire_button_id, show);
	d2_SetElementEnabled(panel->close_button_id, (~*(unsigned int*) (cannon + 4) >> 1) & 1);
	d2_SetElementValue(panel->wind_gauge_id, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), 1);
	d2_SetElementValue(panel->elevation_gauge_id, 0, 100, (int) (d2_CalcKanoneProgress((float*) panel) * 100.0f), 1);
	d2_SetElementValue(
		panel->reload_gauge_id,
		0,
		100,
		(int) (*(float*) (cannon + 8 + panel->barrel_mode * 4) * 100.0f),
		1
	);
	d2_SetForm(panel->top_form_id, 2);
	io_Text((char*) ((int) &str_dollar_C));
	rec = d2_ShowTxt(0, 0xf, txt_TextTable.txt_TextEntries[16488], *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(short*) (*&d2_CurrentWindowId * 0x3c4 +
				   (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	io_sprintf(text, "%T %a", gold_cost, ap_cost);
	rec = d2_ShowTxt(0, 0x23, text, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(short*) (*&d2_CurrentWindowId * 0x3c4 +
				   (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	rec = d2_ShowTxt(
		*(short*) (*&d2_CurrentWindowId * 0x3c4 +
				   (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
			2,
		0xf,
		txt_TextTable.txt_TextEntries[16489],
		*&d2_CurrentWindowId
	);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(short*) (*&d2_CurrentWindowId * 0x3c4 +
				   (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	io_sprintf(
		text,
		"%T %a",
		gm_GetSeasonTreasury(
			(char*) (*&gm_LocalPlayerSlot * 0x21c +
					 (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
			*&gm_ActiveTownIndex
		),
		*(int*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
				 0x194)
	);
	rec = d2_ShowTxt(
		*(short*) (*&d2_CurrentWindowId * 0x3c4 +
				   (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
			2,
		0x23,
		text,
		*&d2_CurrentWindowId
	);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(short*) (*&d2_CurrentWindowId * 0x3c4 +
				   (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	d2_ActiveCannonUiState[5] = level;
	d2_ActiveCannonUiState[6] = percent;
	d2_ActiveCannonUiState[7] = panel->barrel_mode;
	d2_ActiveCannonUiState[2] = panel->pitch.s32;
	d2_ActiveCannonUiState[3] = panel->yaw.s32;
	d2_ActiveCannonUiState[4] = panel->roll.s32;
}
#else
/* Updates the artillery UI gauges, barrel-mode buttons, and cost/treasury text. */
/* ADDRESS: GOLDTL 0x00588200 */
/* ADDRESS: GOLDDETL 0x0056dec0 */
void d2_UpdateKanoneDialog(char* obj, D2_CANNON_STATE* panel, char* cannon)
{
	int level;
	int percent;
	int max;
	int rec;
	int show;
	unsigned int ap_cost;
	unsigned int gold_cost;
	float f;
	char text[64];

	level = d2_GetControlValue(panel->ammo_gauge_id);
	percent = d2_GetControlValue(panel->powder_gauge_id);
	f = gm_CalcArtilleryVolleyCost(level, percent, 1);
	gm_GetArtilleryLimits(obj, (int*) (((char*) panel) + 0xdc), (int*) (((char*) panel) + 0xe0));
	max = panel->max_ammo_level;
	if (max < level) {
		level = max;
	}
	d2_SetElementValue(panel->ammo_gauge_id, 0, max, level);
	d2_SetElementEnabled(panel->double_barrel_btn_id, 1 <= panel->max_barrel_mode);
	d2_SetElementEnabled(panel->triple_barrel_btn_id, 2 <= panel->max_barrel_mode);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->single_barrel_btn_id].highlighted = panel->barrel_mode == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->double_barrel_btn_id].highlighted = panel->barrel_mode == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->triple_barrel_btn_id].highlighted = panel->barrel_mode == 2;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->single_barrel_btn_id].focused = panel->barrel_mode == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->double_barrel_btn_id].focused = panel->barrel_mode == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[panel->triple_barrel_btn_id].focused = panel->barrel_mode == 2;
	rec = gm_CanFireCannonShot(
		(char*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
		level,
		percent,
		panel->barrel_mode + 1,
		(int*) &ap_cost,
		(int*) &gold_cost
	);
	show = panel->zoom_factor <= 0.01f && rec != 0 && *(float*) (cannon + 8 + panel->barrel_mode * 4) >= f &&
		   (*(unsigned char*) (cannon + 4) & 2) == 0;
	d2_SetElementEnabled(panel->fire_button_id, show);
	d2_SetElementEnabled(panel->close_button_id, (~*(unsigned int*) (cannon + 4) >> 1) & 1);
	d2_SetElementValue(panel->wind_gauge_id, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), 1);
	d2_SetElementValue(panel->elevation_gauge_id, 0, 100, (int) (d2_CalcKanoneProgress((float*) panel) * 100.0f), 1);
	d2_SetElementValue(
		panel->reload_gauge_id,
		0,
		100,
		(int) (*(float*) (cannon + 8 + panel->barrel_mode * 4) * 100.0f),
		1
	);
	d2_SetForm(panel->top_form_id, 2);
	io_Text((char*) ((int) &str_dollar_C));
	rec = d2_ShowTxt(0, 0xf, txt_TextTable.txt_TextEntries[16488], *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(int*) (*&d2_CurrentWindowId * 0x3cc +
				 (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	io_sprintf(text, "%T %a", gold_cost, ap_cost);
	rec = d2_ShowTxt(0, 0x23, text, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(int*) (*&d2_CurrentWindowId * 0x3cc +
				 (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	rec = d2_ShowTxt(
		*(int*) (*&d2_CurrentWindowId * 0x3cc +
				 (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
			2,
		0xf,
		txt_TextTable.txt_TextEntries[16489],
		*&d2_CurrentWindowId
	);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(int*) (*&d2_CurrentWindowId * 0x3cc +
				 (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	io_sprintf(
		text,
		"%T %a",
		gm_GetSeasonTreasury(
			(char*) (*&gm_LocalPlayerSlot * 0x21c +
					 (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))),
			*&gm_ActiveTownIndex
		),
		*(int*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) +
				 0x194)
	);
	rec = d2_ShowTxt(
		*(int*) (*&d2_CurrentWindowId * 0x3cc +
				 (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
			2,
		0x23,
		text,
		*&d2_CurrentWindowId
	);
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].centered = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_GuiElementTable))[rec].width =
		*(int*) (*&d2_CurrentWindowId * 0x3cc +
				 (unsigned long) ((D2_WINDOW_EXTENT_VIEW(*)[])((char*) d2_FramePool.d2_Windows + 0xc))) /
		2;
	d2_SetElementFont(rec, 0x54);
	d2_ActiveCannonUiState[5] = level;
	d2_ActiveCannonUiState[6] = percent;
	d2_ActiveCannonUiState[7] = panel->barrel_mode;
	d2_ActiveCannonUiState[2] = panel->pitch.s32;
	d2_ActiveCannonUiState[3] = panel->yaw.s32;
	d2_ActiveCannonUiState[4] = panel->roll.s32;
}
#endif

/* Position of the cannon pitch between its limits, 0 to 1. */

/* ADDRESS: GOLD 0x00580070 */
/* ADDRESS: GOLDTL 0x005886f0 */
/* ADDRESS: GOLDDETL 0x0056e3b0 */
/* ADDRESS: GOLDDE 0x0057fdb0 */
float d2_CalcKanoneProgress(float* a)
{
	return (a[4] - flt_neg_twelfth_pi) / (flt_quarter_pi - flt_neg_twelfth_pi);
}

/* Rest position of the cannon barrel. */
const float d2_CannonBarrelBasePos[3] = {-70.0f, -50.0f, 120.0f};
const int d2_CannonRdataConst[2] = {0, 84};
const float flt_90_0 = 90.0f;
const float flt_100_0_d2 = 100.0f;

/* Fades the objects of a selected animation slot in or out after a mode switch
   and stores the new current slot. */

/* ADDRESS: GOLDTL 0x00588710 */
/* ADDRESS: GOLDDETL 0x0056e3d0 */
/* ADDRESS: GOLDDE 0x0057fdd0 */
void d2_SwitchKanoneMode(int obj, D2_CANNON_STATE* state, int res, int selectedIndex, int loopMask)
{
	unsigned int start = gm_GameTicks;
	float f;
	float vec[4];
	float pos[4];
	float factor;
	int i;

	if (selectedIndex == state->barrel_mode || selectedIndex > state->max_barrel_mode) {
		return;
	}
	while (MASTER((int) d2_SwitchKanoneMode, loopMask) != 0) {
		d2_UpdateKanoneDialog((char*) obj, state, (char*) res);
		if ((float) ((unsigned int) gm_GameTicks - start) > flt_90_0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			f = (float) ((unsigned int) gm_GameTicks - start) / flt_90_0;
			vec[0] = state->aim_dir_x;
			vec[2] = state->aim_dir_z;
			vec[1] = 0.0f;
			vNormalize(vec);
			factor = flt_100_0_d2;
			factor *= f;
			vec[0] *= factor;
			vec[1] *= factor;
			vec[2] *= factor;
			vec[0] = state->pos_x - vec[0];
			vec[1] = state->pos_y - vec[1];
			vec[2] = state->pos_z - vec[2];
			d3_SetObjectPosition((char*) state->carriage_obj, vec);
			pos[0] = d3_UnitAxisVectors[0];
			pos[1] = d3_UnitAxisVectors[1];
			pos[2] = d3_UnitAxisVectors[2];
			pos[0] *= (float) (flt_100_0_d2 * f);
			pos[1] *= (float) (flt_100_0_d2 * f);
			pos[2] *= (float) (flt_100_0_d2 * f);
			pos[0] = d2_CannonBarrelBasePos[0] + pos[0];
			pos[1] = d2_CannonBarrelBasePos[1] + pos[1];
			pos[2] = d2_CannonBarrelBasePos[2] + pos[2];
			d3_SetObjectPosition((char*) state->pennant_obj, pos);
		}
	}
	for (i = 0; i != 3; i++) {
		d3_SetObjectVisible((char*) *(int*) (((int) state) + 0x8c + i * 4), 0);
	}
	d3_SetObjectVisible((char*) *(int*) (((int) state) + 0x8c + selectedIndex * 4), 1);
	state->barrel_mode = selectedIndex;
	start = gm_GameTicks;
	while (MASTER((int) d2_SwitchKanoneMode, loopMask) != 0) {
		d2_UpdateKanoneDialog((char*) obj, state, (char*) res);
		if ((float) ((unsigned int) gm_GameTicks - start) > flt_90_0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			f = (float) ((unsigned int) gm_GameTicks - start) / flt_90_0;
			vec[0] = state->aim_dir_x;
			vec[2] = state->aim_dir_z;
			vec[1] = 0.0f;
			f = 1.0f - f;
			vNormalize(vec);
			factor = flt_100_0_d2;
			factor *= f;
			vec[0] *= factor;
			vec[1] *= factor;
			vec[2] *= factor;
			vec[0] = state->pos_x - vec[0];
			vec[1] = state->pos_y - vec[1];
			vec[2] = state->pos_z - vec[2];
			d3_SetObjectPosition((char*) state->carriage_obj, vec);
			pos[0] = d3_UnitAxisVectors[0];
			pos[1] = d3_UnitAxisVectors[1];
			pos[2] = d3_UnitAxisVectors[2];
			pos[0] *= (float) (flt_100_0_d2 * f);
			pos[1] *= (float) (flt_100_0_d2 * f);
			pos[2] *= (float) (flt_100_0_d2 * f);
			pos[0] = d2_CannonBarrelBasePos[0] + pos[0];
			pos[1] = d2_CannonBarrelBasePos[1] + pos[1];
			pos[2] = d2_CannonBarrelBasePos[2] + pos[2];
			d3_SetObjectPosition((char*) state->pennant_obj, pos);
		}
	}
	state->cur_frame_tick.s32 = gm_GameTicks;
}

/* ADDRESS: GOLDTL 0x00588aa0 */
/* ADDRESS: GOLDDETL 0x0056e760 */
/* ADDRESS: GOLDDE 0x00580160 */
void d2_FireKanone(Emitter* emitter, char* building)
{
	D2_CANNON_SHOT_PARAM* row;
	Particle p0;
	Particle p1;
	Particle p2;
	Vec4 dir1;
	Vec4 dir2;
	Vec4 dir3;
	float spread;
	float scale;
	float k;
	float speed;
	float b;
	int slot0;
	int slot1;
	int o1;
	int o2;
	int h;
	int script_right;
	int script_left;
	int script_top;
	int barrels;
	int right_x;
	int right_y;
	int right_z;
	int left_x;
	int left_y;
	int left_z;
	int top_x;
	int top_y;
	int top_z;

	right_x = 0;
	right_y = 0;
	right_z = 0;
	left_x = 0;
	left_y = 0;
	left_z = 0;
	top_x = 0;
	top_y = 0;
	top_z = 0;
	slot0 = d2_GetControlValue(emitter->slot0);
	slot1 = d2_GetControlValue(emitter->slot1);
	if (!gm_CanFireCannonShot(
			(char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			slot0,
			slot1,
			emitter->mode + 1,
			&o1,
			&o2
		)) {
		return;
	}
	gm_CalcArtillerySpread(building, &spread, &scale);
	k = gm_GetCannonPowerScale(building);
	row = (D2_CANNON_SHOT_PARAM*) ((int) gm_CannonShotParameters) + slot0;
	speed = (k * row->f04 - row->f00) * ((float) slot1 * 0.01f) + row->f00;
	b = row->f08;
	d2_ResetKanoneHitTable();
	dir1.x = emitter->dir1.x;
	dir1.y = emitter->dir1.y;
	dir1.z = emitter->dir1.z;
	dir2.x = emitter->dir2.x;
	dir2.y = emitter->dir2.y;
	dir2.z = emitter->dir2.z;
	dir3.x = emitter->dir3.x;
	dir3.y = emitter->dir3.y;
	dir3.z = emitter->dir3.z;
	if (emitter->mode == 0) {
		Vec4 start;

		VEC_SCALE(start, dir1, 50.0f);
		VEC_ADD(start, start, emitter->pos);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &start, &emitter->dir1, speed, b, flt_7874_0);
		d3_PerturbParticleVelocity(
			(float*) &p0,
			spread,
			(float*) &emitter->dir2,
			spread,
			(float*) &emitter->dir3,
			scale
		);
		h = gm_SendCannonVolleys(
			building,
			(char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			(unsigned int*) &p0,
			0,
			0,
			gm_CalcArtilleryVolleyCost(slot0, slot1, 1),
			o1,
			o2
		);
		right_x = 0;
		right_y = 0;
		right_z = 50;
		barrels = 1;
	}
	else if (emitter->mode == 1) {
		Vec4 muzzle;
		Vec4 right;
		Vec4 left;
		Vec4 to_right;
		Vec4 to_left;

		VEC_SCALE(muzzle, dir1, 40.0f);
		VEC_ADD(right, muzzle, emitter->pos);
		VEC_ADD(left, muzzle, emitter->pos);
		VEC_SCALE(to_right, dir2, 5.0f);
		VEC_ADD(right, right, to_right);
		VEC_SCALE(to_left, dir2, -5.0f);
		VEC_ADD(left, left, to_left);
		d3_SpawnPhysicsParticle(&p1, (Vec3*) &right, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &left, &emitter->dir1, speed, b, flt_7874_0);
		d3_PerturbParticleVelocity(
			(float*) &p1,
			spread,
			(float*) &emitter->dir2,
			spread,
			(float*) &emitter->dir3,
			scale
		);
		d3_PerturbParticleVelocity(
			(float*) &p0,
			spread,
			(float*) &emitter->dir2,
			spread,
			(float*) &emitter->dir3,
			scale
		);
		h = gm_SendCannonVolleys(
			building,
			(char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			(unsigned int*) &p1,
			(unsigned int*) &p0,
			0,
			gm_CalcArtilleryVolleyCost(slot0, slot1, 1),
			o1,
			o2
		);
		right_x = 5;
		right_y = 0;
		right_z = 40;
		left_x = -5;
		left_y = 0;
		left_z = 40;
		barrels = 2;
	}
	else if (emitter->mode == 2) {
		Vec4 muzzle;
		Vec4 right;
		Vec4 left;
		Vec4 top;
		Vec4 to_top;
		Vec4 to_bottom;
		Vec4 to_right;
		Vec4 to_left;

		VEC_SCALE(muzzle, dir1, 40.0f);
		VEC_ADD(right, muzzle, emitter->pos);
		VEC_ADD(left, muzzle, emitter->pos);
		VEC_ADD(top, muzzle, emitter->pos);
		VEC_SCALE(to_top, dir3, 5.0f);
		VEC_ADD(top, top, to_top);
		VEC_SCALE(to_bottom, dir3, -3.0f);
		VEC_ADD(right, right, to_bottom);
		VEC_ADD(left, left, to_bottom);
		VEC_SCALE(to_right, dir2, 5.0f);
		VEC_ADD(right, right, to_right);
		VEC_SCALE(to_left, dir2, -5.0f);
		VEC_ADD(left, left, to_left);
		d3_SpawnPhysicsParticle(&p2, (Vec3*) &right, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p0, (Vec3*) &left, &emitter->dir1, speed, b, flt_7874_0);
		d3_SpawnPhysicsParticle(&p1, (Vec3*) &top, &emitter->dir1, speed, b, flt_7874_0);
		d3_PerturbParticleVelocity(
			(float*) &p2,
			spread,
			(float*) &emitter->dir2,
			spread,
			(float*) &emitter->dir3,
			scale
		);
		d3_PerturbParticleVelocity(
			(float*) &p0,
			spread,
			(float*) &emitter->dir2,
			spread,
			(float*) &emitter->dir3,
			scale
		);
		d3_PerturbParticleVelocity(
			(float*) &p1,
			spread,
			(float*) &emitter->dir2,
			spread,
			(float*) &emitter->dir3,
			scale
		);
		h = gm_SendCannonVolleys(
			building,
			(char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + (unsigned int) gm_LocalPlayerSlot * 0x21c),
			(unsigned int*) &p2,
			(unsigned int*) &p0,
			(unsigned int*) &p1,
			gm_CalcArtilleryVolleyCost(slot0, slot1, 1),
			o1,
			o2
		);
		right_x = 5;
		right_y = -3;
		right_z = 40;
		left_x = -5;
		left_y = -3;
		left_z = 40;
		top_x = 0;
		top_y = 5;
		top_z = 40;
		barrels = 3;
	}
	else {
		return;
	}
	while (h != -1 && !cm_GetCommandStatus(h)) {
		MASTER(0, 0x20007);
	}
	if (barrels == 0) {
		return;
	}
	if (barrels == 3) {
		script_right = evt_OpenScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		script_left = evt_OpenScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		script_top = evt_OpenScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		evt_RunScriptWithCommandline(script_right, 4, right_x, right_y, right_z, emitter->frame2);
		evt_RunScriptWithCommandline(script_left, 4, left_x, left_y, left_z, emitter->frame2);
		evt_RunScriptWithCommandline(script_top, 4, top_x, top_y, top_z, emitter->frame2);
		sb_PlayPrioritizedVoice(0, "Explosion", 1, 1, 0x3f, 0x7f, 0);
		return;
	}
	if (barrels == 2) {
		script_right = evt_OpenScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		script_left = evt_OpenScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
		evt_RunScriptWithCommandline(script_right, 4, right_x, right_y, right_z, emitter->frame1);
		evt_RunScriptWithCommandline(script_left, 4, left_x, left_y, left_z, emitter->frame1);
		sb_PlayPrioritizedVoice(0, "Explosion", 2, 1, 0x3f, 0x7f, 0);
		return;
	}
	script_right = evt_OpenScript("LOCATIONS\\DOMIZIL\\KANONE1.esc");
	evt_RunScriptWithCommandline(script_right, 4, right_x, right_y, right_z, emitter->frame0);
	sb_PlayPrioritizedVoice(0, "Explosion", 3, 1, 0x3f, 0x7f, 0);
}

/* ADDRESS: GOLDDETL 0x0056f050 */
/* ADDRESS: GOLDDE 0x00580a50 */
void d2_ResetKanoneHitTable(void)
{
	KANONE_HIT_GROUP* base;
	int i;
	int j;

	base = (KANONE_HIT_GROUP*) d2_kanone_Storage.d2_KanoneHitTable;
	for (i = 0; i < 3; i++) {
		base[i].head0 = -1;
		for (j = 0; j < 3; j++) {
			base[i].s[j].f0 = -1;
			base[i].s[j].f4 = 100000.0f;
			base[i].s[j].f8 = 0;
			base[i].s[j].fc = 0;
		}
	}
}

/* ADDRESS: GOLD 0x00580d50 */
/* ADDRESS: GOLDTL 0x005893d0 */
/* ADDRESS: GOLDDETL 0x0056f090 */
/* ADDRESS: GOLDDE 0x00580a90 */
void d2_CreateCannonControls(D2_CANNON_STATE* w, int cannon)
{
	int height;
	int half;
	int one;
	int v;
	int id;
	int id2;
	D2_WIN* win;

	height = (*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight));
	half = (height - (d2_ViewportWidth >> 4) * 9) >> 1;
	v = height - half;
	if (d2_ViewportWidth == 0x320) {
		id = 0x7cb;
		id2 = 0x7ce;
	}
	else if (d2_ViewportWidth == 0x400) {
		id = 0x7cc;
		id2 = 0x7cf;
	}
	else {
		id = 0x7cd;
		id2 = 0x7d0;
	}
#if defined(REBREW_GOLD)
	w->top_frame_elem_id = d2_CreateElement(0, 0, id);
	w->bottom_frame_elem_id = ((int (*)(short, short, int)) d2_CreateElement)(
		0,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - ((D2_BILD_GROESSE*) d2_FileObjTable)[id2].hoehe,
		id2
	);
#else
	w->top_frame_elem_id = d2_CreateElement(0, 0, id);
	w->bottom_frame_elem_id = d2_CreateElement(
		0,
		(*(D2_SCREEN_DIMENSION*) (&d2_BoundsBlock.d2_ScreenHeight)) - ((D2_BILD_GROESSE*) d2_FileObjTable)[id2].hoehe,
		id2
	);
#endif
	w->bottom_form_id = d2_LoadForm(0, 0, (char*) "Locations\\domizil\\cannon_bottom");
	one = 1;
	d2_CenterForm(w->bottom_form_id, one);
	d2_SetForm(w->bottom_form_id, 0);
	win = &((D2_WIN*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[d2_CurrentWindowId];
	d2_PositionControl(win->left, v - 0x19, win->slot);
	d2_SetForm(w->bottom_form_id, 2);
	w->fire_button_id = d2_AddElementToWindow(0x59, 0xf, 0x7d5, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->fire_button_id].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->fire_button_id].flags_1d0) = 3;
	w->close_button_id = d2_AddElementToWindow(0x9b, 0xf, 0x7d4, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->close_button_id].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->close_button_id].flags_1d0) = 3;
	d2_SetForm(w->bottom_form_id, one);
	w->ammo_gauge_id = d2_AddWindowValueGauge(0x140, 0x14, 100, 0, 100, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(w->ammo_gauge_id, 0, 4, *(int*) ((int) d2_ActiveCannonUiState + 0x14), one);
	d2_SetValueGaugeLabel(w->ammo_gauge_id, *(int*) ((int) txt_TextTable.txt_TextEntries + 0x10184));
	d2_SetValueGaugeStepLabels(
		w->ammo_gauge_id,
		5,
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x1018c),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10190),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10194),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x10198),
		*(int*) ((int) txt_TextTable.txt_TextEntries + 0x1019c)
	);
	w->powder_gauge_id = d2_AddWindowValueGauge(0x140, 0x32, 100, 0, 100, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(w->powder_gauge_id, 0, 100, *(int*) ((int) d2_ActiveCannonUiState + 0x18), one);
	d2_SetValueGaugeLabel(w->powder_gauge_id, *(int*) ((int) txt_TextTable.txt_TextEntries + 0x10188));
	w->single_barrel_btn_id = d2_AddElementToWindow(0x14, 0x17, 0x7d3, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->single_barrel_btn_id].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->single_barrel_btn_id].flags_1d0) = 3;
	w->double_barrel_btn_id = d2_AddElementToWindow(0x56, 0x17, 0x7d1, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->double_barrel_btn_id].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->double_barrel_btn_id].flags_1d0) = 3;
	w->triple_barrel_btn_id = d2_AddElementToWindow(0x98, 0x17, 0x7d2, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->triple_barrel_btn_id].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_GuiElementTable)[w->triple_barrel_btn_id].flags_1d0) = 3;
	w->top_form_id = d2_LoadForm(0, 0, (char*) "Locations\\domizil\\cannon_top");
	d2_CenterForm(w->top_form_id, one);
	d2_SetForm(w->top_form_id, 0);
	win = &((D2_WIN*) ((D2_WINDOW_ENTRY_VIEW*) d2_FramePool.d2_Windows))[d2_CurrentWindowId];
	d2_PositionControl(win->left, half - 0x4b, win->slot);
	d2_SetForm(w->top_form_id, one);
	w->wind_gauge_id = d2_AddWindowValueGauge(0x96, 0xb, 200, 0, 100, 0x75, 0x4c2, *&d2_CurrentWindowId);
	d2_SetElementValue(w->wind_gauge_id, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), one);
	d2_SetValueGaugeLabel(w->wind_gauge_id, *(int*) ((int) txt_TextTable.txt_TextEntries + 0x10178));
	w->elevation_gauge_id = d2_AddWindowValueGauge(0x96, 0x1f, 200, 0, 100, 0x75, 0x4c2, *&d2_CurrentWindowId);
	d2_SetElementValue(w->elevation_gauge_id, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), one);
	d2_SetValueGaugeLabel(w->elevation_gauge_id, *(int*) ((int) txt_TextTable.txt_TextEntries + 0x1017c));
	w->reload_gauge_id = d2_AddWindowValueGauge(0x96, 0x33, 200, 0, 100, 0x75, 0x4c2, *&d2_CurrentWindowId);
	d2_SetElementValue(w->reload_gauge_id, 0, 100, (int) (*(float*) (cannon + w->barrel_mode * 4 + 8) * 100.0f), one);
	d2_SetValueGaugeLabel(w->reload_gauge_id, *(int*) ((int) txt_TextTable.txt_TextEntries + 0x10180));
	w->result_form_id = d2_LoadForm(0, 0, (char*) "Locations\\domizil\\cannon_res");
	d2_CenterForm(w->result_form_id, 3);
	d2_SetFormVisibility(w->result_form_id, 0);
	w->last_result_log_tick = *&gm_GameTicks;
}

D2_KANONE_STORAGE d2_kanone_Storage;
