/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/character_stat_record.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
#ifndef REBREW_GOLD
#include "Develop/Units/d3/d3_object_view_tl.h"
#endif
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#ifndef REBREW_GOLD
#include "Develop/Units/vfs/txt_text_entries.h"
#endif
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* Local types */

/* SIZE 0x10: record copied from g_6a3bb4 */
typedef struct {
	int w[4];
} CIVIC_BLK16;

/* SIZE 0x208 */
typedef struct {
	char pad0[0x48];
	int x48;
	char pad4c[0x204 - 0x4c];
	struct Figure* owner;
} Model;

/* SIZE 0x241 */
typedef struct Figure {
	char pad0[0x2c];
	int active;
	char pad30[4];
	Model* model;
	char pad38[0x1a0 - 0x38];
	float speed;
	char pad1a4[0x23c - 0x1a4];
	int target;
	unsigned char state;
} Figure;

typedef struct {
	float a;
	float b;
	float c;
} Vec3;

/* SIZE 0x2c */
typedef struct {
	int slots[6];
	int talents[5];
} ParentSelection;

typedef void (*VirtFn)(int, int, int, int);

#if defined(REBREW_GOLD)
struct control {
	char prefix[0x4c];
	int value;
	char padding[0x6c];
	char label[0x100];
	int color;
	int flags;
	char tail[0x128];
};
#endif

typedef struct {
	char b[5];
} Stats5;

typedef struct {
	short w[3];
} Name6_53e020;

typedef struct {
	char b[5];
} Name5_53e020;

/* SIZE 0x10 */
struct vec4 {
	float x;
	float y;
	float z;
	float w;
};

typedef struct {
	char unknown00[9];
	char name[0x100];
	char path[0x107];
} CITY_MAP_FILE_SLOT;

/* SIZE 0x2bc */
struct dlgslot {
	int ctl;
	char pad[0x2b8];
};

/* SIZE 0x3cc */
struct ctlinfo {
	int y;
	char pad4[0x268];
	int h;
	char pad270[0x15c];
};

#if defined(REBREW_GOLD)
typedef struct {
	int image;
	int window;
	char pad8[0x2ac - 8];
} LoadingScreen;
#endif

/* Shared externs */

extern int cm_StartingBonusChoices[];
extern char d2_MenuPlayerSetup[140];
extern char* d2_CurrentWindow;
extern int d2_HistoryMessageBoxForm;
extern int d2_HistorySelectedMission;
extern int d2_HistorySpeedMode;
extern int d2_PlayerHeadIcon;
extern int d2_RadioGroupItems[1];
extern int d2_SceneLoadProgressLastPct;
extern char d2_WindowMetricsView[];
extern Page_1038144 d2_FormPageWindows[];
extern Win_1015f40 d2_Windows[0x60];
extern struct ctlinfo g_1015f50[];
extern float d3_UnitAxisVectors[3];
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int g_7e242c;
#endif
extern unsigned char hst_HistoryTextActive;
extern char io_GameIniPath[];
extern signed char gm_SelectedMissionIndex;
extern char* sv_ClickedObjekt;
extern int tp_d2_HoveredControl;
extern ParentSelection d2_ParentSelection;

#if defined(REBREW_GOLD)
extern char io_LastKeyScancode;
extern unsigned char gm_PlayerCount;
extern int d2_LoadingScreenFormId;
extern char* g_6f22e8;
extern unsigned char g_75e5a3;
extern int d2_GoldDirtyMaxX;
extern int d2_GoldDirtyMinX;
extern int d2_GoldDirtyMaxY;
extern int d2_GoldDirtyMinY;
extern int d2_GoldLoadingScreenFormId;
extern LoadingScreen g_fb1024[];
extern char g_f8f12a[];
extern char g_f8f38c[];
#else
extern int d2_LoadingScreenFormId;
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerFaith;
extern char d2_PlayerFamilyName[];
extern char d2_PlayerFirstName[];
extern char d2_PlayerGender;
extern unsigned char g_7e23e1;
extern unsigned char g_7e23e2;
extern char g_7e23e3;
extern char str_empty[];
#endif

/* Forward declarations */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int id);
char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, ...);
void gm_AssignBuildingOwner(char* e, int a, int b);
int gm_FindHeadIconIndex(const char* name);
CharacterStatRecord gm_GetStatRecord(int);
unsigned char gm_GetRangeStatId(int, int);
unsigned short gm_RandomMod(int);

void d3_UpdateEntityStageMeshes(char* e, char* q, int a);
void d3_TransformPoint(char*, float*, float*);
void d3_TransformDirection(char*, char*, float*);
void d3_InvalidateSubTreeFlags(Model*, int);
void d3_ClearSceneObjectCache(void);
int d3_SelectSceneContext(int, int);
void d3_InitSkyLayer(char*);
void d3_BlendSceneLightingPreset(int, int, float, int);
void d3_FreeObjectAnimation(void*);
void d3_AnimateObjectTransform(char*, Vec3*, Vec3*, int, int);
void d3_DestroySkyLayer(void);
void d3_ApplyObjectAnimation(char*, char*, int);
void d3_SetNodePosition(char*, int*);
void d3_UpdateObjectLighting(char*);
char d3_SetObjectVisible(char*, char);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
char* d3_FindSceneObjectAtScreenPoint(float, float, int, int);
int d3_ClearSlotAnimation(char*, char*);
char* d3_SpawnCityMarkerObject(char* name);

void ch_PreloadCharacterMotions(Figure*, int, char*);
void RegisterStatusText(Model*, int, int);
void ch_SetVisible(void* obj, int value);
void ch_SetToDummy(void* obj, void* dev);
int ch_DestroyCharacter(char*);
void ch_CreateAction(void* obj, int mode, int value);

void* evt_LoadGfxScript(char* script);
void evt_CallScriptFunction(void* obj, int argc, ...);
void* evt_FindScriptById(int);
int evt_RequestScriptExit(char*);

int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
void cm_BeginCommandSync(void);
void cm_EndCommandSync(void);
char* cm_AreQueuedCommandsDone(void);
void cm_StepCommandQueue(void);

int cut_PlayEventScript(const char* name);
void cut_WaitForScript(int a);

int io_AppendText(char*, ...);
int main_RunFrameLoop(int handler_fn, unsigned int flags);

int d2_LoadForm(int, int, char*);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int index);
void d2_CenterForm(int, int);
void d2_SetFormVisibility(int, int);
int d2_GetWindowListItem(int group, int item, int index);
void d2_SetElementEnabled(int idx, int flag);
int d2_CreateRadioGroup(int n, ...);
void d2_UpdateRadioGroup(int);
int d2_OpenMessageBox(int a, int b);
int d2_GetControlValue(int);
void d2_SetOverlayAnimation(int, int);
void d2_ClearSurface(int);
void d2_SetBackdropResource(int);
void d2_PositionWindow(int, int);
void d2_CreateButtonRow(int, int, int*, int, ...);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
int d2_CreateElement(int x, int y, int resourceId);
void d2_PositionControl(short, short, int);
void d2_NoOp(int, int, int, char*); /* GOLD 0x00541cb0 */
#else
int d2_AddElementToWindow(int, int, int, int);
void d2_PositionControl(int, int, int);
#endif
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_RunChooseMissionDialog(void);
int d2_RunChooseMissionDialogGold(void);
int d2_RunChooseCharacterIntroDialog(void);
int d2_RunChooseHistoryMenu(void);
int d2_ShowChooseProfessionDialog(int flags);
int d2_RunParentProfessionSelection(void);
int d2_RunChoosePlayerDialog(int flags, int is_mission);

int vfs_ListFilesByExtension(char*, char*, CITY_MAP_FILE_SLOT*);
int ls_LoadSavegameHeader(void*, char*);
int txt_FindEntryIndex(char*);

/* 1. gm_InitCivicBuildings (GOLDTL 0x0053abe0) */

/* ADDRESS: GOLDTL 0x0053abe0 */
/* ADDRESS: GOLDDETL 0x005223e0 */
/* ADDRESS: GOLDDE 0x00534040 */
void gm_InitCivicBuildings(unsigned int ownerSlot)
{
	BUILDING_RECORD* bld;
	OBJECT_INSTANCE* slot;
	int n;

	bld = gm_StartFilteredEntitySearch(1, 0, 6);
	if (bld != 0) {
		*(CIVIC_BLK16*) (((char*) bld) + 5) = *(CIVIC_BLK16*) "Home-Sweet-Home";
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 1, 0, 0x13);
		if (slot != 0) {
			d3_UpdateEntityStageMeshes((char*) bld, (char*) slot, ownerSlot);
		}
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x15, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x17, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x18, 1, gm_ActiveTownIndex, 0);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0x14, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x20);
	if (bld != 0) {
		bld->owner_slot_index.s16 = ownerSlot;
		bld->slot_index.s16 = ownerSlot;
		n = 3;
		do {
			cm_RequestAssignWorker((int) bld, 0, 10, 0);
			n--;
		} while (n);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 0x19, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x2a);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 0x14, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d7, 0x0f, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d6, 0x0f, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x158, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x1e);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x1f);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x12);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x14);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		cm_SendSellObjekt(bld->entity_id.s32, -1, 0xf7, 1, gm_ActiveTownIndex, 0);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x32);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cb, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cc, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x21);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x19);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x34);
	if (bld != 0) {
		gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
		slot = (OBJECT_INSTANCE*) gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
		if (slot != 0) {
			cm_BeginCommandSync();
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cb, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1cc, 10, gm_ActiveTownIndex, 0);
			cm_SendSellObjekt(slot->entity_id.s32, -1, 0x1d0, 10, gm_ActiveTownIndex, 0);
			cm_EndCommandSync();
			while (!cm_AreQueuedCommandsDone()) {
				cm_StepCommandQueue();
			}
		}
	}
	bld = gm_StartFilteredEntitySearch(1, 0, 0x36);
	if (bld == 0) {
		return;
	}
	gm_AssignBuildingOwner((char*) bld, ownerSlot, ownerSlot);
	gm_QueryEntities(bld->object_list_head.s32, 2, 6, 0, 0x2a);
}

/* 2. ch_CreateCharacterAtSceneObject (GOLDTL 0x0053b090) */

/* ADDRESS: GOLDDETL 0x00522890 */
/* ADDRESS: GOLDDE 0x005344f0 */
Figure* ch_CreateCharacterAtSceneObject(char* res, char* kind, int anim)
{
	float box[4];
	char* h;
	Figure* f;

	h = d3_FindSceneObject(0, 0x100, 0, res);
	if (h == 0) {
		return 0;
	}
	d3_TransformPoint(h, (float*) (h + 0x4c), box);
	f = (Figure*) ch_CreateAtPosition(kind, box);
	if (f != 0) {
		float pos[3];
		float at[3];

		pos[0] = 0.0f;
		pos[1] = 0.0f;
		pos[2] = 0.0f;
		d3_TransformDirection(h, ((char*) d3_UnitAxisVectors), at);
		pos[1] = d3_SignedPlanarAngle((float*) d3_UnitAxisVectors, at);
		d3_SetObjectRotation((char*) f->model, pos);
		ch_PlaceOnGround(f, 0);
#if defined(REBREW_GOLD)
		/* Gold stores the owner four bytes before the later model layout. */
		*(Figure**) ((char*) f->model + 0x200) = f;
#else
		f->model->owner = f;
#endif
		d3_InvalidateSubTreeFlags(f->model, 1);
		ch_PreloadCharacterMotions(f, 1, "bewegung/gehen");
		f->model->x48 = 0;
		f->speed = 0.7f;
		f->target = -1;
		f->active = 1;
		f->state = 4;
		RegisterStatusText(f->model, (int) txt_TextEntries[6896 + anim], 0);
	}
	return f;
}

/* 3. d2_RunChooseTalentDialog (GOLDTL 0x0053b1b0) */

#if defined(REBREW_GOLD)
#define g_75e198 (((int*) &d2_ParentSelection) + 6)
#define TALENT_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#define TALENT_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define TALENT_CONTROL_DISABLED(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].hidden)
#define TALENT_CONTROL_STATE(id) (*(int*) ((char*) d2_Controls + (id) * sizeof(D2_CONTROL_GOLD) + 0x50))
#define TALENT_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
/* ADDRESS: GOLD 0x00534680 */
/* ADDRESS: GOLDDE 0x00534610 */
int d2_RunChooseTalentDialog(void)
{
	int v_len;
	int v_id;
	int dlg;
	int v_first;
	int v_ret;
	int id;
	int st[11];
	int ids[14];
	int i;
	int j;
	int k;
	int y;
	int act;

	v_ret = 0;
	memset((void*) g_75e198, 0, 24);
	v_first = 1;
	v_len = 0x7e;
	memcpy(st, (void*) &d2_ParentSelection, 44);
	v_id = -1;

	for (i = 4; i < 6; i++) {
		if (i < 4) {
			st[6 + st[i]] = st[6 + st[i]] + 21.0f;
		}
		else {
			st[6 + st[i]] = st[6 + st[i]] + 63.0;
		}
	}

	memcpy((void*) &d2_ParentSelection, st, 44);

	dlg = d2_LoadForm(0, 0, "menu\\choosecharacter_talent");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) 0x1ae2);

	if (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0) {
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}

			if (v_first != 0) {
				d2_SetForm(dlg, 1);
				io_AppendText("$C$A");

				i = 0;
				y = 0x1c;
				for (; y < 0xd5; i++, y += 0x25) {
					io_AppendText("%s:$N", i + 0x16b7);
					d2_DrawSegmentedBar(0xd2, y, st[6 + i], 0x4d9);

					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x2c, i * 0x25 + 0x1c, 0x519, d2_CurrentWindowId);
					ids[2 * i] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;

					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x18, i * 0x25 + 0x1c, 0x51a, d2_CurrentWindowId);
					ids[2 * i + 1] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;
				}

				io_AppendText((char*) 0x1ae3);
				d2_DrawSegmentedBar(0xd2, 0xec, v_len, 0x4d9);
				v_id = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) 0x1ae4));

				for (i = 0; i < 5; i++) {
					if (st[6 + i] > g_75e198[i]) {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}

					if (v_len > 0 && st[6 + i] < 126.0f) {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}
				}

				v_first = 0;
			}

			if (v_len != 0) {
				d2_SetElementEnabled(v_id, 0);
			}
			else {
				d2_SetElementEnabled(v_id, 1);
			}

			act = d2_DialogButtonAction;
			if (act != -1) {
				if (act == 0 || io_LastKeyScancode == 0x1c) {
					v_ret = 1;
					for (i = 0; i < 5; i++) {
						d2_MenuPlayerSetup[0x50 + i] = (char) st[6 + i];
					}

					switch (st[4]) {
					case 0:
						d2_MenuPlayerSetup[0] = 0x1c;
						break;
					case 1:
						d2_MenuPlayerSetup[0] = 0x31;
						break;
					case 2:
						d2_MenuPlayerSetup[0] = 4;
						break;
					case 3:
						d2_MenuPlayerSetup[0] = 0x37;
						break;
					case 4:
						d2_MenuPlayerSetup[0] = 0x10;
						break;
					}

					switch (st[5]) {
					case 0:
						d2_MenuPlayerSetup[1] = 0x1c;
						break;
					case 1:
						d2_MenuPlayerSetup[1] = 0x25;
						break;
					case 2:
						d2_MenuPlayerSetup[1] = 4;
						break;
					case 3:
						d2_MenuPlayerSetup[1] = 0;
						break;
					case 4:
						d2_MenuPlayerSetup[1] = 0x49;
						break;
					}

					memcpy((void*) &d2_ParentSelection, st, 44);
					d2_DialogCloseRequested = 1;
				}
				else if (act == 1) {
					d2_DialogCloseRequested = 1;
					continue;
				}

				if (act == 0x519 || act == 0x51a) {
					j = 0;
					v_first = 1;
					for (; j < 0xc; j++) {
						if (d2_CurrentElementId != ids[j]) {
							continue;
						}

						k = j / 2;
						if (j % 2 != 0) {
							if (v_len > 0) {
								st[6 + k] = st[6 + k] + 21.0f;
								v_len = v_len - 21.0f;
							}
						}
						else if (st[6 + k] > g_75e198[k]) {
							st[6 + k] = st[6 + k] - 21.0f;
							v_len = v_len + 21.0f;
						}
					}
				}
			}
		} while (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0);
	}

	d2_DestroyForm(dlg);
	return v_ret;
}
#undef g_75e198
#else
#define g_7e1fd8 (((int*) &d2_ParentSelection) + 6)
#define TALENT_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#define TALENT_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define TALENT_CONTROL_DISABLED(id) (((D2_CONTROL_TL*) d2_Controls)[id].disabled)
#define TALENT_CONTROL_STATE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_060)
#define TALENT_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define TALENT_ACCEPT_ACTION 2
#define ADDR_7E23E0 ((int) d2_MenuPlayerSetup)
#define ADDR_7E2430 ((int) (d2_MenuPlayerSetup + 0x50))

/* ADDRESS: GOLDTL 0x0053b1b0 */
/* ADDRESS: GOLDDETL 0x005229b0 */
int d2_RunChooseTalentDialog(void)
{
	int v_len;
	int v_id;
	int dlg;
	int v_first;
	int v_ret;
	int id;
	int st[11];
	int ids[14];
	int i;
	int j;
	int k;
	int y;
	int act;

	v_ret = 0;
	memset((void*) g_7e1fd8, 0, 24);
	v_first = 1;
	v_len = 0x7e;
	memcpy(st, (void*) &d2_ParentSelection, 44);
	v_id = -1;
	for (i = 4; i < 6; i++) {
		if (i < 4) {
			st[6 + st[i]] = (st[6 + st[i]] + 21.0f);
		}
		else {
			st[6 + st[i]] = (st[6 + st[i]] + 63.0);
		}
	}
	memcpy((void*) &d2_ParentSelection, st, 44);
	dlg = d2_LoadForm(0, 0, "menu\\choosecharacter_talent");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x1ae2));
	if (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0) {
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (v_first != 0) {
				d2_SetForm(dlg, 1);
				io_AppendText("$C$A");
				for (i = 0; i < 5; i++) {
					y = i * 0x25 + 0x1c;
					io_AppendText("%s:$N", i + 0x16b7);
					d2_DrawSegmentedBar(0xd2, y, st[6 + i], 0x4d9);
					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x2c, y, 0x519, d2_CurrentWindowId);
					ids[2 * i] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;
					id = d2_AddElementToWindow(TALENT_WINDOW_WIDTH - 0x18, y, 0x51a, d2_CurrentWindowId);
					ids[2 * i + 1] = id;
					TALENT_CONTROL_VALUE(id) = 1;
					TALENT_CONTROL_FLAGS(id) = 3;
				}
				io_AppendText((char*) (0x1ae3));
				d2_DrawSegmentedBar(0xd2, 0xec, v_len, 0x4d9);
				v_id = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1ae4)));
				for (i = 0; i < 5; i++) {
					if (st[6 + i] > g_7e1fd8[i]) {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}
					if (v_len > 0 && st[6 + i] < 126.0f) {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 0;
						TALENT_CONTROL_STATE(id) = 0;
					}
					else {
						id = ids[2 * i + 1];
						TALENT_CONTROL_DISABLED(id) = 1;
						TALENT_CONTROL_STATE(id) = 1;
					}
				}
				v_first = 0;
			}
			if (v_len != 0) {
				d2_SetElementEnabled(v_id, 0);
			}
			else {
				d2_SetElementEnabled(v_id, 1);
			}
			act = d2_DialogButtonAction;
			if (act != -1) {
				if (act == TALENT_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
					v_ret = 1;
					for (i = 0; i < 5; i++) {
						((char*) ADDR_7E2430)[i] = st[6 + i];
					}
					switch (st[4]) {
					case 0:
						*(char*) ADDR_7E23E0 = 0x1c;
						break;
					case 1:
						*(char*) ADDR_7E23E0 = 0x31;
						break;
					case 2:
						*(char*) ADDR_7E23E0 = 4;
						break;
					case 3:
						*(char*) ADDR_7E23E0 = 0x37;
						break;
					case 4:
						*(char*) ADDR_7E23E0 = 0x10;
						break;
					}
					switch (st[5]) {
					case 0:
						*(char*) (ADDR_7E23E0 + 1) = 0x1c;
						break;
					case 1:
						*(char*) (ADDR_7E23E0 + 1) = 0x25;
						break;
					case 2:
						*(char*) (ADDR_7E23E0 + 1) = 4;
						break;
					case 3:
						*(char*) (ADDR_7E23E0 + 1) = 0;
						break;
					case 4:
						*(char*) (ADDR_7E23E0 + 1) = 0x49;
						break;
					}
					d2_DialogCloseRequested = 1;
					memcpy((void*) &d2_ParentSelection, st, 44);
				}
				else if (act == 1) {
					d2_DialogCloseRequested = 1;
					continue;
				}
				if (act == 0x519 || act == 0x51a) {
					j = 0;
					v_first = 1;
					for (; j < 0xc; j++) {
						if (d2_CurrentElementId != ids[j]) {
							continue;
						}
						k = j / 2;
						if (j % 2 != 0) {
							if (v_len > 0) {
								st[6 + k] = (st[6 + k] + 21.0f);
								v_len = (v_len - 21.0f);
							}
						}
						else if (st[6 + k] > g_7e1fd8[k]) {
							st[6 + k] = (st[6 + k] - 21.0f);
							v_len = (v_len + 21.0f);
						}
					}
				}
			}
		} while (main_RunFrameLoop((int) d2_RunChooseTalentDialog, 0x12d6) != 0);
	}
	d2_DestroyForm(dlg);
	return v_ret;
}
#undef g_7e1fd8
#undef TALENT_ACCEPT_ACTION
#undef ADDR_7E23E0
#undef ADDR_7E2430
#endif
#undef TALENT_CONTROL_VALUE
#undef TALENT_CONTROL_FLAGS
#undef TALENT_CONTROL_DISABLED
#undef TALENT_CONTROL_STATE
#undef TALENT_WINDOW_WIDTH

/* 4. d2_ChooseCharacterModel (GOLDTL 0x0053b6b0) */

#if defined(REBREW_GOLD)
#define d2_PlayerHeadIcon (*(int*) ((char*) d2_MenuPlayerSetup + 0x88))
#define d2_PlayerGender (*(char*) ((char*) d2_MenuPlayerSetup + 0x8))
#define str_empty ""
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define MODEL_SELECTION_NAME ((char*) ((char*) d2_MenuPlayerSetup + 0x55))
#define MODEL_SELECTION_FLAG_OFFSET 0x211
#define MODEL_SELECTION_FLAG_MASK 0xfb
#else
#define MODEL_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#define MODEL_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define MODEL_SELECTION_NAME (d2_MenuPlayerSetup + 0x55)
#define MODEL_SELECTION_FLAG_OFFSET 0x215
#define MODEL_SELECTION_FLAG_MASK 0xfe
#endif
#define MODEL_SELECTION_CALLBACK ((int) d2_ChooseCharacterModel)

/* ADDRESS: GOLDTL 0x0053b6b0 */
/* ADDRESS: GOLDDETL 0x00522eb0 */
/* ADDRESS: GOLDDE 0x00534b30 */
unsigned int d2_ChooseCharacterModel(int jobCode)
{
	int selected = 0;
	char name[0x30];
	int next_btn;
	int prev_btn;
	int confirm_btn;
	int prev_idx = -1;
	float pos[4];
	void* gfx_script;
	void* character = 0;
	char maenner[17][0x20] = {
		"patrizier_MANN2",
		"wirt_DICKER",
		"arbeiter_MANN",
		"wirt3_MANN",
		"wirt2_DICKER",
		"buerger_MANN",
		"buerger2_MANN",
		"domherr_KUTTE",
		"buerger3_DICKER",
		"patrizier_MANN2",
		"offizier_SOLDAT",
		"DIEB2_KUTTE",
		"raeubermeister_SOLDAT",
		"Nekromant_MEISTER",
		"zigeunermeister_MANN3",
		"schneider3_DICKER",
		""
	};
	char frauen[17][0x20] = {
		"patrizierin_FRAU",
		"handwerkerin3_FRAU",
		"handwerkerin2_FRAU",
		"handwerkerin_FRAU",
		"magd_FRAU",
		"buergerin3_FRAU",
		"Bauerin_FRAU",
		"minerin2_FRAU",
		"buergerin2_FRAU",
		"buergerin2_FRAU",
		"buergerin_FRAU",
		"arbeiterin_FRAU",
		"minerin_FRAU",
		"feldarbeiterin_FRAU",
		"zigeunerin_FRAU",
		"schneiderin3_FRAU",
		""
	};
	void* dummy_spieler;
	int maenner_count;
	int frauen_count;
	int idx;
	char* p;
	int i;
	char c;

	idx = gm_MapEntityStatRange(jobCode);

	dummy_spieler = d3_FindSceneObject(0, 0x100, 0, "dummy_SPIELER");
	if (dummy_spieler != 0) {
		d3_TransformPoint(dummy_spieler, (float*) ((char*) dummy_spieler + 0x4c), pos);
	}

	next_btn = d2_CreateElement(
		(int) ((*(volatile float*) &d2_UiCenterScale * 150.0f) + *(volatile float*) &d2_UiCenterScale * 330.0f),
		(int) (*(volatile float*) &d2_UiCenterScale * 370.0f),
		0x1a
	);
	MODEL_CONTROL_VALUE(next_btn) = 1;
	MODEL_CONTROL_FLAGS(next_btn) = 3;

	prev_btn = d2_CreateElement(
		(int) (*(volatile float*) &d2_UiCenterScale * 330.0f),
		(int) (*(volatile float*) &d2_UiCenterScale * 370.0f),
		0x1b
	);
	MODEL_CONTROL_VALUE(prev_btn) = 1;
	MODEL_CONTROL_FLAGS(prev_btn) = 3;

	confirm_btn = d2_CreateElement(
		(int) ((*(volatile float*) &d2_UiCenterScale * 70.0f) + *(volatile float*) &d2_UiCenterScale * 330.0f),
		(int) ((*(volatile float*) &d2_UiCenterScale * 45.0f) + *(volatile float*) &d2_UiCenterScale * 370.0f),
		0x51b
	);
	MODEL_CONTROL_VALUE(confirm_btn) = 1;
	MODEL_CONTROL_FLAGS(confirm_btn) = 3;

	maenner_count = 0;
	if (maenner[0][0] != 0) {
		p = &maenner[0][0];
		do {
			p += 0x20;
			maenner_count += 1;
		} while (*p != 0);
	}
	frauen_count = 0;
	if (maenner[0][0] != 0) {
		for (p = &maenner[0][0]; *p != 0; p += 0x20) {
			frauen_count += 1;
		}
	}

	while (main_RunFrameLoop(MODEL_SELECTION_CALLBACK, 0x12d6)) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
			selected = 0;
		}
		if (io_LastKeyScancode == 'N' || (d2_DialogButtonAction != -1 && d2_CurrentElementId == next_btn)) {
			idx += 1;
		}
		else if (io_LastKeyScancode == 'J' || (d2_DialogButtonAction != -1 && d2_CurrentElementId == prev_btn)) {
			idx -= 1;
		}
		else if (io_LastKeyScancode == 0x1c || (d2_DialogButtonAction != -1 && d2_CurrentElementId == confirm_btn)) {
			d2_DialogCloseRequested = 1;
			selected = 1;
		}
		if (character != 0) {
			((CH_CHARACTER_RECORD*) character)->f_8c |= 8;
		}
		if (prev_idx != idx) {
			gfx_script = evt_LoadGfxScript("Effekte/choose_character.esc");
			if (gfx_script != 0) {
				evt_CallScriptFunction(
					gfx_script,
					6,
					(int) pos[0],
					(int) pos[1] + 0x14,
					(int) pos[2],
					0x28,
					0x5a,
					str_empty
				);
			}
			if (character != 0) {
				ch_CreateAction(character, 0x38, 0);
				do {
					if (!main_RunFrameLoop(0, 0x12d6)) {
						break;
					}
				} while (((CH_CHARACTER_RECORD*) character)->f_128.s32 != 0);
				ch_DestroyCharacter(character);
			}
			if (d2_PlayerGender == 0) {
				idx = idx % maenner_count;
				if (idx < 0) {
					idx = maenner_count - 1;
				}
				strcpy(name, maenner[idx]);
			}
			else {
				idx = idx % frauen_count;
				if (idx < 0) {
					idx = frauen_count - 1;
				}
				strcpy(name, frauen[idx]);
			}
			i = 0;
			do {
				c = name[i];
				MODEL_SELECTION_NAME[i] = c;
				i++;
			} while (c != 0);
			d2_PlayerHeadIcon = gm_FindHeadIconIndex(name) + 0x639;
			character = ch_CreateAtPosition(name, pos);
			ch_SetToDummy(character, dummy_spieler);
			ch_SetVisible(character, 0);
			*(unsigned char*) (((CH_CHARACTER_RECORD*) character)->f_34.s32 + MODEL_SELECTION_FLAG_OFFSET) &=
				MODEL_SELECTION_FLAG_MASK;
			((CH_CHARACTER_RECORD*) character)->f_8c |= 8;
			ch_CreateAction(character, 0x38, 1);
			prev_idx = idx;
		}
	}
	if (character != 0) {
		ch_DestroyCharacter(character);
	}
	d2_DestroyElement(prev_btn);
	d2_DestroyElement(next_btn);
	d2_DestroyElement(confirm_btn);
	return selected;
}
#if defined(REBREW_GOLD)
#undef d2_PlayerHeadIcon
#undef d2_PlayerGender
#undef str_empty
#endif
#undef MODEL_CONTROL_VALUE
#undef MODEL_CONTROL_FLAGS
#undef MODEL_SELECTION_NAME
#undef MODEL_SELECTION_FLAG_OFFSET
#undef MODEL_SELECTION_FLAG_MASK
#undef MODEL_SELECTION_CALLBACK

/* 5. d2_RunParentProfessionSelection (GOLDTL 0x0053c560) */

#define PARENT_PREVIOUS_FORM (d2_HistoryMessageBoxForm)
#if defined(REBREW_GOLD)
#define PARENT_MODEL_NN_FRAU "zigeunerin_FRAU"
#define PARENT_MODEL_HW_FRAU "handwerkerin2_FRAU"
#define PARENT_MODEL_KAMPF_MANN "offizier_SOLDAT"
#define PARENT_MODEL_RH_FRAU "buergerin_FRAU"
#define PARENT_FLOOR_FLAGS 0x1c70
#define PARENT_CLICKED_FIGURE 0x200
#else
#define PARENT_MODEL_NN_FRAU "zigeunerin_FRAU"
#define PARENT_MODEL_HW_FRAU "handwerkerin2_FRAU"
#define PARENT_MODEL_KAMPF_MANN "offizier_SOLDAT"
#define PARENT_MODEL_RH_FRAU "buergerin_FRAU"
#define PARENT_FLOOR_FLAGS 0x8036
#define PARENT_CLICKED_FIGURE 0x204
#endif
/* ADDRESS: GOLD 0x00535a60 */
/* ADDRESS: GOLDTL 0x0053c560 */
/* ADDRESS: GOLDDETL 0x00523d60 */
/* ADDRESS: GOLDDE 0x005359f0 */
int d2_RunParentProfessionSelection(void)
{
	int ret = 0;
	Figure* rhFrau;
	Figure* rhMann;
	Figure* hwMann;
	Figure* vhFrau;
	Figure* kampfMann;
	Figure* nnFrau;
	Figure* vhMann;
	Figure* hwFrau;
	char* spr;
	Figure* nnMann;
	Vec3 parentB;
	int oldSound;
	float parentA[4];
	int mode;
	int i;
	char buf[6][48] = {
		"dummy_GROSSVATER_VAETERLICH",
		"dummy_GROSSMUTTER_VAETERLICH",
		"dummy_GROSSVATER_MUETTERLICH",
		"dummy_GROSSMUTTER_MUETTERLICH",
		"dummy_VATER",
		"dummy_MUTTER"
	};
	int flag = 1;
	int obj;
	Figure* obj2;
	char* found;
	int base;
	int sub;
	int empty;
	VirtFn callback;

	spr = 0;
	memset(&d2_ParentSelection, 0, sizeof(d2_ParentSelection));
	memset(d2_ParentSelection.slots, -1, sizeof(d2_ParentSelection.slots));
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(1, 0);
	base = d3_ActiveScene;
	if (base != 0) {
		sub = *(int*) (base + 0x3c8);
		if (sub != 0) {
			callback = *(VirtFn*) (sub + 0x210);
			if (callback != 0) {
				callback(base, 4, sub + 0x214, 0);
			}
		}
	}
	oldSound = evt_LastGfxScriptId;
	if (d3_CurrentFloor != 0) {
		base = d3_CurrentFloor;
		*(unsigned char*) (base + PARENT_FLOOR_FLAGS) = ((*(unsigned char*) (base + PARENT_FLOOR_FLAGS) & 0xeb) | 8);
	}
	memset(&obj2, 0, sizeof(obj2));
	nnMann = ch_CreateCharacterAtSceneObject("dummy_NACHT_UND_NEBEL_MANN", "dieb_MANN2", (int) obj2);
	nnFrau = ch_CreateCharacterAtSceneObject("dummy_NACHT_UND_NEBEL_FRAU", (char*) PARENT_MODEL_NN_FRAU, 8);
	hwMann = ch_CreateCharacterAtSceneObject("dummy_HANDWERKSKUNST_MANN", "handwerker_MANN", 1);
	hwFrau = ch_CreateCharacterAtSceneObject("dummy_HANDWERKSKUNST_FRAU", (char*) PARENT_MODEL_HW_FRAU, 7);
	kampfMann = ch_CreateCharacterAtSceneObject("dummy_KAMPF_MANN", (char*) PARENT_MODEL_KAMPF_MANN, 4);
	vhMann = ch_CreateCharacterAtSceneObject("dummy_VERHANDELN_MANN", "buerger3_DICKER", 3);
	vhFrau = ch_CreateCharacterAtSceneObject("dummy_VERHANDELN_FRAU", "buergerin2_FRAU", 5);
	rhMann = ch_CreateCharacterAtSceneObject("dummy_RHETORIK_MANN", "priester_KUTTE", 2);
	rhFrau = ch_CreateCharacterAtSceneObject("dummy_RHETORIK_FRAU", (char*) PARENT_MODEL_RH_FRAU, 6);
	obj = d2_LoadForm((int) obj2, (int) obj2, "Menu\\CHOOSECITY_HEADER");
	d2_CenterForm(obj, 1);
	i = 4;
	d3_InitSkyLayer("Sky_Mittel_02");
	d3_BlendSceneLightingPreset(i, (int) obj2, 1.0f, 1);
	if (PARENT_PREVIOUS_FORM != -1) {
		d2_DestroyForm(PARENT_PREVIOUS_FORM);
		PARENT_PREVIOUS_FORM = -1;
	}
	d2_SuppressOverlay = (int) obj2;
	while (main_RunFrameLoop((int) d2_RunParentProfessionSelection, 0x12d6) != 0) {
		memset(&empty, -1, sizeof(empty));
		if (flag != (int) obj2) {
			for (i = 4; i < 6; i++) {
				if (d2_ParentSelection.slots[i] == empty) {
					break;
				}
			}
			if (i < 6) {
				d2_SetForm(obj, (int) obj2);
				io_AppendText(str_dollar_C);
				io_AppendText((char*) (0x1ae6), i + 0x1aea);
				if (i % 2) {
					parentA[0] = *(float*) (d3_ActiveCamera + 0xfc);
					parentA[1] = *(float*) (d3_ActiveCamera + 0x100);
					parentA[2] = *(float*) (d3_ActiveCamera + 0x104);
					parentB.a = *(float*) (d3_ActiveCamera + 0x108);
					parentB.b = *(float*) (d3_ActiveCamera + 0x10c);
					parentB.c = *(float*) (d3_ActiveCamera + 0x110);
				}
				else {
					parentA[0] = *(float*) (d3_ActiveCamera + 0xe4);
					parentA[1] = *(float*) (d3_ActiveCamera + 0xe8);
					parentA[2] = *(float*) (d3_ActiveCamera + 0xec);
					parentB.a = *(float*) (d3_ActiveCamera + 0xf0);
					parentB.b = *(float*) (d3_ActiveCamera + 0xf4);
					parentB.c = *(float*) (d3_ActiveCamera + 0xf8);
				}
				d3_FreeObjectAnimation(d3_ActiveCamera);
				d3_CameraAnimating = (int) obj2;
				d3_ActiveCameraAnimation = (int) obj2;
				d3_AnimateObjectTransform(d3_ActiveCamera, (Vec3*) parentA, &parentB, 0x50, 8);
			}
			flag = 0;
		}
		if (io_RightButtonReleased != (int) obj2) {
			d2_DialogCloseRequested = 1;
		}
		if ((int) sv_ClickedObjekt != (int) obj2) {
			obj2 = (Figure*) *(int*) ((int) sv_ClickedObjekt + PARENT_CLICKED_FIGURE);
			if (obj2 != 0) {
				if (obj2->target == -1) {
					mode = 0;
					if (obj2 == nnMann || obj2 == nnFrau) {
						mode = 2;
					}
					else if (obj2 == vhMann || obj2 == vhFrau) {
						mode = 0;
					}
					else if (obj2 == kampfMann) {
						mode = 3;
					}
					else if (obj2 == rhMann || obj2 == rhFrau) {
						mode = 4;
					}
					else if (obj2 == hwMann || obj2 == hwFrau) {
						mode = 1;
					}
					if (i % 2) {
						if (obj2 == nnFrau || obj2 == vhFrau || obj2 == rhFrau || obj2 == hwFrau) {
							i = 5;
							goto slot_found;
						}
					}
					else if (
						obj2 == nnMann || obj2 == vhMann || obj2 == rhMann || obj2 == hwMann || obj2 == kampfMann
					) {
						i = 4;
					slot_found:
						d2_ParentSelection.slots[i] = mode;
						obj2->target = i;
						found = d3_FindSceneObject(0, 0x100, 0, buf[i]);
						if (found != 0) {
							ch_QueueWalkToDummyRotate((char*) obj2, found);
						}
					}
				}
				flag = 1;
			}
		}
		memset(&obj2, 0, sizeof(obj2));
		if (i >= 6) {
			d2_SetForm(obj, (int) obj2);
			io_AppendText(str_dollar_C);
			d2_SetFormVisibility(obj, (int) obj2);
			d3_FreeObjectAnimation(d3_ActiveCamera);
			d3_CameraAnimating = (int) obj2;
			d3_ActiveCameraAnimation = (int) obj2;
			d3_AnimateObjectTransform(
				d3_ActiveCamera,
				(Vec3*) (d3_ActiveCamera + 0x114),
				(Vec3*) (d3_ActiveCamera + 0x120),
				0x50,
				8
			);
			if (d2_RunChooseTalentDialog()) {
				if (d2_ShowChooseProfessionDialog(0xc6) &&
					d2_ChooseCharacterModel((unsigned char) d2_MenuPlayerSetup[3])) {
					d2_DialogCloseRequested = 1;
					ret = 1;
					goto next_frame;
				}
			}
			else {
				d2_DialogCloseRequested = 1;
				ret = (int) obj2;
			}
			if (ret == (int) obj2) {
				d2_SetFormVisibility(obj, 1);
			}
		}
	next_frame:;
	}
	if (ret == 1) {
		spr = (char*) d2_StartScreenFade((int) obj2, (int) obj2, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 0x5a, 1);
		while ((*(unsigned char*) spr & 4) == 0) {
			main_RunFrameLoop((int) obj2, 0xc6);
		}
	}
	if (nnMann != obj2) {
		ch_DestroyCharacter((char*) nnMann);
	}
	if (nnFrau != obj2) {
		ch_DestroyCharacter((char*) nnFrau);
	}
	if (hwMann != obj2) {
		ch_DestroyCharacter((char*) hwMann);
	}
	if (hwFrau != obj2) {
		ch_DestroyCharacter((char*) hwFrau);
	}
	if (kampfMann != obj2) {
		ch_DestroyCharacter((char*) kampfMann);
	}
	if (vhMann != obj2) {
		ch_DestroyCharacter((char*) vhMann);
	}
	if (vhFrau != obj2) {
		ch_DestroyCharacter((char*) vhFrau);
	}
	if (rhFrau != obj2) {
		ch_DestroyCharacter((char*) rhFrau);
	}
	if (rhMann != obj2) {
		ch_DestroyCharacter((char*) rhMann);
	}
	if (obj != -1) {
		d2_DestroyForm(obj);
	}
	if (oldSound != -1) {
		found = evt_FindScriptById(oldSound);
		if (found != (char*) obj2) {
			evt_RequestScriptExit(found);
		}
		evt_WaitForScriptExit(oldSound);
	}
	if (*(int*) (d3_ActiveScene + 0xb0) != (int) obj2) {
		d3sm_Destroy((void*) *(int*) (d3_ActiveScene + 0xb0));
		*(int*) (d3_ActiveScene + 0xb0) = (int) obj2;
	}
	d3_DestroySkyLayer();
	base = d3_ActiveScene;
	if (base != (int) obj2) {
		sub = *(int*) (base + 0x3c8);
		if (sub != (int) obj2) {
			callback = *(VirtFn*) (sub + 0x294);
			if (callback != (VirtFn) obj2) {
				callback(base, 5, sub + 0x298, (int) obj2);
			}
		}
	}
	d3_FreeObjectAnimation(d3_ActiveCamera);
	d3_CameraAnimating = (int) obj2;
	d3_ActiveCameraAnimation = (int) obj2;
	if (spr != (char*) obj2) {
		d2_ReleaseOverlaySprite(spr);
	}
	return ret;
}
#undef PARENT_PREVIOUS_FORM
#undef PARENT_MODEL_NN_FRAU
#undef PARENT_MODEL_HW_FRAU
#undef PARENT_MODEL_KAMPF_MANN
#undef PARENT_MODEL_RH_FRAU
#undef PARENT_FLOOR_FLAGS
#undef PARENT_CLICKED_FIGURE

/* 6. d2_ShowChooseProfessionDialog (GOLDTL 0x0053cd40) */

#if defined(REBREW_GOLD)
#define PROFESSION_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_04c)
#define PROFESSION_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define PROFESSION_CONTROL_LABEL(id) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[id] + 0xbc)
#define PROFESSION_CONTROL_COLOR(id) (*(int*) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[id] + 0x1bc))
#else
#define PROFESSION_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_05c)
#define PROFESSION_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define PROFESSION_CONTROL_LABEL(id) ((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0xcc)
#define PROFESSION_CONTROL_COLOR(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_1cc)
#endif

/* ADDRESS: GOLDDETL 0x00524540 */
/* ADDRESS: GOLD 0x00536240 */
/* ADDRESS: GOLDDE 0x0058b880 */
int d2_ShowChooseProfessionDialog(int flags)
{
#if defined(REBREW_GOLD)
	int list;
	int result;
	int window;
	int entries[22];
	int i;
	int profession;
	int id;
	char* src;
	char* dst;
	char ch;
	int columns = 3;

	result = 0;
	entries[0] = 1;
	entries[1] = 2;
	entries[2] = columns;
	entries[3] = 4;
	entries[4] = 5;
	entries[5] = 6;
	entries[6] = 7;
	entries[7] = 11;
	entries[8] = 13;
	entries[9] = 14;
	entries[10] = 15;
	window = d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
	d2_CenterDialogWindows(window);
	d2_SetForm(window, 0);
	io_AppendText((char*) 0x1afa);
	list = d2_CreateRadioGroup(0);

	i = 0;
	do {
		profession = entries[i];
		id = d2_AddElementToWindow(
			(i % columns) * 96 + 100,
			(i / columns * 5 + 5) * 16,
			profession + 0x5a1,
			d2_CurrentWindowId
		);
		entries[i + 11] = id;
		((struct control*) d2_Controls)[id].value = 1;
		((struct control*) d2_Controls)[id].flags = columns;
		src = txt_TextEntries[494 + profession];
		dst = ((struct control*) d2_Controls)[id].label;
		do {
			ch = *src++;
			*dst++ = ch;
		} while (ch != 0);
		((struct control*) d2_Controls)[id].color = 0x56;
		d2_AddToRadioGroup(list, id);
	} while (++i < 11);

	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) d2_ShowChooseProfessionDialog, flags)) {
		d2_UpdateRadioGroup(list);
		if (d2_DialogButtonAction != -1) {
			i = 0;
			do {
				if (d2_CurrentElementId == entries[i + 11]) {
					g_75e5a3 = gm_GetRangeStatId(entries[i], 1);
					d2_DialogCloseRequested = 1;
					result = 1;
					break;
				}
			} while (++i < 11);
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(window);
	return result;
#else
	int list;
	int result;
	int h;
	int types[11];
	int ids[11];
	int i;
	int t;
	int id;

	result = 0;
	types[0] = 1;
	types[1] = 2;
	types[2] = 3;
	types[3] = 4;
	types[4] = 5;
	types[5] = 6;
	types[6] = 7;
	types[7] = 0xb;
	types[8] = 0xd;
	types[9] = 0xe;
	types[10] = 0xf;
	h = d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x1afa));
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 11; i++) {
		t = types[i];
		id = d2_AddElementToWindow((i % 3) * 0x60 + 0x64, (i / 3 * 5 + 5) * 0x10, t + 0x5a1, d2_CurrentWindowId);
		ids[i] = id;
		PROFESSION_CONTROL_VALUE(id) = 1;
		PROFESSION_CONTROL_FLAGS(id) = 3;
		strcpy(PROFESSION_CONTROL_LABEL(id), txt_TextEntries[494 + t]);
		PROFESSION_CONTROL_COLOR(id) = 0x56;
		d2_AddToRadioGroup(list, id);
	}
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((int) d2_ShowChooseProfessionDialog, flags) != 0) {
		d2_UpdateRadioGroup(list);
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < 11; i++) {
				if (d2_CurrentElementId == ids[i]) {
					(*(unsigned char*) &g_7e23e3) = gm_GetRangeStatId(types[i], 1);
					d2_DialogCloseRequested = 1;
					result = 1;
					break;
				}
			}
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
#endif
}
#undef PROFESSION_CONTROL_VALUE
#undef PROFESSION_CONTROL_FLAGS
#undef PROFESSION_CONTROL_LABEL
#undef PROFESSION_CONTROL_COLOR

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* 7. d2_RunChooseMissionWarning (GOLDTL 0x0053cf30) */

int d2_RunChooseMissionWarning(void)
{
	int r;
	int h;

	gm_RandomSeed = timeGetTime();
	r = gm_PickRandomMissionEntry(gm_SelectedMissionIndex);
	if (gm_PlayerCount > 1) {
		h = d2_LoadForm(0, 0, "Menu\\GET_MISSION_WARNING");
		d2_CenterDialogWindows(h);
		d2_SetForm(h, 0);
		io_AppendText((char*) (0x1adc));
		io_AppendText((char*) (0x1add));
		while (main_RunFrameLoop((int) d2_RunChooseMissionWarning, 0xc6) != 0) {
			if (d2_DialogButtonAction == 2) {
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction == 1) {
				r = 0;
				d2_DialogCloseRequested = 1;
			}
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
				r = 0;
			}
		}
		if (h != -1) {
			d2_DestroyForm(h);
		}
	}
	if (r != 0) {
		d2_ShowMissionSpecDialog(r, 0xc6);
	}
	g_7e242c = r;
	return r;
}
#endif

/* 8. d2_ShowChoosePlayerDialog (GOLDTL 0x0053d020) */

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0053d020 */
unsigned int d2_ShowChoosePlayerDialog(int flags)
{
	int items[8];
	int sel;
	unsigned int changed;
	int win;
	int n;
	int i;
	int slot;
	int id;
	int w3;
	int w4;
	int elementAddress;
	int found;
	int r3;
	int r4;
	char* src;
	char* dst;
	char ch;

	sel = -1;
	changed = 0;
	win = d2_LoadForm(0, 0, "Menu\\CHOOSEPLAYER_NEW");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 1);
	io_AppendText((char*) (0x1acf), d2_SelectedPlayerName);
	d2_SetForm(win, 2);
	n = (*(int*) (d2_WindowMetricsView + d2_CurrentWindowId * 0x3cc) - 0x20) / 0x30;
	for (i = 0; i < 8; i++) {
		slot = d2_AddElementToWindow((i % n) * 0x30, (i / n) * 0x30, i + 0x59a, d2_CurrentWindowId);
		items[i] = slot;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_058 = 1;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_038 = 0;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_03c = 0;
		((D2_CONTROL_TL*) d2_Controls)[slot].value_060 = 1;
	}
	for (i = 0; i < 8; i++) {
		if (d2_PlayerCoatOfArms == i + 0x59a) {
			slot = items[i];
			((D2_CONTROL_TL*) d2_Controls)[slot].disabled = 1;
			((D2_CONTROL_TL*) d2_Controls)[slot].value_068 = 1;
			((D2_CONTROL_TL*) d2_Controls)[slot].value_060 = 0;
			((D2_CONTROL_TL*) d2_Controls)[slot].value_03c = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (((D2_CONTROL_TL*) d2_Controls)[items[i]].disabled == 0) {
			((D2_CONTROL_TL*) d2_Controls)[items[i]].value_038 = 1;
			((D2_CONTROL_TL*) d2_Controls)[items[i]].value_03c = 1;
			sel = items[i];
			break;
		}
	}
	d2_SetForm(win, 3);
	r3 = d2_GetWindowListItem(win, 3, io_AppendText((char*) ((int) "%2mt"), 0x489, 0x489));
	d2_SetForm(win, 4);
	r4 = d2_GetWindowListItem(win, 4, io_AppendText((char*) ((int) "%2mt"), 0x486, 0x486));
	w3 = d2_GetWindowListItem(win, 0, 3);
	w4 = d2_GetWindowListItem(win, 0, 5);
	*(unsigned int*) (d2_BildArgument2 + ((D2_CONTROL_TL*) d2_Controls)[w3].value_088 * 0x160) = 0xc;
	*(unsigned int*) (d2_BildArgument2 + ((D2_CONTROL_TL*) d2_Controls)[w4].value_088 * 0x160) = 0xc;
	if (d2_PlayerFirstName[0]) {
		d2_SetElementValue(w3, d2_PlayerFirstName);
		d2_SetElementValue(w4, d2_PlayerFamilyName);
		for (i = 0; i < 8; i++) {
			if (((D2_CONTROL_TL*) d2_Controls)[items[i]].value_008 == d2_PlayerCoatOfArms) {
				((D2_CONTROL_TL*) d2_Controls)[items[i]].value_038 = 1;
				((D2_CONTROL_TL*) d2_Controls)[items[i]].value_03c = 1;
				sel = items[i];
				break;
			}
		}
	}
	d2_ResetSelectionAndInput();
	id = main_RunFrameLoop((int) d2_ShowChoosePlayerDialog, flags);
	while (id) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			d2_MenuPlayerSetup[0] = 0;
			d2_MenuPlayerSetup[1] = 0;
			d2_MenuPlayerSetup[2] = 0x12;
			*(int*) (d2_MenuPlayerSetup + 4) = ((D2_CONTROL_TL*) d2_Controls)[sel].value_008;
			d2_MenuPlayerSetup[8] = (d2_GetControlValue(r3) + 'w');
			d2_MenuPlayerSetup[9] = (d2_GetControlValue(r4) + 'z');
			src = (char*) d2_GetControlValue(w3);
			dst = d2_PlayerFirstName;
			do {
				ch = *src;
				src++;
				*dst = ch;
				dst++;
			} while (ch);
			src = (char*) d2_GetControlValue(w4);
			dst = d2_PlayerFamilyName;
			do {
				ch = *src;
				src++;
				*dst = ch;
				dst++;
			} while (ch);
			d2_DialogCloseRequested = 1;
			changed = 1;
		}
		else if (d2_DialogButtonAction >= 0x59a && d2_DialogButtonAction < 0x5a2) {
			for (i = 0; i < 8; i++) {
				elementAddress = (int) &((D2_CONTROL_TL*) d2_Controls)[items[i]];
				found = 0;
				if (elementAddress != tp_d2_HoveredControl) {
					((D2_CONTROL_TL*) d2_Controls)[items[i]].value_038 = 0;
					((D2_CONTROL_TL*) d2_Controls)[items[i]].value_03c = 0;
					((D2_CONTROL_TL*) d2_Controls)[items[i]].value_060 = 1;
				}
				else {
					sel = items[i];
					found = 1;
				}
			}
			if (!found) {
				((D2_CONTROL_TL*) d2_Controls)[sel].value_038 = 1;
				((D2_CONTROL_TL*) d2_Controls)[sel].value_03c = 1;
			}
		}
		id = main_RunFrameLoop((int) d2_ShowChoosePlayerDialog, flags);
	}
	d2_DestroyForm(win);
	return changed;
}
#endif

/* 9. d2_RunChoosePlayerDialog (GOLDTL 0x0053d490) */

#if defined(REBREW_GOLD)
#define d2_PlayerFirstName (d2_MenuPlayerSetup + 0x0a)
#define d2_PlayerFamilyName (d2_MenuPlayerSetup + 0x2a)
#define d2_PlayerCoatOfArms (*(int*) (d2_MenuPlayerSetup + 0x04))
#define d2_PlayerGender (d2_MenuPlayerSetup[0x08])
#define d2_PlayerFaith (d2_MenuPlayerSetup[0x09])
#define g_7e23e1 (*(unsigned char*) (d2_MenuPlayerSetup + 1))
#define g_7e23e2 (*(unsigned char*) (d2_MenuPlayerSetup + 2))
#define PLAYER_WINDOW_EXTENT (*(short*) (((int) d2_Windows + 0x8) + d2_CurrentWindowId * 0x3c4))
#define PLAYER_CONTROL_ADDRESS(id) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_048)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_028)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].value_02c)
#define PLAYER_CONTROL_DIRTY(id) (*(int*) (PLAYER_CONTROL_ADDRESS(id) + 0x50))
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].flags_1c0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].resource_id)
#define PLAYER_CONTROL_STRING(id) ((char*) d2_GetControlValue(id))
#else
#define PLAYER_WINDOW_EXTENT (*(int*) (d2_CurrentWindowId * 0x3cc + PLAYER_WINDOW_HEIGHT))
#define PLAYER_CONTROL_ADDRESS(id) ((char*) &((D2_CONTROL_TL*) d2_Controls)[id])
#define PLAYER_CONTROL_VISIBLE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_058)
#define PLAYER_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_038)
#define PLAYER_CONTROL_STATE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_03c)
#define PLAYER_CONTROL_DIRTY(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_060)
#define PLAYER_CONTROL_FLAGS(id) (((D2_CONTROL_TL*) d2_Controls)[id].flags_1d0)
#define PLAYER_CONTROL_RESOURCE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_008)
#define PLAYER_CONTROL_STRING(id) ((char*) d2_GetControlValue(id))
#endif

#if defined(REBREW_GOLD)
#define PLAYER_RADIO_SELECTED ((int) d2_RadioGroups + 0x8)
#define PLAYER_RADIO_IDS ((int) d2_RadioGroups + 0xc)
#elif defined(REBREW_GOLDDETL)
#define PLAYER_WINDOW_HEIGHT ((int) d2_Windows + 0xc)
#define PLAYER_RADIO_SELECTED ((int) d2_RadioGroups + 0x8)
#define PLAYER_RADIO_IDS ((int) d2_RadioGroups + 0xc)
#else
#define PLAYER_WINDOW_HEIGHT ((int) d2_Windows + 0xc)
#define PLAYER_RADIO_SELECTED ((int) d2_RadioGroupItems)
#define PLAYER_RADIO_IDS ((int) &d2_RadioGroups + 0xc)
#endif
/* ADDRESS: GOLD 0x00536430 */
/* ADDRESS: GOLDTL 0x0053d490 */
/* ADDRESS: GOLDDETL 0x00524730 */
/* ADDRESS: GOLDDE 0x005361d0 */
int d2_RunChoosePlayerDialog(int flags, int is_mission)
{
	char buf[0x100];
	char itoa_buf[0x30];
	int row_ids[4];
	int coat_element_ids[8];
	int firstNameField;
	int surnameField;
	int close_button_id;
	int list;
	int dlg;
	int gender_group;
	int faith_group;
	int rows;
	int wizard_step;
	int result;
	int i;
	char redraw;
	char* s;
	int gender1;
	int gender0;
	int faith0;
	int faith1;

	redraw = 1;
	result = 0;
	wizard_step = 0;
	GetPrivateProfileStringA("Network", "Name", "Vorname", d2_PlayerFirstName, 0x20, io_GameIniPath);
	GetPrivateProfileStringA("Network", "Familienname", "Nachname", d2_PlayerFamilyName, 0x20, io_GameIniPath);
	d2_PlayerCoatOfArms = GetPrivateProfileIntA("Network", "Wappen", 0, io_GameIniPath) + 0x59a;
	d2_PlayerGender = GetPrivateProfileIntA("Network", "Geschlecht", 0, io_GameIniPath);
	d2_PlayerFaith = GetPrivateProfileIntA("Network", "Glauben", 0, io_GameIniPath);
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSEPLAYER");
	d2_CenterDialogWindows(dlg);
	txt_GetCitySelectInfo(d2_SelectedPlayerName, buf);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1acf), buf);
	firstNameField = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1ad0), 0x1ad2));
	d2_SetForm(dlg, 2);
	surnameField = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1ad1), 0x1ad3));
	d2_SetForm(dlg, 3);
	io_AppendText((char*) (0x1ad4));
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, row_ids, 2, (int) txt_TextEntries[6869], (int) txt_TextEntries[6870]);
	gender0 = row_ids[0];
	gender1 = row_ids[1];
	d2_SetForm(dlg, 4);
	io_AppendText((char*) (0x1ad7));
	d2_CreateButtonRow(d2_CurrentWindowId, 0x1c, row_ids, 2, (int) txt_TextEntries[6872], (int) txt_TextEntries[6873]);
	faith0 = row_ids[0];
	faith1 = row_ids[1];
	d2_SetForm(dlg, 5);
	io_AppendText((char*) (0x1adb));
	rows = (PLAYER_WINDOW_EXTENT - 0x20) / 0x30;
	list = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		coat_element_ids[i] =
			d2_AddElementToWindow((i % rows) * 0x30 + 0x50, (i / rows) * 0x30 + 0x20, i + 0x59a, d2_CurrentWindowId);
		PLAYER_CONTROL_VISIBLE(coat_element_ids[i]) = 1;
		PLAYER_CONTROL_VALUE(coat_element_ids[i]) = 0;
		PLAYER_CONTROL_STATE(coat_element_ids[i]) = 0;
		PLAYER_CONTROL_DIRTY(coat_element_ids[i]) = 1;
		PLAYER_CONTROL_FLAGS(coat_element_ids[i]) = 3;
		d2_AddToRadioGroup(list, coat_element_ids[i]);
	}
	d2_SetForm(dlg, 6);
	close_button_id = d2_GetWindowListItem(dlg, 6, io_AppendText((char*) (0x7e)));
	d2_SetElementValue(firstNameField, d2_PlayerFirstName);
	d2_SetElementValue(surnameField, d2_PlayerFamilyName);
	for (i = 0; i < 8; i++) {
		if (PLAYER_CONTROL_RESOURCE(coat_element_ids[i]) == d2_PlayerCoatOfArms) {
			d2_SelectRadioGroup(list, i);
			break;
		}
	}
	d2_SetBildArgument(firstNameField, 0xc);
	d2_SetBildArgument(surnameField, 0xc);
	gender_group = d2_CreateRadioGroup(2, gender0, gender1);
	d2_SelectRadioGroup(gender_group, *(int*) &d2_PlayerGender & 0xff);
	faith_group = d2_CreateRadioGroup(2, faith0, faith1);
	d2_SelectRadioGroup(faith_group, d2_PlayerFaith & 0xff);
	d2_ResetSelectionAndInput();
	io_LastKeyScancode = 0;
	for (;;) {
		if (io_RightButtonReleased != 0 || (d2_DialogButtonAction != -1 && d2_CurrentElementId == close_button_id) ||
			io_LastKeyScancode == 1) {
			if (wizard_step == 0 && is_mission == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				wizard_step--;
				redraw = 1;
			}
		}
		if (redraw != 0) {
			for (i = 0; i < 5; i++) {
				int id = d2_GetWindowListItem(dlg, 0, i);
				if (i <= wizard_step) {
					d2_SetSlotVisibility(id, 1);
				}
				else {
					d2_SetSlotVisibility(id, 0);
				}
			}
			if (wizard_step == 0) {
				d2_SelectControl(firstNameField);
			}
			else if (wizard_step == 1) {
				d2_SelectControl(surnameField);
			}
			redraw = 0;
		}
		if (wizard_step == 0) {
			if (io_LastKeyScancode == 0x1c) {
				s = PLAYER_CONTROL_STRING(firstNameField);
				strcpy(d2_PlayerFirstName, s);
				wizard_step = 1;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (wizard_step == 1) {
			if (io_LastKeyScancode == 0x1c) {
				s = PLAYER_CONTROL_STRING(surnameField);
				strcpy(d2_PlayerFamilyName, s);
				wizard_step = 2;
				redraw = 1;
				io_LastKeyScancode = 0;
			}
		}
		else if (wizard_step == 2) {
			d2_UpdateRadioGroup(gender_group);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == gender0) {
					d2_PlayerGender = 0;
					wizard_step = 3;
					redraw = 1;
				}
				else if (d2_CurrentElementId == gender1) {
					d2_PlayerGender = 1;
					wizard_step = 3;
					redraw = 1;
				}
			}
		}
		else if (wizard_step == 3) {
			d2_UpdateRadioGroup(faith_group);
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == faith1) {
					d2_PlayerFaith = 1;
					wizard_step = 4;
					redraw = 1;
				}
				else if (d2_CurrentElementId == faith0) {
					d2_PlayerFaith = 0;
					wizard_step = 4;
					redraw = 1;
				}
			}
		}
		else if (wizard_step == 4) {
			d2_UpdateRadioGroup(list);
			if (io_LastKeyScancode == 0x1c) {
				wizard_step = 5;
				redraw = 1;
			}
			if (d2_DialogButtonAction >= 0x59a && d2_DialogButtonAction < 0x5a2) {
				for (i = 0; i < 8; i++) {
					if (PLAYER_CONTROL_ADDRESS(coat_element_ids[i]) != (char*) tp_d2_HoveredControl) {
						PLAYER_CONTROL_VALUE(coat_element_ids[i]) = 0;
						PLAYER_CONTROL_STATE(coat_element_ids[i]) = 0;
						PLAYER_CONTROL_DIRTY(coat_element_ids[i]) = 1;
					}
				}
				wizard_step++;
			}
		}
		else if (wizard_step == 5) {
			d2_MenuPlayerSetup[0] = 0;
			g_7e23e1 = 0;
			g_7e23e2 = 0x12;
			d2_PlayerCoatOfArms = PLAYER_CONTROL_RESOURCE(
				((int*) PLAYER_RADIO_IDS)[list * 35 + ((int*) PLAYER_RADIO_SELECTED)[list * 35]]
			);
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (gm_SelectedMissionIndex != -1 && is_mission != 0) {
				result = 1;
			}
			else {
				result = 1;
			}
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((int) d2_RunChoosePlayerDialog, flags) == 0) {
			d2_ClearRadioGroup(gender_group);
			d2_ClearRadioGroup(faith_group);
			d2_ClearRadioGroup(list);
			d2_DestroyForm(dlg);
			WritePrivateProfileStringA("Network", "Name", d2_PlayerFirstName, io_GameIniPath);
			WritePrivateProfileStringA("Network", "Familienname", d2_PlayerFamilyName, io_GameIniPath);
			itoa(d2_PlayerCoatOfArms - 0x59a, itoa_buf, 10);
			WritePrivateProfileStringA("Network", "Wappen", itoa_buf, io_GameIniPath);
			itoa(*(int*) &d2_PlayerGender & 0xff, itoa_buf, 10);
			WritePrivateProfileStringA("Network", "Geschlecht", itoa_buf, io_GameIniPath);
			itoa(d2_PlayerFaith & 0xff, itoa_buf, 10);
			WritePrivateProfileStringA("Network", "Glauben", itoa_buf, io_GameIniPath);
			return result;
		}
	}
}
#if defined(REBREW_GOLD)
#undef d2_PlayerFirstName
#undef d2_PlayerFamilyName
#undef d2_PlayerCoatOfArms
#undef d2_PlayerGender
#undef d2_PlayerFaith
#undef g_7e23e1
#undef g_7e23e2
#endif
#undef PLAYER_WINDOW_EXTENT
#undef PLAYER_CONTROL_ADDRESS
#undef PLAYER_CONTROL_VISIBLE
#undef PLAYER_CONTROL_VALUE
#undef PLAYER_CONTROL_STATE
#undef PLAYER_CONTROL_DIRTY
#undef PLAYER_CONTROL_FLAGS
#undef PLAYER_CONTROL_RESOURCE
#undef PLAYER_CONTROL_STRING
#undef PLAYER_RADIO_SELECTED
#undef PLAYER_RADIO_IDS
#ifdef PLAYER_WINDOW_HEIGHT
#undef PLAYER_WINDOW_HEIGHT
#endif

/* 10. d2_RunChooseHistoryDialog (GOLDTL 0x0053dc20) */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00536be0 */
int d2_RunChooseHistoryDialog(void)
{
	CharacterStatRecord statRecord;
	int retry;
	int again;
	int firstOption;
	int lastOption;
	int secondOption;
	int mission;
	int reenter;
	int obj;
	int radio_group;
	int intro;

	again = 0;
	retry = 0;
	secondOption = -1;
	mission = 0xff;
	reenter = 0;
	obj = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	if (main_GetLanguage()) {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac4, 0x1ac2, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_CreateRadioGroup(3, firstOption, lastOption, radio_group);
	}
	else {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac3, 0x1ac4, 0x1ac2, 0x1ac3, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		secondOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 3);
		radio_group = d2_CreateRadioGroup(4, firstOption, secondOption, lastOption, radio_group);
	}
	intro = d2_HistorySpeedMode;
	if (intro == 0) {
		d2_SelectRadioGroup(radio_group, 2);
	}
	else if (intro == 1) {
		d2_SelectRadioGroup(radio_group, 0);
	}
	else if (intro == 2) {
		d2_SelectRadioGroup(radio_group, 1);
	}
	while (main_RunFrameLoop((int) d2_RunChooseHistoryDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(radio_group);
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0 || io_LastKeyScancode == 0x1c || retry || reenter) {
			if (!reenter) {
				if (d2_CurrentElementId == firstOption) {
					hst_SetHistoryScrollModeFlag(1);
				}
				else if (d2_CurrentElementId == secondOption) {
					hst_SetHistoryScrollModeFlag(2);
				}
				else if (d2_CurrentElementId == lastOption || io_LastKeyScancode == 0x1c) {
					hst_SetHistoryScrollModeFlag(0);
				}
				d2_HistorySpeedMode = hst_HistoryTextActive;
				if (d2_HistorySpeedMode == 0) {
					d2_SelectRadioGroup(radio_group, 2);
				}
				else if (d2_HistorySpeedMode == 1) {
					d2_SelectRadioGroup(radio_group, 0);
				}
				else if (d2_HistorySpeedMode == 2) {
					d2_SelectRadioGroup(radio_group, 1);
				}
				d2_SetFormVisibility(obj, 0);
				mission = d2_RunChooseMissionDialogGold();
				d2_SetFormVisibility(obj, 1);
			}
			d2_SetFormVisibility(obj, 0);
			retry = 0;
			if (mission != 0xff || reenter) {
				*(int*) (d2_MenuPlayerSetup + 0x4c) = mission;
				if (!reenter) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/B_Persoenliches.esc"));
				}
				reenter = 0;
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				if (again == 0) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
					retry = 1;
					goto label_setvis;
				}
				intro = ((int (*)(int)) d2_RunChooseCharacterIntroDialog)(0);
				if (intro == 1) {
					d2_SuppressOverlay = intro;
					d2_HistoryMessageBoxForm = d2_OpenMessageBox(*(int*) ((char*) txt_TextEntries + 0x6be4), 0);
					if (((int (*)(int)) d2_RunParentProfessionSelection)(0) == 0) {
						d3_SelectSceneContext(0, 0);
						goto label_53dfae;
					}
					else {
						again = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (intro == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6)) {
						statRecord = gm_GetStatRecord((unsigned char) d2_MenuPlayerSetup[3]);
						*(Stats5*) (d2_MenuPlayerSetup + 0x50) = *(Stats5*) &statRecord;
						d2_PlayerHeadIcon = gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
					label_53df85:
						again = 1;
						d2_DialogCloseRequested = again;
						goto label_setvis;
					}
					d3_SelectSceneContext(0, 0);
					again = 0;
					retry = 1;
					goto label_setvis;
				}
				else if (intro == -1) {
					again = 0;
				label_53dfae:
					reenter = 1;
				}
			}
		label_setvis:
			d2_SetFormVisibility(obj, 1);
		}
		else {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = d2_DialogButtonAction;
			}
		}
	}
	d2_ClearRadioGroup(radio_group);
	d2_DestroyForm(obj);
	if (again) {
		*(int*) &gm_ClientModeFlags |= 8;
	}
	else {
		*(float*) &gm_ClientModeFlags = 0.0f;
	}
	return again;
}
#else
/* ADDRESS: GOLDTL 0x0053dc20 */
/* ADDRESS: GOLDDETL 0x00524ec0 */
/* ADDRESS: GOLDDE 0x00536980 */
int d2_RunChooseHistoryDialog(void)
{
	CharacterStatRecord statRecord;
	int retry;
	int again;
	int firstOption;
	int lastOption;
	int secondOption;
	int mission;
	int reenter;
	int obj;
	int radio_group;
	int intro;

	again = 0;
	retry = 0;
	secondOption = -1;
	mission = 0xff;
	reenter = 0;
	obj = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(obj);
	d2_SetForm(obj, 0);
	if (main_GetLanguage()) {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac4, 0x1ac2, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_CreateRadioGroup(3, firstOption, lastOption, radio_group);
	}
	else {
		radio_group = io_AppendText((char*) (0x1ac0), 0x1ac2, 0x1ac3, 0x1ac4, 0x1ac2, 0x1ac3, 0x1ac4, 1);
		firstOption = d2_GetWindowListItem(obj, 0, radio_group);
		secondOption = d2_GetWindowListItem(obj, 0, radio_group + 1);
		lastOption = d2_GetWindowListItem(obj, 0, radio_group + 2);
		radio_group = d2_GetWindowListItem(obj, 0, radio_group + 3);
		radio_group = d2_CreateRadioGroup(4, firstOption, secondOption, lastOption, radio_group);
	}
	intro = d2_HistorySpeedMode;
	if (intro == 0) {
		d2_SelectRadioGroup(radio_group, 2);
	}
	else if (intro == 1) {
		d2_SelectRadioGroup(radio_group, 0);
	}
	else if (intro == 2) {
		d2_SelectRadioGroup(radio_group, 1);
	}
	while (main_RunFrameLoop((int) d2_RunChooseHistoryDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(radio_group);
		if (io_RightButtonReleased || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2 || io_LastKeyScancode == 0x1c || retry || reenter) {
			if (!reenter) {
				if (d2_CurrentElementId == firstOption) {
					hst_SetHistoryScrollModeFlag(1);
				}
				else if (d2_CurrentElementId == secondOption) {
					hst_SetHistoryScrollModeFlag(2);
				}
				else if (d2_CurrentElementId == lastOption || io_LastKeyScancode == 0x1c) {
					hst_SetHistoryScrollModeFlag(0);
				}
				d2_HistorySpeedMode = hst_HistoryTextActive;
				if (d2_HistorySpeedMode == 0) {
					d2_SelectRadioGroup(radio_group, 2);
				}
				else if (d2_HistorySpeedMode == 1) {
					d2_SelectRadioGroup(radio_group, 0);
				}
				else if (d2_HistorySpeedMode == 2) {
					d2_SelectRadioGroup(radio_group, 1);
				}
				d2_SetFormVisibility(obj, 0);
				mission = d2_RunChooseMissionDialog();
				d2_SetFormVisibility(obj, 1);
			}
			d2_SetFormVisibility(obj, 0);
			retry = 0;
			if (mission != 0xff || reenter) {
				*(int*) (d2_MenuPlayerSetup + 0x4c) = mission;
				if (!reenter) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/B_Persoenliches.esc"));
				}
				reenter = 0;
				again = d2_RunChoosePlayerDialog(0xc6, 0);
				if (again == 0) {
					main_LoopFlags = 0x12d6;
					cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
					retry = 1;
					goto label_setvis;
				}
				intro = ((int (*)(int)) d2_RunChooseCharacterIntroDialog)(0);
				if (intro == 1) {
					d2_SuppressOverlay = intro;
					d2_HistoryMessageBoxForm = d2_OpenMessageBox(*(int*) ((char*) txt_TextEntries + 0x6be4), 0);
					if (((int (*)(int)) d2_RunParentProfessionSelection)(0) == 0) {
						d3_SelectSceneContext(0, 0);
						goto label_53dfae;
					}
					else {
						again = 1;
						d2_DialogCloseRequested = 1;
					}
				}
				else if (intro == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6)) {
						statRecord = gm_GetStatRecord((unsigned char) d2_MenuPlayerSetup[3]);
						*(Stats5*) (d2_MenuPlayerSetup + 0x50) = *(Stats5*) &statRecord;
						d2_PlayerHeadIcon = gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
					label_53df85:
						again = 1;
						d2_DialogCloseRequested = again;
						goto label_setvis;
					}
					d3_SelectSceneContext(0, 0);
					again = 0;
					retry = 1;
					goto label_setvis;
				}
				else if (intro == -1) {
					again = 0;
				label_53dfae:
					reenter = 1;
				}
			}
		label_setvis:
			d2_SetFormVisibility(obj, 1);
		}
		else {
			if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = d2_DialogButtonAction;
			}
		}
	}
	d2_ClearRadioGroup(radio_group);
	d2_DestroyForm(obj);
	if (again) {
		*(int*) &gm_ClientModeFlags |= 8;
	}
	else {
		*(int*) &gm_ClientModeFlags = 0;
	}
	return again;
}
#endif

/* 11. d2_RunChooseHistoryMenu (GOLDTL 0x0053e020) */

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0053e020 */
int d2_RunChooseHistoryMenu(void)
{
	int accepted_selection;
	int multiplayer_mission_control;
	int retry_selection;
	int dialog;
	int list_base_or_final_control_or_fade;
	int default_mission_control;
	int mission_one_control;
	int mission_two_control;
	int group;
	int r;
	Name6_53e020 profession_stats;

	accepted_selection = 0;
	retry_selection = 0;
	multiplayer_mission_control = -1;
	dialog = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	list_base_or_final_control_or_fade = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca);
	default_mission_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade);
	mission_one_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 1);
	mission_two_control = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 2);
	list_base_or_final_control_or_fade = d2_GetWindowListItem(dialog, 0, list_base_or_final_control_or_fade + 3);
	if (*&gm_PlayerCount > 1) {
		multiplayer_mission_control = d2_GetWindowListItem(dialog, 0, io_AppendText("%it[%s]", 2, 0x1acb));
	}
	if (d2_HistoryMenuSelection <= -1) {
		d2_HistoryMenuSelection = -1;
	}
	group = d2_CreateRadioGroup(
		4,
		default_mission_control,
		mission_one_control,
		mission_two_control,
		list_base_or_final_control_or_fade
	);
	r = d2_HistoryMenuSelection;
	if (r != -1) {
		d2_SelectRadioGroup(group, r + 1);
	}
	else {
		d2_SelectRadioGroup(group, 0);
	}
	d2_AddToRadioGroup(group, d2_GetWindowListItem(dialog, 0, io_AppendText((char*) (0x7e))));
	for (;;) {
		if (main_RunFrameLoop((int) d2_RunChooseHistoryMenu, 0xc6) == 0) {
			break;
		}
		d2_UpdateRadioGroup(group);
		if (io_RightButtonReleased || *(unsigned char*) &io_LastKeyScancode == 1 || *&d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		r = *&d2_DialogButtonAction;
		if (r == 2 || retry_selection) {
			retry_selection = 0;
			if (d2_CurrentElementId == default_mission_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 0xff;
			}
			else if (d2_CurrentElementId == mission_one_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 1;
			}
			else if (d2_CurrentElementId == mission_two_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 2;
			}
			else if (d2_CurrentElementId == list_base_or_final_control_or_fade) {
				*(unsigned char*) &gm_SelectedMissionIndex = 3;
			}
			else if (d2_CurrentElementId == multiplayer_mission_control) {
				*(unsigned char*) &gm_SelectedMissionIndex = 5;
			}
			r = *&gm_SelectedMissionIndex;
			d2_HistoryMenuSelection = r;
			if (r != -1) {
				d2_SelectRadioGroup(group, r + 1);
			}
			else {
				d2_SelectRadioGroup(group, 0);
			}
			d2_SetFormVisibility(dialog, 0);
			*&main_LoopFlags = 0x12d6;
			cut_EventLoopFlags = 0x12d6;
			cut_WaitForScript(cut_PlayEventScript("Startmenu/B_Persoenliches.esc"));
			accepted_selection = d2_RunChoosePlayerDialog(0xc6, 0);
			if (accepted_selection == 0) {
				*&main_LoopFlags = 0x12d6;
				cut_EventLoopFlags = 0x12d6;
				cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
			}
			else {
				r = ((int (*)(int)) d2_RunChooseCharacterIntroDialog)(0);
				if (r == 1) {
					d2_SuppressOverlay = r;
					d2_HistoryMessageBoxForm = d2_OpenMessageBox((int) txt_TextEntries[6905], 0);
					if (((int (*)(int)) d2_RunParentProfessionSelection)(0) == 0) {
						d3_SelectSceneContext(0, 0);
						retry_selection = 1;
					}
				}
				else if (r == 0) {
					if (d2_ShowChooseProfessionDialog(0xc6) != 0) {
						CharacterStatRecord tmp_stats = gm_GetStatRecord((unsigned char) d2_MenuPlayerSetup[3]);
						profession_stats = *(Name6_53e020*) &tmp_stats;
						*(Name5_53e020*) (d2_MenuPlayerSetup + 0x50) = *(Name5_53e020*) &profession_stats;
						d2_PlayerHeadIcon = gm_FindHeadIconIndex("patrizier_MANN2") + 0x639;
					}
					else {
						d3_SelectSceneContext(0, 0);
						accepted_selection = 0;
						retry_selection = 1;
					}
				}
				else if (r == -1) {
					accepted_selection = 0;
					retry_selection = 1;
				}
			}
			d2_SetFormVisibility(dialog, 1);
			if (accepted_selection != 0) {
				if (*&gm_PlayerCount >= 1) {
					*(int*) &gm_ClientModeFlags |= 8;
				}
				d2_DialogCloseRequested = 1;
				accepted_selection = 1;
			}
		}
		else {
			retry_selection = 0;
			if (r == 1) {
				d2_DialogCloseRequested = r;
			}
		}
	}
	d2_ClearRadioGroup(group);
	d2_DestroyForm(dialog);
	if (accepted_selection != 0) {
		list_base_or_final_control_or_fade =
			(int) d2_StartScreenFade(0, 0, d2_ViewportWidth, d2_ScreenHeight, "BLACK", 100, 1);
		*&main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript("Startmenu/C_Ende.esc"));
		if (list_base_or_final_control_or_fade != 0) {
			d2_ReleaseOverlaySprite((void*) list_base_or_final_control_or_fade);
			return accepted_selection;
		}
	}
	else {
		*&main_LoopFlags = 0x12d6;
		cut_EventLoopFlags = 0x12d6;
		cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
	}
	return accepted_selection;
}
#endif

/* 12. d2_ChooseHistory (GOLDTL 0x0053e420) */

#if !defined(REBREW_GOLD)
int d2_ChooseHistory(void)
{
	int option1;
	int option2;
	int option3;
	int option4;
	int option5;
	int option6;
	int result;
	int dialogHandle;
	int textStart;
	int option0;
	int radioGroup;

	result = 0;
	dialogHandle = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterDialogWindows(dialogHandle);
	d2_SetForm(dialogHandle, 0);
	textStart = io_AppendText((char*) (0x1ac5), 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca, 0x1acb, 0x1acc);
	option0 = d2_GetWindowListItem(dialogHandle, 0, textStart);
	option1 = d2_GetWindowListItem(dialogHandle, 0, textStart + 1);
	option2 = d2_GetWindowListItem(dialogHandle, 0, textStart + 2);
	option3 = d2_GetWindowListItem(dialogHandle, 0, textStart + 3);
	option4 = d2_GetWindowListItem(dialogHandle, 0, textStart + 4);
	option5 = d2_GetWindowListItem(dialogHandle, 0, textStart + 5);
	option6 = d2_GetWindowListItem(dialogHandle, 0, io_AppendText("%ia[%s]", 0x1acd));
	if (d2_HistorySelectedMission <= -1) {
		d2_HistorySelectedMission = -1;
	}
	radioGroup = d2_CreateRadioGroup(7, option0, option1, option2, option3, option4, option5, option6);
	if (d2_HistorySelectedMission != -1) {
		d2_SelectRadioGroup(radioGroup, d2_HistorySelectedMission + 1);
	}
	else {
		d2_SelectRadioGroup(radioGroup, 0);
	}
	while (main_RunFrameLoop((int) d2_ChooseHistory, 0xc6) != 0) {
		d2_UpdateRadioGroup(radioGroup);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			if (d2_CurrentElementId == option0) {
				(*(char*) &gm_SelectedMissionIndex) = -1;
			}
			else if (d2_CurrentElementId == option1) {
				(*(char*) &gm_SelectedMissionIndex) = 0;
			}
			else if (d2_CurrentElementId == option2) {
				(*(char*) &gm_SelectedMissionIndex) = 1;
			}
			else if (d2_CurrentElementId == option3) {
				(*(char*) &gm_SelectedMissionIndex) = 2;
			}
			else if (d2_CurrentElementId == option4) {
				(*(char*) &gm_SelectedMissionIndex) = 3;
			}
			else if (d2_CurrentElementId == option5) {
				(*(char*) &gm_SelectedMissionIndex) = 4;
			}
			else if (d2_CurrentElementId == option6) {
				(*(char*) &gm_SelectedMissionIndex) = 5;
			}
			d2_HistorySelectedMission = (*(char*) &gm_SelectedMissionIndex);
			if (d2_HistorySelectedMission != -1) {
				d2_SelectRadioGroup(radioGroup, d2_HistorySelectedMission + 1);
			}
			else {
				d2_SelectRadioGroup(radioGroup, 0);
			}
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ClearRadioGroup(radioGroup);
	d2_DestroyForm(dialogHandle);
	return result;
}
#endif

/* 13. d3_CreateMapTableTowerMarker (GOLDTL 0x0053e660) */

#if !defined(REBREW_GOLD)
char* d3_CreateMapTableTowerMarker(float tx, float tz)
{
	struct vec4 v;
	D3_OBJECT_VIEW_TL* p;
	D3_OBJECT_VIEW_TL* q;
	char* r;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	p = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_LINKS_OBEN");
	q = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_RECHTS_UNTEN");
	if (p == 0 || q == 0) {
		return 0;
	}
	{
		double dx;
		double dz;
		double pz;

		dx = q->positionX.f32 - p->positionX.f32;
		dz = q->positionZ.f32 - p->positionZ.f32;
		v.x = 0.0f;
		v.y = 0.0f;
		v.z = 0.0f;
		v.w = 0.0f;
		v.x = p->positionX.f32;
		v.y = p->positionY.f32;
		pz = p->positionZ.f32;
		v.x = (v.x + tx * (1.0f / 700.0f) * dx);
		v.z = (tz * (1.0f / 750.0f) * dz + pz);
	}
	r = (char*) d3_CreateSceneModelObject(0, &v, ((char*) p) + 0x84, "sp_STADTTURM");
	r[0x215] |= 1;
	((D3_OBJECT_VIEW_TL*) r)->scene_kind = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	((D3_OBJECT_VIEW_TL*) r)->pick_mask.s32 = 1;
	d3_ApplyObjectAnimation(r, "sonstiges\\wimpel_STADTTURM.baf", 1);
	return r;
}

/* 14. d3_SpawnCityMapMarker (GOLDTL 0x0053e7a0) */

/* ADDRESS: GOLDDETL 0x005252c0 */
char* d3_SpawnCityMapMarker(char* name)
{
	struct vec4 v;
	char upper[0x100];
	char dummy[0x100];
	char* p;
	char* r;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	strcpy(upper, name);
	strupr(upper);
	sprintf(dummy, "dummy_%s", upper);
	p = d3_FindSceneObject(0, 0x140, 0, dummy);
	if (p == 0) {
		return 0;
	}
	d3_TransformPoint(p, (float*) (p + 0x4c), (float*) &v);
	r = (char*) d3_CreateSceneModelObject(0, &v, &(*(struct vec4*) d3_ZeroVec4), "sp_STADTPUNKT_K");
	r[0x215] |= 1;
	((D3_OBJECT_VIEW_TL*) r)->scene_kind = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	((D3_OBJECT_VIEW_TL*) r)->pick_mask.s32 = 1;
	d3_ApplyObjectAnimation(r, "sonstiges\\STADTPUNKT_ANM_K.baf", 1);
	return r;
}
#endif

/* 15. d2_RunChooseCharacterIntroDialog (GOLDTL 0x0053e8a0) */

#if defined(REBREW_GOLD)
#define CHARACTER_INTRO_ACCEPT_ACTION 0
#else
#define CHARACTER_INTRO_ACCEPT_ACTION 2
#endif
/* ADDRESS: GOLD 0x00536fe0 */
/* ADDRESS: GOLDDETL 0x005253c0 */
/* ADDRESS: GOLDDE 0x00536d80 */
int d2_RunChooseCharacterIntroDialog(void)
{
	int result;
	int h;
	int s;
	int a;
	int list;
	int action;
	char key;

	result = 0;
	h = d2_LoadForm(0, 0, "menu\\choosecharacter_intro");
	d2_CenterDialogWindows(h);
	io_AppendText((char*) (0x1adf));
	if ((*(char*) &gm_SelectedMissionIndex) != -1) {
		io_AppendText((char*) (0x1ae0));
	}
	s = io_AppendText((char*) (0x1ae1));
	a = d2_GetWindowListItem(h, 0, s);
	list = d2_CreateRadioGroup(2, a, d2_GetWindowListItem(h, 0, s + 1));
	while (main_RunFrameLoop((int) d2_RunChooseCharacterIntroDialog, 0xc6) != 0) {
		d2_UpdateRadioGroup(list);
		key = io_LastKeyScancode;
		if (io_RightButtonReleased != 0 || key == 1) {
			result = -1;
			d2_DialogCloseRequested = 1;
		}
		action = d2_DialogButtonAction;
		if (action == CHARACTER_INTRO_ACCEPT_ACTION || key == 0x1c) {
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (action == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}
#undef CHARACTER_INTRO_ACCEPT_ACTION

/* 16. d2_RunChooseIntroMenu (GOLDTL 0x0053e9a0) */

#if defined(REBREW_GOLD)
#define INTRO_MENU_ACCEPT_ACTION 0
#else
#define INTRO_MENU_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x005254c0 */
/* ADDRESS: GOLDDE 0x00536e80 */
int d2_RunChooseIntroMenu(void)
{
	int option1;
	int option2;
	int option3;
	int option4;
	int result;
	int h;
	int s;
	int option0;
	int list;

	result = 0;
	h = d2_LoadForm(0, 0, "menu\\choosecharacter_intro");
	d2_CenterDialogWindows(h);
	gm_DifficultyLevel = io_OptDifficultyLevel;
	s = io_AppendText((char*) (0x1abf));
	option0 = d2_GetWindowListItem(h, 0, s);
	option1 = d2_GetWindowListItem(h, 0, s + 1);
	option2 = d2_GetWindowListItem(h, 0, s + 2);
	option3 = d2_GetWindowListItem(h, 0, s + 3);
	option4 = d2_GetWindowListItem(h, 0, s + 4);
	list = d2_CreateRadioGroup(6, option0, option1, option2, option3, option4, d2_GetWindowListItem(h, 0, s + 5));
	d2_SelectRadioGroup(list, gm_DifficultyLevel);
	while (main_RunFrameLoop((int) d2_RunChooseIntroMenu, 0xc6) != 0) {
		d2_UpdateRadioGroup(list);
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			result = 0;
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == INTRO_MENU_ACCEPT_ACTION || io_LastKeyScancode == 0x1c) {
			if (d2_CurrentElementId == option0) {
				gm_DifficultyLevel = 0;
			}
			else if (d2_CurrentElementId == option1) {
				gm_DifficultyLevel = 1;
			}
			else if (d2_CurrentElementId == option2) {
				gm_DifficultyLevel = 2;
			}
			else if (d2_CurrentElementId == option3) {
				gm_DifficultyLevel = 3;
			}
			else if (d2_CurrentElementId == option4) {
				gm_DifficultyLevel = 4;
			}
			result = 1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	io_OptDifficultyLevel = gm_DifficultyLevel;
	d2_ClearRadioGroup(list);
	d2_DestroyForm(h);
	return result;
}
#undef INTRO_MENU_ACCEPT_ACTION

/* 17. d2_RunChooseOpponentsDialog (GOLDTL 0x0053eb60) */

#if defined(REBREW_GOLD)
#define OPPONENTS_WINDOW_HEIGHT (*(short*) (d2_CurrentWindow + 0xa))
#define OPPONENTS_NAME_FORMAT "%s %c"
#define OPPONENTS_ACCEPT_ACTION 0
#else
#define OPPONENTS_WINDOW_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#define OPPONENTS_NAME_FORMAT "%s %c"
#define OPPONENTS_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDDETL 0x00525680 */
/* ADDRESS: GOLDDE 0x00537040 */
void d2_RunChooseOpponentsDialog(int n)
{
	int h;
	int ids[0x10];
	char buf[0x100];
	int w;
	int x;
	int i;
	int ok;

	h = d2_LoadForm(0, 0, "menu\\choose_opponents");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x42c5));
	d2_SetForm(h, 3);
	w = (10.0f / n * 24.0f);
	x = (OPPONENTS_WINDOW_HEIGHT - w * n) / 2 + 0xe;
	for (i = 0; i < n; i++) {
		sprintf(buf, OPPONENTS_NAME_FORMAT, txt_TextEntries[17094], i + 0x41);
		ids[i] = d2_AddWindowValueGauge(0x80, x + i * w, 0xc8, 0, 0x64, 0x7b, 0x802, d2_CurrentWindowId);
		d2_SetElementValue(ids[i], 0, 4, cm_StartingBonusChoices[i]);
		d2_SetValueGaugeFlags(ids[i], 0x82);
		d2_SetValueGaugeLabel(ids[i], buf);
		d2_SetValueGaugeStepLabels(
			ids[i],
			5,
			(int) txt_TextEntries[17095],
			(int) txt_TextEntries[17096],
			(int) txt_TextEntries[17097],
			(int) txt_TextEntries[17098],
			(int) txt_TextEntries[17099]
		);
	}
	d2_SetForm(h, 2);
	ok = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x7d)));
	while (main_RunFrameLoop((int) d2_RunChooseOpponentsDialog, 0xc6) != 0) {
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1 ||
			(d2_DialogButtonAction == OPPONENTS_ACCEPT_ACTION && d2_CurrentElementId == ok)) {
			d2_DialogCloseRequested = 1;
		}
	}
	for (i = 0; i < n; i++) {
		cm_StartingBonusChoices[i] = d2_GetControlValue(ids[i]);
	}
	d2_DestroyForm(h);
}
#undef OPPONENTS_WINDOW_HEIGHT
#undef OPPONENTS_NAME_FORMAT
#undef OPPONENTS_ACCEPT_ACTION

/* 18. d2_RunChooseCityDialog (GOLDTL 0x0053ed60) */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00537490 */
/* ADDRESS: GOLDDE 0x00537230 */
int d2_RunChooseCityDialog(int unused, int network)
{
	char langName[0x40];
	char hdr[0xfc];
	char* cities[0x40];
	char namebuf[0x100];
	int values[0x40];
	CITY_MAP_FILE_SLOT names[0x40];
	char* obj;
	char* city;
	char* image;
	char* sel;
	int win1;
	int win2;
	int tmp_ids[2];
	int ok_id;
	int info_id;
	int count;
	int i;
	int h;
	int idx;
	int result;
	int prev;
	int highlight;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(0, 0);
	d3_SetNodePosition(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x5c));
	d3_SetObjectRotation(d3_ActiveCamera, (float*) (d3_ActiveCamera + 0x90));
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 0);
	if (network == 0) {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, ".CTY", names);
	}
	else {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, ".NET", names);
	}
	for (i = 0; i < count; i++) {
		h = (int) vfs_Tfopen(names[i].path, "rb", vfs_RootDir);
		if (h == 0) {
			return 0;
		}
		if (ls_LoadSavegameHeader((void*) h, hdr) == 0) {
			CloseVfsStream((void*) h);
			return 0;
		}
		CloseVfsStream((void*) h);
		values[i] = (signed char) hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMarkerObject(hdr + 5);
		cities[i] = city;
		if (city != 0) {
			char keybuf[0x100];
			sprintf(keybuf, "_STADTAUSWAHL_%s_INFO+0", hdr + 5);
			strupr(keybuf);
			idx = txt_FindEntryIndex(keybuf);
			if (idx != -1) {
				strcpy(langName, txt_TextEntries[idx]);
			}
			else {
				strcpy(langName, hdr + 5);
			}
			sprintf(namebuf, "stadt_%s", hdr + 5);
			strcpy(city, namebuf);
			RegisterStatusText((Model*) namebuf, (int) langName, 0);
		}
	}
	city = cities[4];
	sel = city;
	if (city != 0) {
		float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		float dir[3] = {0.0f, 0.0f, 0.0f};
		pos[0] = *(float*) (city + 0x4c);
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		obj = (char*) d3_CreateSceneModelObject(0, pos, dir, "sp_STADTTURM");
		obj[0x211] |= 4;
		obj[0x212] = (obj[0x212] & 0xf7) | 4;
		d3_UpdateObjectLighting(obj);
		d3_ApplyObjectAnimation(obj, "sonstiges\\wimpel_STADTTURM.baf", 1);
	}
	d3_SetObjectVisible(city, 0);
	main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript("Startmenu/A_Stadtwahl.esc"));
	win1 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY_HEADER");
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, 1);
	d2_SetForm(win1, 0);
	io_AppendText((char*) 0x1abb);
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) d2_ScreenHeight,
		0,
		0,
		*(int*) &d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	win2 = d2_LoadForm(0, 0, "Menu\\CHOOSECITY");
	d2_CenterForm(win2, 3);
	d2_PositionFormWindows(win2, 1);
	d2_SetForm(win2, 2);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, tmp_ids, 2, (int) txt_TextEntries[17100], (int) txt_TextEntries[17101]);
	ok_id = tmp_ids[0];
	info_id = tmp_ids[1];
	while (main_RunFrameLoop((int) d2_RunChooseCityDialog, 0x10d6) != 0) {
		sv_ClickedObjekt = 0;
		image = d3_FindSceneObjectAtScreenPoint((float) io_CursorXGold, (float) io_CursorYGold, 0x60, 1);
		g_6f22e8 = image;
		if (io_LeftButtonClicked != 0) {
			sv_ClickedObjekt = image;
		}
		else if (io_RightButtonReleased != 0 || (unsigned char) io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0 && strncmp(sv_ClickedObjekt, "stadt_", 6) == 0) {
			sel = sv_ClickedObjekt;
		}
		if (sel != (char*) prev) {
			float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			float dir[3] = {0.0f, 0.0f, 0.0f};
			d2_SetForm(win2, 1);
			io_AppendText("$C");
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, (Vec3*) pos, (Vec3*) dir, 0x28, 0x20);
			for (i = 0; i < count; i++) {
				if (sel == cities[i]) {
					if (cities[i] != 0) {
						char keybuf[0x100];
						strcpy(d2_SelectedPlayerName, sel + 6);
						sprintf(keybuf, "_STADTAUSWAHL_%s_BESCHR+0", d2_SelectedPlayerName);
						strupr(keybuf);
						idx = txt_FindEntryIndex(keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) idx);
							io_AppendText("$A");
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, 0);
						highlight = values[i];
					}
				}
				else if (cities[i] != 0) {
					d3_SetObjectVisible(cities[i], 1);
				}
			}
			prev = (int) sel;
		}
		if (d2_DialogButtonAction == 0) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, 1);
				d2_SetFormVisibility(win1, 1);
				if (d2_DialogButtonAction != 0) {
					goto not_checked;
				}
			}
			if (d2_CurrentElementId == ok_id) {
				goto accepted;
			}
		}
	not_checked:
		if ((unsigned char) io_LastKeyScancode != 0x1c) {
			continue;
		}
	accepted:
		d2_SetFormVisibility(win2, 0);
		d2_SetFormVisibility(win1, 0);
		if (network != 0) {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		else {
			if (d2_RunChooseIntroMenu() != 0 && d2_RunChooseHistoryDialog() != 0) {
				d2_DialogCloseRequested = 1;
				result = 1;
				d2_SetFormVisibility(win2, 1);
			}
			d2_SetFormVisibility(win2, 1);
			d2_SetFormVisibility(win1, 1);
		}
	}
	if (win2 != -1) {
		d2_DestroyForm(win2);
	}
	if (win1 != -1) {
		d2_DestroyForm(win1);
	}
	if (obj != 0) {
		d3_ClearSlotAnimation(obj, "wimpel_STADTTURM");
		d3_DestroyObject((D3_OBJECT*) obj);
	}
	for (i = 0; i < count; i++) {
		if (cities[i] != 0) {
			d3_DestroyObject((D3_OBJECT*) cities[i]);
		}
	}
	return result;
}
#else
#define ADDR_6A41B8 ((int) ".CTY")
#define ADDR_6A41B0 ((int) ".NET")
#define CITY_ACCEPT_ACTION 2
#define CITY_HIGHLIGHT_MODEL ((int) "sp_STADTTURM")
#define CITY_HIGHLIGHT_ANIMATION ((int) "sonstiges\\wimpel_STADTTURM.baf")
#define CITY_LEAVE_SCRIPT ((int) "Startmenu/A_Stadtwahl.esc")
#define CITY_MAIN_FORM ((int) "Menu\\CHOOSECITY_HEADER")
#define CITY_INFO_FORM ((int) "Menu\\CHOOSECITY")
#define CITY_OBJECT_PREFIX ((int) "stadt_")
#define CITY_CLEAR_TEXT ((int) "$C")
#define CITY_INFO_KEY_FORMAT ((int) "_STADTAUSWAHL_%s_BESCHR+0")
#define CITY_ANIMATION_SLOT ((int) "wimpel_STADTTURM")
/* ADDRESS: GOLDTL 0x0053ed60 */
/* ADDRESS: GOLDDETL 0x00525880 */
int d2_RunChooseCityDialog(int unused, int network)
{
	char langName[0x40];
	char hdr[0xfc];
	char* cities[0x40];
	char namebuf[0x100];
	int values[0x40];
	CITY_MAP_FILE_SLOT names[0x40];
	char* obj;
	char* city;
	char* image;
	char* sel;
	int win1;
	int win2;
	int tmp_ids[2];
	int ok_id;
	int info_id;
	int count;
	int i;
	int h;
	int idx;
	int result;
	int prev;
	int highlight;

	result = 0;
	obj = 0;
	prev = 0;
	highlight = -1;
	d3_ClearSceneObjectCache();
	d2_ClearStatusTextSlots();
	d3_SelectSceneContext(0, 0);
	d3_SetNodePosition(d3_ActiveCamera, (int*) (d3_ActiveCamera + 0x5c));
	d3_SetObjectRotation(d3_ActiveCamera, (float*) (d3_ActiveCamera + 0x90));
	d3_BlendSceneLightingPreset(0, 0, 1.0f, 0);
	if (network == 0) {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B8, names);
	}
	else {
		count = vfs_ListFilesByExtension(main_CitiesDataPath, (char*) ADDR_6A41B0, names);
	}
	for (i = 0; i < count; i++) {
		h = (int) vfs_Tfopen(names[i].path, "rb", vfs_RootDir);
		if (h == 0) {
			return 0;
		}
		if (ls_LoadSavegameHeader((void*) h, hdr) == 0) {
			CloseVfsStream((void*) h);
			return 0;
		}
		CloseVfsStream((void*) h);
		values[i] = (signed char) hdr[0x30] - (*(int*) &gm_PlayerCount & 0xff);
		city = d3_SpawnCityMapMarker(hdr + 5);
		cities[i] = city;
		if (city != 0) {
			char keybuf[0x100];
			sprintf(keybuf, "_STADTAUSWAHL_%s_INFO+0", hdr + 5);
			strupr(keybuf);
			idx = txt_FindEntryIndex(keybuf);
			if (idx != -1) {
				strcpy(langName, txt_TextEntries[idx]);
			}
			else {
				strcpy(langName, hdr + 5);
			}
			sprintf(namebuf, "stadt_%s", hdr + 5);
			strcpy(city, namebuf);
			RegisterStatusText((Model*) namebuf, (int) langName, 0);
		}
	}
	city = cities[4];
	sel = city;
	if (city != 0) {
		float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		float dir[3] = {0.0f, 0.0f, 0.0f};
		pos[0] = *(float*) (city + 0x4c);
		pos[1] = *(float*) (city + 0x50);
		pos[2] = *(float*) (city + 0x54);
		obj = (char*) d3_CreateSceneModelObject(0, pos, dir, (char*) CITY_HIGHLIGHT_MODEL);
		obj[0x215] = obj[0x215] | 1;
		obj[0x216] = (obj[0x216] & 0xfd) | 1;
		d3_ApplyObjectAnimation(obj, (char*) CITY_HIGHLIGHT_ANIMATION, 1);
	}
	d3_SetObjectVisible(city, 0);
	main_LoopFlags = 0x12d6;
	cut_EventLoopFlags = 0x12d6;
	cut_WaitForScript(cut_PlayEventScript((char*) CITY_LEAVE_SCRIPT));
	win1 = d2_LoadForm(0, 0, (char*) CITY_MAIN_FORM);
	d2_CenterForm(win1, 3);
	d2_PositionFormWindows(win1, 1);
	d2_SetForm(win1, 0);
	io_AppendText((char*) (0x1abb));
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) d2_ScreenHeight,
		0.0f,
		0.0f,
		*(int*) &d3_ViewportZNear,
		*(int*) &d3_ViewportZFar,
		*(int*) &d3_ProjectionDist,
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	win2 = d2_LoadForm(0, 0, (char*) CITY_INFO_FORM);
	d2_CenterForm(win2, 3);
	d2_PositionFormWindows(win2, 1);
	d2_SetForm(win2, 2);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, tmp_ids, 2, (int) txt_TextEntries[17100], (int) txt_TextEntries[17101]);
	ok_id = tmp_ids[0];
	info_id = tmp_ids[1];
	while (main_RunFrameLoop((int) d2_RunChooseCityDialog, 0x10d6) != 0) {
		sv_ClickedObjekt = 0;
		image = d3_FindSceneObjectAtScreenPoint((float) io_ActiveCursorX, (float) io_ActiveCursorY, 0x60, 1);
		d2_HoveredSceneObject = image;
		if (io_LeftButtonClicked != 0) {
			sv_ClickedObjekt = image;
		}
		else if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (sv_ClickedObjekt != 0 && strncmp(sv_ClickedObjekt, (char*) CITY_OBJECT_PREFIX, 6) == 0) {
			sel = sv_ClickedObjekt;
		}
		if (sel != (char*) prev) {
			float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			float dir[3] = {0.0f, 0.0f, 0.0f};
			d2_SetForm(win2, 1);
			io_AppendText((char*) (CITY_CLEAR_TEXT));
			pos[0] = pos[0] + *(float*) (sel + 0x4c);
			pos[1] = pos[1] + *(float*) (sel + 0x50);
			pos[2] = pos[2] + *(float*) (sel + 0x54);
			d3_AnimateObjectTransform(obj, (Vec3*) pos, (Vec3*) dir, 0x28, 0x20);
			for (i = 0; i < count; i++) {
				if (sel == cities[i]) {
					if (cities[i] != 0) {
						char keybuf[0x100];
						strcpy(d2_SelectedPlayerName, sel + 6);
						sprintf(keybuf, (char*) CITY_INFO_KEY_FORMAT, d2_SelectedPlayerName);
						strupr(keybuf);
						idx = txt_FindEntryIndex(keybuf);
						if (idx != -1) {
							d2_SetForm(win2, 1);
							io_AppendText((char*) (idx));
							io_AppendText("$A");
							io_AppendText((char*) (idx + 1));
						}
						d3_SetObjectVisible(sel, 0);
						highlight = values[i];
					}
				}
				else if (cities[i] != 0) {
					d3_SetObjectVisible(cities[i], 1);
				}
			}
			prev = (int) sel;
		}
		if (d2_DialogButtonAction == CITY_ACCEPT_ACTION) {
			if (d2_CurrentElementId == info_id) {
				d2_SetFormVisibility(win2, 0);
				d2_SetFormVisibility(win1, 0);
				d2_RunChooseOpponentsDialog(highlight);
				d2_SetFormVisibility(win2, 1);
				d2_SetFormVisibility(win1, 1);
				if (d2_DialogButtonAction != CITY_ACCEPT_ACTION) {
					goto not_checked;
				}
			}
			if (d2_CurrentElementId == ok_id) {
				goto accepted;
			}
		}
	not_checked:
		if (io_LastKeyScancode != 0x1c) {
			continue;
		}
	accepted:
		d2_SetFormVisibility(win2, 0);
		d2_SetFormVisibility(win1, 0);
		if (network != 0) {
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		else {
			if (d2_RunChooseIntroMenu() != 0 && d2_RunChooseHistoryDialog() != 0) {
				d2_DialogCloseRequested = 1;
				result = 1;
				d2_SetFormVisibility(win2, 1);
			}
			d2_SetFormVisibility(win2, 1);
			d2_SetFormVisibility(win1, 1);
		}
	}
	if (win2 != -1) {
		d2_DestroyForm(win2);
	}
	if (win1 != -1) {
		d2_DestroyForm(win1);
	}
	if (obj != 0) {
		d3_ClearSlotAnimation(obj, (char*) CITY_ANIMATION_SLOT);
		d3_DestroyObject((D3_OBJECT*) obj);
	}
	for (i = 0; i < count; i++) {
		if (cities[i] != 0) {
			d3_DestroyObject((D3_OBJECT*) cities[i]);
		}
	}
	return result;
}
#undef ADDR_6A41B8
#undef ADDR_6A41B0
#undef CITY_ACCEPT_ACTION
#undef CITY_HIGHLIGHT_MODEL
#undef CITY_HIGHLIGHT_ANIMATION
#undef CITY_LEAVE_SCRIPT
#undef CITY_MAIN_FORM
#undef CITY_INFO_FORM
#undef CITY_OBJECT_PREFIX
#undef CITY_CLEAR_TEXT
#undef CITY_INFO_KEY_FORMAT
#undef CITY_ANIMATION_SLOT
#endif

/* 19. d2_StartSinglePlayerChooseCity (GOLDTL 0x0053f460) */

/* ADDRESS: GOLDDETL 0x00525f80 */
/* ADDRESS: GOLDDE 0x00537930 */
int d2_StartSinglePlayerChooseCity(void)
{
	int r;

	(*(int*) &gm_ClientModeFlags) = 0;
	d2_SetOverlayAnimation(0, 0);
	(*(char*) &gm_PlayerCount) = 1;
	r = d2_RunChooseCityDialog(1, 0);
	if (r == 0) {
		d2_ClearSurface(d2_ScreenSurface);
		d2_SetBackdropResource(0x797);
	}
	return r;
}

/* 20. d2_LoadingScreenTimerCallback (GOLDTL 0x0053f4b0) */

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0053f4b0 */
void d2_LoadingScreenTimerCallback(void)
{
}
#endif

/* 21. d2_ShowLoadingScreen (GOLDTL 0x0053f4c0) */

#if defined(REBREW_GOLD)
#define d2_LoadingScreenTimerCallback d2_NoOp
#define d2_DirtyMaxX d2_GoldDirtyMaxX
#define d2_DirtyMinX d2_GoldDirtyMinX
#define d2_DirtyMaxY d2_GoldDirtyMaxY
#define d2_DirtyMinY d2_GoldDirtyMinY
#define d2_LoadingScreenFormId d2_GoldLoadingScreenFormId
#define LOADING_WINDOW_INDEX (g_fb1024[d2_LoadingScreenFormId].image)
#endif

/* ADDRESS: GOLDDETL 0x00525fd0 */
/* ADDRESS: GOLD 0x00537be0 */
/* ADDRESS: GOLDDE 0x00537980 */
void d2_ShowLoadingScreen(void)
{
	d2_SuppressOverlay = 1;
	d2_ClearScreen();
	d2_UpdateViewportCenter(0x24087);
	d2_SetBackdropResource(gm_RandomMod(2) == 1 ? 0x78e : 0x791);
	d2_DirtyMaxX = -1;
	d2_DirtyMinX = -1;
	d2_DirtyMaxY = -1;
	d2_DirtyMinY = -1;
	d3_SetViewport(
		(float) d2_ViewportWidth,
		(float) d2_ScreenHeight,
		0.0f,
		0.0f,
		(*(int*) &d3_ViewportZNear),
		(*(int*) &d3_ViewportZFar),
		(*(int*) &d3_ProjectionDist),
		d2_ViewportWidth,
		d2_ScreenHeight
	);
	if (gm_ClientModeFlags & 4) {
		d2_LoadingScreenFormId = d2_LoadForm(0, 0, "Misc\\Loading_net");
	}
	else {
		d2_LoadingScreenFormId = d2_LoadForm(0, 0, "Misc\\Loading_game");
	}
#if defined(REBREW_GOLD)
	d2_PositionControl(
		0,
		(d2_ScreenHeight - *(short*) (g_f8f12a + LOADING_WINDOW_INDEX * 0x3c4) - 0x30),
		*(int*) (g_f8f38c + LOADING_WINDOW_INDEX * 0x3c4)
	);
	d2_CenterWindowAxes(LOADING_WINDOW_INDEX, 1);
#else
	d2_PositionControl(
		0,
		d2_ScreenHeight - g_1015f50[((struct dlgslot*) d2_FormPageWindows)[d2_LoadingScreenFormId].ctl].y - 0x30,
		g_1015f50[((struct dlgslot*) d2_FormPageWindows)[d2_LoadingScreenFormId].ctl].h
	);
	d2_PositionWindow(((struct dlgslot*) d2_FormPageWindows)[d2_LoadingScreenFormId].ctl, 1);
#endif
	d2_SetForm(d2_LoadingScreenFormId, 1);
	d2_AddWindowValueGauge(0, 0, 0x246, 0, 0x246, 0x83, 0x42, d2_CurrentWindowId);
	d2_RenderAndPresentFrame();
	tb_OpenFunction((TIMER_CALLBACK) d2_LoadingScreenTimerCallback, 7);
}
#if defined(REBREW_GOLD)
#undef d2_LoadingScreenTimerCallback
#undef d2_DirtyMaxX
#undef d2_DirtyMinX
#undef d2_DirtyMaxY
#undef d2_DirtyMinY
#undef d2_LoadingScreenFormId
#undef LOADING_WINDOW_INDEX
#endif

/* 22. d2_SetProgressPercent (GOLDTL 0x0053f630) */

/* ADDRESS: GOLDDETL 0x00526140 */
/* ADDRESS: GOLDDE 0x00537af0 */
void d2_SetProgressPercent(int a, int pct)
{
	int t;

	if (d2_LoadingScreenFormId != -1) {
		d2_SetForm(d2_LoadingScreenFormId, 0);
		d2_SetForm(d2_LoadingScreenFormId, 1);
		t = d2_GetWindowListItem(d2_LoadingScreenFormId, 1, 0);
		d2_SetElementValue(t, 0, 0x246, pct * 0x246 / 100);
		d2_RenderAndPresentFrame();
	}
}

/* 23. d2_UpdateSceneLoadProgress (GOLDTL 0x0053f6a0) */

/* ADDRESS: GOLDDETL 0x005261b0 */
/* ADDRESS: GOLDDE 0x00537b60 */
void d2_UpdateSceneLoadProgress(int mode, int a, int b)
{
	int v;

	if (mode == 0) {
		d2_SetProgressPercent(0, a * 70 / (b * 2) + 10);
	}
	else if (mode == 1) {
		v = a * 70 / (b * 2) + 0x2d;
		if (v != d2_SceneLoadProgressLastPct) {
			d2_SceneLoadProgressLastPct = v;
			d2_SetProgressPercent(0, v);
		}
	}
}
