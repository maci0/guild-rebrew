/* Consolidated combat HUD & battle setup translation unit. */

#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/client_types.h"

#include <stdio.h>
#include <string.h>

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#endif

typedef struct GUI_ENTRY {
	int icon;
	int frame;
	int win;
	int unused0c;
	int text;
	int name;
	int label;
	char* unit;
} GUI_ENTRY;
/* SIZE 0x20 */

#ifdef REBREW_GOLD
typedef struct D2_WIN {
	char pad00[0x14];
	short val14;
	char pad16[0x27c - 0x16];
	short val27c;
	char pad27e[0x3c4 - 0x27e];
} D2_WIN;
#define D2_WIN_F1(w) ((D2_WIN*) d2_Windows)[w].val14
#define D2_WIN_F2(w) ((D2_WIN*) d2_Windows)[w].val27c

typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x48 - 0x16];
	int value_058;
	char pad4c[0x5c - 0x4c];
	int value_06c;
	char pad60[0x74 - 0x60];
	short font;
	char pad76[0x2ec - 0x76];
} D2_CONTROL_TL;
#else
#define D2_WIN_F1(w) (*(int*) &((D2_WIN*) d2_Windows)[w].pad14[0xc])
#define D2_WIN_F2(w) (*(int*) &((D2_WIN*) d2_Windows)[w].pad280[12])

typedef struct {
	int value_000;
	int value_004;
	int value_008;
	unsigned char pad_00c[0x2c];
	int value_038;
	unsigned char pad_03c[0x2b8];
} D2_CONTROL_VIEW;
#endif

typedef struct Game {
	unsigned short id;
} Game;

typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	int f18;
	unsigned char f1c;
	char pad[0xf];
} Msg2c;
/* SIZE 0x2c */

typedef struct {
	int id;
	int f4;
	int f8;
	char fc;
	char padd[3];
	char name[0x10];
	int f20;
	int f24;
	int f28;
} ent2c;
/* SIZE 0x2c */

typedef struct {
	int a;
	int b;
	int c;
	char flag;
	char pad[0x1f];
} CUT_ENTITY_SLOT_MSG;
/* SIZE 0x2c */

typedef struct {
	int id;
	int f4;
	char pad8[4];
	unsigned char fc;
	char padr[3];
	int f10;
	int f14;
	char rest[0x14];
} TACTICAL_SLOT_PKT;
/* SIZE 0x2c */

struct CUT_STATUS_SLOT {
	int f0;
	char* obj;
	unsigned char flag;
	char pad9[0x213];
};
/* SIZE 0x21c */

typedef struct {
	char pad[0x184];
	char* ref;
	char tail[0x94];
} Ent21c;
/* SIZE 0x21c */

extern GUI_ENTRY d2_CombatUnitCards[6];
extern Win_1015f40 d2_Windows[0x60];
extern char str_empty[];
extern int cut_CombatSelectedUnitCount;
extern int sv_ClickedObjekt;
extern unsigned short* cut_CombatDefenderEntity;
extern struct CUT_STATUS_SLOT g_9b4bc0[32];
extern int cut_CombatUnitCount;

#if defined(REBREW_GOLD)
extern char d2_GoldWindowElementIdView[];
#else
extern GUI_ENTRY g_9b4840[6];
#endif

void d2_AddDisplayCounter(int key, int amt);
void d2_DestroyElement(int id);
int d2_CloseWindow(int slot);
int d2_CreateElement(int x, int y, int resourceId);
int d2_CreateWindow(int x, int y, int w, int h, int flags);
void d2_SetElementScale(int id, int scale);
void d2_ShowStatusBanner(char* a);
int gm_GetEntityControlMask(int entityIndex, char* entityRecord);
WEAPON_SPEC* gm_GetEquippedCombatGear(char* x);
char* gm_FindEntityActiveItem(char* entity);
void* gm_FindOrCreateEntitySlot(char* rec, char* e);
int cm_SendUpdateCutsceneEntitySlot(int slotId, void* payload);
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
int gm_FindBestBalancedTile(char*, int, int, int, unsigned int*, unsigned int*);
int gm_EntitiesDifferByOwnerPtr(char*, char*);
void d3_TransformPoint(char* object, void* in, float* out);
int* d3snd_QueueSound(int, int, char*, int, int);
int d3snd_PlaySoundEffect(int, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int ch_SpawnEntityCharacter(char*, int, int*, int*, int, int*);
void d3_ApplyObjectAnimation(char* obj, char* name, int k);
char* d3_CreateSceneModelObject(int parent, float* pos, float* dir, char* name);
char SelectTextureSet(void* obj, void* ctx, unsigned char a, char b);
void cut_ClearStatusOverlaySlots(void);

#if defined(REBREW_GOLD)
void io_FormatTextBuffer(char* output, int format_selector, ...);
void d2_SetLabelText(int index, char* text);
int d2_AddElementToWindow(short x, short y, int image, int window);
#else
void d2_SetSlotVisibility(int slot, int flag);
float gm_GetEntityHealthRatio(char* ent);
void io_FormatTextBuffer(char* output, char* format_selector, ...);
void d2_SetLabelText(int i, const char* s);
int* gm_GetUnitWeaponSpec(char* obj);
int d2_AddElementToWindow(int x, int y, int a3, int win);
long _ftol(double);
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
#endif

/* --- d2_UpdateCombatUnitHud.c --- */
#if defined(REBREW_GOLD)
#define HUD_CARD_END ((int) &d2_CombatUnitCards + 0xc0)
#define HUD_COUNTER cut_CombatSelectedUnitCount
#define HUD_WINDOW_STRIDE 0x3c4
#define HUD_CONTROL_SELECTION(id) (d2_Controls[id].f28)
#define HUD_CONTROL_VALUE(id) (d2_Controls[id].f08)
/* ADDRESS: GOLD 0x004cf9c0 */
/* ADDRESS: GOLDDE 0x004cf9c0 */
void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	int* r;
	int val;
	int saved;
	char* item;
	int i;

	if (d2_DialogButtonAction != -1) {
		q = (GUI_ENTRY*) (HUD_CARD_END - 0xc0);
		do {
			if (q->win != -1 && d2_CurrentElementId == q->icon) {
				if (HUD_CONTROL_SELECTION(q->icon) != 0) {
					*(char*) ((int) q->unit + 0x188) = 1;
				}
				else {
					*(char*) ((int) q->unit + 0x188) = 0;
				}
			}
			q++;
		} while ((int) q < HUD_CARD_END);
	}
	ResetDisplayCounters();
	HUD_COUNTER = 0;
	for (i = 0; i < 6; i++) {
		if (d2_CombatUnitCards[i].win != -1) {
			if (*(int*) (*(int*) (*(int*) (d2_CombatUnitCards[i].unit + 0x184) + 0x34) + 0x218) == 1) {
				d2_SetSlotVisibility(
					((int*) d2_GoldWindowElementIdView)[d2_CombatUnitCards[i].win * (HUD_WINDOW_STRIDE / 4)],
					0
				);
				d2_SetSlotVisibility(
					((int*) d2_GoldWindowElementIdView)[d2_CombatUnitCards[i].frame * (HUD_WINDOW_STRIDE / 4)],
					0
				);
			}
			else {
				if (*(char*) ((int) d2_CombatUnitCards[i].unit + 0x188) != 0) {
					d2_AddDisplayCounter(*(int*) (d2_CombatUnitCards[i].unit + 0x18c), 1);
					d2_SetElementValue(d2_CombatUnitCards[i].icon, 1);
					HUD_COUNTER += 1;
				}
				else {
					d2_SetElementValue(d2_CombatUnitCards[i].icon, 0);
				}
				io_FormatTextBuffer(
					buf,
					(int) "%1N1 %i%",
					*(unsigned short*) d2_CombatUnitCards[i].unit,
					(int) (gm_GetEntityHealthRatio(d2_CombatUnitCards[i].unit) * 100.0)
				);
				d2_SetLabelText(d2_CombatUnitCards[i].text, buf);
				r = gm_GetUnitWeaponSpec(d2_CombatUnitCards[i].unit);
				if (r != 0 && *r != 0) {
					if (d2_CombatUnitCards[i].name != -1) {
						val = HUD_CONTROL_VALUE(d2_CombatUnitCards[i].name);
						if (val != *r + 0xdf) {
							saved = d2_CombatUnitCards[i].name;
							if (saved != -1) {
								d2_DestroyElement(saved);
							}
							goto relabel;
						}
						goto have_label;
					}
				relabel:
					d2_CurrentWindowId = d2_CombatUnitCards[i].win;
					d2_CombatUnitCards[i].name = d2_AddElementToWindow(0x54, 0xf, *r + 0xdf, d2_CurrentWindowId);
					d2_SetElementScale(d2_CombatUnitCards[i].name, -2);
				have_label:
					if (d2_CombatUnitCards[i].label != -1) {
						val = r[0x16];
						if (val == 1 || val == 2) {
							item = gm_FindEntityActiveItem(d2_CombatUnitCards[i].unit);
							if (item != 0) {
								sprintf(buf, "%i", *(int*) (item + 0x20));
								d2_SetLabelText(d2_CombatUnitCards[i].label, buf);
							}
							else {
								saved = d2_CombatUnitCards[i].label;
								if (saved != -1) {
									d2_SetLabelText(saved, str_empty);
								}
							}
						}
						else {
							saved = d2_CombatUnitCards[i].label;
							if (saved != -1) {
								d2_SetLabelText(saved, str_empty);
							}
						}
					}
				}
			}
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x004d0a20 */
/* ADDRESS: GOLDDETL 0x004bdd10 */
void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	int* r;
	int val;
	int saved;
	char* item;
	int i;

	if (d2_DialogButtonAction != -1) {
		q = g_9b4840;
		do {
			if (q->win != -1 && d2_CurrentElementId == q->icon) {
				if (((D2_CONTROL_VIEW*) d2_Controls)[q->icon].value_038 != 0) {
					*(char*) ((int) q->unit + 0x188) = 1;
				}
				else {
					*(char*) ((int) q->unit + 0x188) = 0;
				}
			}
			q++;
		} while ((int) q < (int) (g_9b4840 + 6));
	}
	ResetDisplayCounters();
	cut_CombatSelectedUnitCount = 0;
	for (i = 0; i < 6; i++) {
		if (g_9b4840[i].win != -1) {
			if (*(int*) (*(int*) (*(int*) (g_9b4840[i].unit + 0x184) + 0x34) + 0x218) == 1) {
				d2_SetSlotVisibility(((int*) d2_WindowElementIdView)[g_9b4840[i].win * 243], 0);
				d2_SetSlotVisibility(((int*) d2_WindowElementIdView)[g_9b4840[i].frame * 243], 0);
			}
			else {
				if (g_9b4840[i].unit[0x188] != 0) {
					d2_AddDisplayCounter(*(int*) (g_9b4840[i].unit + 0x18c), 1);
					d2_SetElementValue(g_9b4840[i].icon, 1);
					cut_CombatSelectedUnitCount += 1;
				}
				else {
					d2_SetElementValue(g_9b4840[i].icon, 0);
				}
				io_FormatTextBuffer(
					buf,
					"%1N1 %i%",
					*(unsigned short*) g_9b4840[i].unit,
					(int) (gm_GetEntityHealthRatio(g_9b4840[i].unit) * 100.0)
				);
				d2_SetLabelText(g_9b4840[i].text, buf);
				r = gm_GetUnitWeaponSpec(g_9b4840[i].unit);
				if (r != 0 && *r != 0) {
					if (g_9b4840[i].name != -1) {
						val = ((D2_CONTROL_VIEW*) d2_Controls)[g_9b4840[i].name].value_008;
						if (val != *r + 0xdf) {
							saved = g_9b4840[i].name;
							if (saved != -1) {
								d2_DestroyElement(saved);
							}
							goto relabel;
						}
						goto have_label;
					}
				relabel:
					d2_CurrentWindowId = g_9b4840[i].win;
					g_9b4840[i].name = d2_AddElementToWindow(0x54, 0xf, *r + 0xdf, d2_CurrentWindowId);
					d2_SetElementScale(g_9b4840[i].name, -2);
				have_label:
					if (g_9b4840[i].label != -1) {
						val = r[0x16];
						if (val == 1 || val == 2) {
							item = gm_FindEntityActiveItem(g_9b4840[i].unit);
							if (item != 0) {
								sprintf(buf, "%i", *(int*) (item + 0x20));
								d2_SetLabelText(g_9b4840[i].label, buf);
							}
							else {
								saved = g_9b4840[i].label;
								if (saved != -1) {
									d2_SetLabelText(saved, str_empty);
								}
							}
						}
						else {
							saved = g_9b4840[i].label;
							if (saved != -1) {
								d2_SetLabelText(saved, str_empty);
							}
						}
					}
				}
			}
		}
	}
}
#endif

/* --- d2_InitCombatUnitCards.c --- */
/* ADDRESS: GOLDDETL 0x004bdf60 */
/* ADDRESS: GOLDDE 0x004cfc10 */
void d2_InitCombatUnitCards(void)
{
	char* unit;
	char** name;
	float length;
	int i;
	int k;

	for (i = 0; i < 6; i++) {
		d2_CombatUnitCards[i].win = -1;
		d2_CombatUnitCards[i].icon = -1;
		d2_CombatUnitCards[i].unused0c = -1;
		d2_CombatUnitCards[i].text = -1;
		d2_CombatUnitCards[i].label = -1;
		d2_CombatUnitCards[i].name = -1;
	}
	k = 0;
	for (i = 0; i < 0x1f; i++) {
		if (k >= 6) {
			break;
		}
		unit = ch_ContextCharacters[i];
		if (unit != 0 && (gm_GetEntityControlMask(((Game*) cut_ActivePlayerEntity)->id, unit) & 0x800) != 0) {
			d2_CombatUnitCards[k].frame = d2_CreateElement(k * 0x80 + 0x18, 0xf, 0x5da);
			d2_CombatUnitCards[k].win = d2_CreateWindow(k * 0x80, 0, 0x80, 0x4b, 0x110);
			name = (char**) gm_GetEquippedCombatGear(unit);
			if (name != 0 && *name != 0) {
				d2_CombatUnitCards[k].name = d2_AddElementToWindow(0x54, 0xf, (int) (*name + 0xdf), d2_CurrentWindowId);
				d2_SetElementScale(d2_CombatUnitCards[k].name, -2);
				d2_CombatUnitCards[k].label = d2_ShowTxt(0x54, 0x26, &(*str_empty), d2_CurrentWindowId);
				((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].label].font = 0x54;
				((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].label].width = 0x18;
				((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].label].value_06c = 1;
			}
			d2_CombatUnitCards[k].unit = unit;
			D2_WIN_F1(d2_CombatUnitCards[k].win) = 0;
			D2_WIN_F2(d2_CombatUnitCards[k].win) = 0x54;
			d2_CombatUnitCards[k].icon = d2_AddElementToWindow(0x28, 0x11, *(int*) (unit + 0x18c), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].icon].value_058 = 1;
			d2_CombatUnitCards[k].text = d2_ShowTxt(0, 0, &(*str_empty), d2_CurrentWindowId);
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].text].font = 0x54;
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].text].width = 0x80;
			((D2_CONTROL_TL*) d2_Controls)[d2_CombatUnitCards[k].text].value_06c = 1;
			length = (gm_GetScaledEntitySkill(unit, 3));
			d2_DrawSegmentedBar(0x24, 0x41, length, 0x4df);
			k++;
		}
	}
	d2_UpdateCombatUnitHud();
}

/* --- d2_ClearCombatHudSlots.c --- */
/* ADDRESS: GOLD 0x004cfe70 */
/* ADDRESS: GOLDTL 0x004d0ec0 */
/* ADDRESS: GOLDDETL 0x004be1b0 */
/* ADDRESS: GOLDDE 0x004cfe70 */
void d2_ClearCombatHudSlots(void)
{
	int i;

	for (i = 0; i < 6; ++i) {
		if (d2_CombatUnitCards[i].win != -1) {
			d2_CloseWindow(d2_CombatUnitCards[i].win);
			d2_CombatUnitCards[i].win = -1;
			d2_DestroyElement(d2_CombatUnitCards[i].frame);
		}
	}
}

/* --- d2_SelectClickedCombatWorker.c --- */
#ifdef REBREW_GOLD
#define OBJ_TITLE_OFF 0x200
#else
#define OBJ_TITLE_OFF 0x204
#endif

/* ADDRESS: GOLD 0x004cfeb0 */
/* ADDRESS: GOLDTL 0x004d0f00 */
/* ADDRESS: GOLDDETL 0x004be1f0 */
/* ADDRESS: GOLDDE 0x004cfeb0 */
void d2_SelectClickedCombatWorker(void)
{
	unsigned short* me;
	char* e;
	char* x;
	char* t;
	int i;

	me = cut_ActivePlayerEntity;
	sv_ClickedObjekt = 0;
	for (i = 0; i < 32; i++) {
		e = ch_ContextCharacters[i];
		if (e != 0 && e[0x188] != 0 && (gm_GetEntityControlMask(*me, e) & 0x800) != 0 && *(int*) (e + 0x184) != 0 &&
			e[8] != 0) {
			break;
		}
	}
	if (io_LeftButtonClicked == 0 || d2_CurrentElementId != -1) {
		return;
	}
	x = d2_HoveredSceneObject;
	if (x != 0 && ((SCENE_OBJECT_VIEW*) x)->scene_kind == 2) {
		t = *(char**) (x + OBJ_TITLE_OFF);
		if ((gm_GetEntityControlMask(*me, t) & 0x800) != 0 && io_RightShiftKeyDown == 0 &&
			(e == 0 || gm_EntitiesDifferByOwnerPtr(e, t) == 0)) {
			cut_ClearStatusOverlaySlots();
			t[0x188] = 1;
			if (*(int*) (t + 0x16c) == (*(int*) &cut_CombatDefenderEntity)) {
				d3snd_QueueSound(
					*(unsigned short*) t,
					cut_AttackerClickSampleBank,
					"_ARBEITER_KOMMENTARE_KLICK",
					-1,
					0
				);
			}
			else {
				d3snd_QueueSound(
					*(unsigned short*) t,
					cut_DefenderClickSampleBank,
					"_ARBEITER_KOMMENTARE_KLICK",
					-1,
					0
				);
			}
			x = d2_HoveredSceneObject;
		}
	}
	sv_ClickedObjekt = (int) x;
}

/* --- cut_AssignTargetOrder.c --- */
/* ADDRESS: GOLDTL 0x004d1020 */
/* ADDRESS: GOLDDETL 0x004be310 */
/* ADDRESS: GOLD 0x004cffd0 */
/* ADDRESS: GOLDDE 0x004cffd0 */
int cut_AssignTargetOrder(char* context, char* e, char* obj, int col, int row)
{
	Msg2c m;
	int kind;
	WEAPON_SPEC* x;
	char* map;
	char* node;
	char* rec;
	int v;
	float height;

	kind = *(int*) (d3_ActiveScene + 0xb0);
	if (e == 0) {
		goto fail;
	}
	x = gm_GetEquippedCombatGear(e);
	if (obj == 0) {
		goto fail;
	}
	map = *(char**) (obj + 0x184);
	node = *(char**) (map + 0x34);
	if (node == 0) {
		goto fail;
	}
	if (d3sm_3D2SuperMap((float*) kind, (float*) (node + 0x4c), &col, &row, &height) == 0) {
		goto fail;
	}
	rec = (char*) gm_FindOrCreateEntitySlot(context, e);
	if (rec == 0) {
		goto fail;
	}
	*(unsigned char*) (rec + 0x1c) = 0;
	*(unsigned char*) (rec + 0xc) = 0;
	memcpy(&m, rec, 0x2c);
	if (x == 0) {
		goto plain;
	}
	v = x->f_0;
	if (v == 0x154 || v == 0x156 || v == 0x158 || v == 0x16e || v == 0x172 || v == 0) {
	plain:
		m.f0 = *(int*) (e + 4);
		m.f10 = *(int*) (obj + 4);
		m.f4 = 2;
	}
	else if (v == 0x15e || v == 0x160) {
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner(txt_TextEntries[4537]);
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = *(int*) (obj + 4);
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	else if (v == 0x174) {
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner(txt_TextEntries[4538]);
		fail:
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = 0;
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	else if (v == 0x176) { /* x */
		rec = gm_FindEntityActiveItem(e);
		if (rec != 0 && *(int*) (rec + 0x20) <= 0) {
			d2_ShowStatusBanner(txt_TextEntries[4539]);
			return -1;
		}
		m.f0 = *(int*) (e + 4);
		m.f10 = 0;
		m.f14 = col;
		m.f18 = row;
		m.f4 = 2;
	}
	if (*(unsigned char*) (e + 0x1c4) == 1 || *(unsigned char*) (e + 0x1c4) == 2 ||
		*(unsigned char*) (e + 0x1c4) == 3) {
		m.f1c = 1;
	}
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), &m);
}

/* --- gm_IssueEscapeOrder.c --- */
/* ADDRESS: GOLDDETL 0x004be540 */
/* ADDRESS: GOLDDE 0x004d0200 */
int gm_IssueEscapeOrder(char* rec, char* e, char* obj)
{
	float v[4];
	ent2c l;
	ent2c* r;
	int h;
	int x;
	int y;
	int z;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	if (obj == 0 || e == 0 || rec == 0) {
		return -1;
	}
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (d3sm_3D2SuperMap((float*) h, v, &x, &y, (float*) &z) == 0) {
		return -1;
	}
	r = (ent2c*) gm_FindOrCreateEntitySlot(rec, e);
	if (r == 0) {
		return -1;
	}
	r->fc = 0;
	l = *r;
	l.id = *(int*) (e + 4);
	l.f4 = 3;
	*(int*) l.name = x;
	*(int*) (l.name + 4) = y;
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}

/* --- cut_AssignConquerTarget.c --- */
/* ADDRESS: GOLDDETL 0x004be610 */
/* ADDRESS: GOLDDE 0x004d02d0 */
int cut_AssignConquerTarget(char* rec, char* e, char* obj)
{
	float v[4];
	ent2c* r;
	int h;
	int a;
	int b;
	int c;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	gm_GetEquippedCombatGear(e);
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (d3sm_3D2SuperMap((float*) h, v, &c, &a, (float*) &b) == 0) {
		return 0;
	}
	r = (ent2c*) gm_FindOrCreateEntitySlot(rec, e);
	r->fc = 0;
	strcpy(r->name, obj);
	r->id = *(int*) (e + 4);
	r->f4 = 4;
	r->f20 = c;
	r->f24 = a;
	return 1;
}

/* --- he_QueueTradeWareCommand.c --- */
/* ADDRESS: GOLDDETL 0x004be6c0 */
/* ADDRESS: GOLDDE 0x004d0380 */
int he_QueueTradeWareCommand(char* rec, char* e, char* obj)
{
	float v[4];
	ent2c l;
	ent2c* r;
	int h;
	int a;
	int b;
	int c;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	gm_GetEquippedCombatGear(e);
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (d3sm_3D2SuperMap((float*) h, v, &c, &a, (float*) &b) == 0 || *(int*) (e + 0x1ac) != 0) {
		return -1;
	}
	r = (ent2c*) gm_FindOrCreateEntitySlot(rec, e);
	r->fc = 0;
	l = *r;
	l.id = *(int*) (e + 4);
	l.f4 = 6;
	strcpy(l.name, obj);
	*(char*) &l.f20 = c;
	*((char*) &l.f20 + 1) = a;
	return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
}

/* --- cut_AssignGuardOrder.c --- */
/* ADDRESS: GOLDDETL 0x004be7a0 */
/* ADDRESS: GOLDDE 0x004d0460 */
int cut_AssignGuardOrder(char* rec, char* e)
{
	int a;
	int b;
	ent2c l;
	ent2c* r;
	int c;
	int h;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	if (d3sm_3D2SuperMap(
			(float*) h,
			(float*) (*(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34) + 0x4c),
			&c,
			&a,
			(float*) &b
		) != 0 &&
		gm_FindBestBalancedTile(e, c, a, 8, (unsigned int*) &c, (unsigned int*) &a) != 0) {
		r = (ent2c*) gm_FindOrCreateEntitySlot(rec, e);
		r->fc = 0;
		l = *r;
		l.id = ((ENTITY_SLOT*) e)->entity_id.s32;
		l.f4 = 7;
		*(int*) l.name = c;
		*(int*) (l.name + 4) = a;
		return cm_SendUpdateCutsceneEntitySlot(*(int*) (rec + 0x10), &l);
	}
	return -1;
}

/* --- cut_SendExitSlotCommand.c --- */
/* ADDRESS: GOLDDETL 0x004be860 */
/* ADDRESS: GOLDDE 0x004d0520 */
void cut_SendExitSlotCommand(char* ctx, char* entity)
{
	CUT_ENTITY_SLOT_MSG* s;
	CUT_ENTITY_SLOT_MSG r;

	s = (CUT_ENTITY_SLOT_MSG*) gm_FindOrCreateEntitySlot(ctx, entity);
	s->flag = 0;
	r = *s;
	r.a = ((ENTITY_SLOT*) entity)->entity_id.s32;
	r.b = 8;
	cm_SendUpdateCutsceneEntitySlot(*(int*) (ctx + 0x10), &r);
}

/* --- cut_DispatchTacticalOrder.c --- */
#if defined(REBREW_GOLD)
#define CLICKED_OBJ_ENTITY_OFF 0x200
#else
#define CLICKED_OBJ_ENTITY_OFF 0x204
#endif

/* ADDRESS: GOLDTL 0x004d15c0 */
/* ADDRESS: GOLDDETL 0x004be8b0 */
/* ADDRESS: GOLDDE 0x004d0570 */
char cut_DispatchTacticalOrder(char* context, char* targetEntity)
{
	TACTICAL_SLOT_PKT slot_update;
	TACTICAL_SLOT_PKT* entity_slot;
	int clicked_grid_x;
	int clicked_grid_y;
	int clicked_entity_or_map;
	char order_dispatched;

	order_dispatched = 0;
	if (io_LeftButtonClicked) {
		if (sv_ClickedObjekt) {
			if (((D3_OBJECT*) sv_ClickedObjekt)->scene_kind == 2) {
				clicked_entity_or_map = *(int*) ((char*) sv_ClickedObjekt + CLICKED_OBJ_ENTITY_OFF);
				if (gm_EntitiesDifferByOwnerPtr(targetEntity, (char*) clicked_entity_or_map) != 0 ||
					io_RightShiftKeyDown != 0) {
					if (cut_AssignTargetOrder(context, targetEntity, (char*) clicked_entity_or_map, 0, 0) != -1) {
						order_dispatched = 1;
						goto end;
					}
				}
			}
			else {
				if (strcmp((char*) sv_ClickedObjekt, "sp_ESCAPE") == 0) {
					gm_IssueEscapeOrder(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
				if (strncmp((char*) sv_ClickedObjekt, "sp_CONQUER", 10) == 0) {
					cut_AssignConquerTarget(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
				if (strncmp((char*) sv_ClickedObjekt, "WARE", 4) == 0) {
					he_QueueTradeWareCommand(context, targetEntity, (char*) sv_ClickedObjekt);
					order_dispatched = 1;
					goto end;
				}
			}
		}
		else {
			clicked_entity_or_map = *(int*) (d3_ActiveScene + 0xb0);
			if (d3sm_RaycastScreenPoint(
					clicked_entity_or_map,
					io_ActiveCursorX + 0x1a,
					io_ActiveCursorY + 0x1a,
					&clicked_grid_x,
					&clicked_grid_y
				) != 0) {
				entity_slot = (TACTICAL_SLOT_PKT*) gm_FindOrCreateEntitySlot(context, targetEntity);
				entity_slot->fc = 0;
				slot_update = *entity_slot;
				slot_update.id = *(int*) (targetEntity + 4);
				slot_update.f4 = 1;
				slot_update.f10 = clicked_grid_x;
				slot_update.f14 = clicked_grid_y;
				cm_SendUpdateCutsceneEntitySlot(*(int*) (context + 0x10), &slot_update);
				order_dispatched = 1;
				goto end;
			}
			d2_ShowStatusBanner(txt_TextEntries[4540]);
		}
	}
end:
	return order_dispatched;
}

/* --- cut_UpdateCombatSelectionBox.c --- */
#if defined(REBREW_GOLD)
#define SELBOX_TINT_OFF 0x212
#define SELBOX_TINT_MASK 2
#else
#define SELBOX_TINT_OFF 0x215
#define SELBOX_TINT_MASK 0x80
#endif

/* ADDRESS: GOLDTL 0x004d1790 */
/* ADDRESS: GOLDDETL 0x004bea80 */
/* ADDRESS: GOLDDE 0x004d0740 */
void cut_UpdateCombatSelectionBox(int context)
{
	char** q;
	char* o;

	if (io_LeftButtonDoubleClicked == 0) {
		if (d3_SelectionBoxActive != 0) {
			d3_ClearSelectionBox();
		}
	}
	if (io_LeftButtonDoubleClicked != 0 && io_RightButtonHeld == 0) {
		if (d3_SelectionBoxActive == 0 && CursorOsBypass != 0 && d2_CurrentElementId == -1) {
			cut_ClearStatusOverlaySlots();
			d3_BeginSelectionBox();
		}
	}
	else {
		if (io_LeftButtonClicked != 0) {
			for (q = ch_ContextCharacters; (int) q < (int) &d3_DaylightCloudFactor; q++) {
				o = *q;
				if (o == 0) {
					continue;
				}
				if (o[0x188] == 0) {
					continue;
				}
				if ((gm_GetEntityControlMask(*cut_ActivePlayerEntity, o) & 0x800) == 0) {
					continue;
				}
				if (*(int*) (o + 0x184) == 0) {
					continue;
				}
				if (o[8] == 0) {
					continue;
				}
				if (!cut_DispatchTacticalOrder((char*) context, o)) {
					continue;
				}
				if (cut_ActivePlayerEntity == cut_CombatDefenderEntity) {
					d3snd_PlaySoundEffect(
						*(unsigned short*) o,
						cut_AttackerOrderSampleBank,
						(int) "_K_C2C_BEFEHL_ERHALTEN",
						-1
					);
				}
				else {
					d3snd_PlaySoundEffect(
						*(unsigned short*) o,
						cut_DefenderOrderSampleBank,
						(int) "_K_C2C_BEFEHL_ERHALTEN",
						-1
					);
				}
				o[0x188] = 0;
			}
		}
	}
	{
		char** qq;
		char* ee;
		char* bb;
		char* pp;
		unsigned char mm;

		mm = SELBOX_TINT_MASK;
		for (qq = ch_ContextCharacters; (int) qq < (int) &d3_DaylightCloudFactor; qq++) {
			ee = *qq;
			if (ee == 0) {
				continue;
			}
			bb = (char*) *(int*) (ee + 0x184);
			if (bb[0x8c] & 0x40) {
				continue;
			}
			if (ee[0x188] != 0) {
				pp = (char*) *(int*) (bb + 0x34);
				if ((mm & *(unsigned char*) (pp + SELBOX_TINT_OFF)) == 0) {
					d3_SetObjectGreyTint((int) pp, 1);
				}
			}
			else {
				pp = (char*) *(int*) (bb + 0x34);
				if ((*(unsigned char*) (pp + SELBOX_TINT_OFF) & mm) == mm) {
					d3_SetObjectGreyTint((int) pp, 0);
				}
			}
		}
	}
	if (io_RightButtonReleased != 0) {
		cut_ClearStatusOverlaySlots();
	}
}

/* --- cut_ClearStatusOverlaySlots.c --- */
#if defined(REBREW_GOLD)
#define OVERLAY_TINT_OFF 0x212
#define OVERLAY_TINT_MASK 2
#else
#define OVERLAY_TINT_OFF 0x215
#define OVERLAY_TINT_MASK 0x80
#endif

/* ADDRESS: GOLD 0x004d08c0 */
/* ADDRESS: GOLDTL 0x004d1910 */
/* ADDRESS: GOLDDETL 0x004bec00 */
/* ADDRESS: GOLDDE 0x004d08c0 */
void cut_ClearStatusOverlaySlots(void)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (g_9b4bc0[i].flag != 0) {
			g_9b4bc0[i].flag = 0;
		}
		if (g_9b4bc0[i].obj != 0 && (*(unsigned char*) (*(char**) (g_9b4bc0[i].obj + 0x34) + OVERLAY_TINT_OFF) &
									 OVERLAY_TINT_MASK) == OVERLAY_TINT_MASK) {
			d3_SetObjectColorRgb(*(char**) (g_9b4bc0[i].obj + 0x34), 0, 0, 0);
		}
	}
	ResetDisplayCounters();
	d2_CloseAllEntityStatusPopups();
	d2_DestroyHudForm();
}

/* --- cut_SpawnCombatActor.c --- */
/* ADDRESS: GOLD 0x004d0920 */
/* ADDRESS: GOLDTL 0x004d1970 */
/* ADDRESS: GOLDDETL 0x004bec60 */
/* ADDRESS: GOLDDE 0x004d0920 */
void* cut_SpawnCombatActor(int entityId, int dummyName)
{
	char* src;
	char* rec;
	char* obj;
	WEAPON_SPEC* gear;
	char* activeItem;
	int i;
	int nameBuf;
	EntityStruct* pool;
	EntityStruct* scan;

	src = (char*) gm_LookupEntityRecordById(entityId);
	i = 0;
	pool = (EntityStruct*) gm_SmallEntityTable;
	scan = pool;
	do {
		if (scan->entity_index == 0xffff) {
			goto found;
		}
		i++;
		scan++;
	} while ((int) scan < (int) (pool + 32));
	return 0;
found:
	rec = (char*) &pool[i];
	pool[i] = *(EntityStruct*) src;
	*(int*) ((char*) gm_SmallEntityTable + i * 0x21c + 0x1ac) = 0;
	*(int*) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184) = 0;
	ch_SpawnEntityCharacter(rec, d3_CurrentContextIndex, 0, 0, 0, (int*) dummyName);
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	*(unsigned char*) (obj + 0x240) = 4;
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	*(unsigned char*) (obj + 0x8d) |= 0x80;
	ch_UpdateHeldObjectAttachment(rec);
	gear = gm_GetEquippedCombatGear(src);
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	*(float*) (obj + 0x1a0) = ((double) gear->f_9 * (2.0 / 7.0));
	obj = *(char**) ((char*) gm_SmallEntityTable + i * 0x21c + 0x184);
	nameBuf = *(int*) (obj + 0x34);
	sprintf((char*) nameBuf, "cmb_%i", *(int*) ((char*) gm_SmallEntityTable + i * 0x21c + 4));
	activeItem = gm_FindEntityActiveItem(src);
	if (activeItem != 0) {
		if (gear->f_58 == 2) {
			*(int*) (activeItem + 0x20) = 6;
		}
		else {
			*(int*) (activeItem + 0x20) = 0x0f;
		}
	}
	return rec;
}

/* --- cut_RefreshCombatContextCharacters.c --- */
/* ADDRESS: GOLDTL 0x004d1a80 */
/* ADDRESS: GOLDDETL 0x004bed70 */
/* ADDRESS: GOLD 0x004d0a30 */
/* ADDRESS: GOLDDE 0x004d0a30 */
void cut_RefreshCombatContextCharacters(void)
{
	int self;
	int n;
	int i;

	self = d3_ActiveScene;
	memset(((Ent21c**) ch_ContextCharacters), 0, sizeof(Ent21c* [32]));
	n = 0;
	for (i = 0; i < 32; i++) {
		if (n >= 31) {
			break;
		}
		if (((Ent21c*) gm_SmallEntityTable)[i].ref != 0 &&
			*(int*) (((Ent21c*) gm_SmallEntityTable)[i].ref + 0x88) == self) {
			((Ent21c**) ch_ContextCharacters)[n] = &((Ent21c*) gm_SmallEntityTable)[i];
			n++;
		}
	}
}

/* --- d3_SpawnCombatFlagObjects.c --- */
#ifdef REBREW_GOLD
#define FLAG_CONTEXT(o) (*(void**) ((o) + 0x1cc))
#define FLAG_SCENE_KIND(o) (*(int*) ((o) + 0x220))
#define FLAG_PICK_MASK(o) (*(int*) ((o) + 0x224))
#define FLAG_OWNER 0x200
#define FLAG_BITS 0x212
#define FLAG_BIT_CLEAR 0xf7
#define FLAG_BIT_SET 4
#define FLAG_BIT_ANIMATED 0x40
#else
#define FLAG_CONTEXT(o) (((D3_OBJECT_VIEW_TL*) (o))->kontext.vp)
#define FLAG_SCENE_KIND(o) (((D3_OBJECT*) (o))->scene_kind)
#define FLAG_PICK_MASK(o) (((D3_OBJECT*) (o))->pick_mask)
#define FLAG_OWNER 0x204
#define FLAG_BITS 0x216
#define FLAG_BIT_CLEAR 0xfd
#define FLAG_BIT_SET 1
#define FLAG_BIT_ANIMATED 0x10
#endif

/* ADDRESS: GOLDTL 0x004d1ad0 */
/* ADDRESS: GOLDDETL 0x004bedc0 */
/* ADDRESS: GOLD 0x004d0a80 */
/* ADDRESS: GOLDDE 0x004d0a80 */
char d3_SpawnCombatFlagObjects(char* dummy)
{
	float dir[3];
	float pos[4];
	char* obj;

	if (strstr(dummy, "dummy_sp_ESCAPE") != 0) {
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		d3_TransformPoint(dummy, (float*) (dummy + 0x4c), pos);
		obj = d3_CreateSceneModelObject(0, pos, dir, "ub_FLUCHTFLAGGE");
		d3_CombatFlagObjects[cut_CombatUnitCount] = obj;
		strcpy(obj, "sp_ESCAPE");
		FLAG_SCENE_KIND(d3_CombatFlagObjects[cut_CombatUnitCount]) = 4;
		FLAG_PICK_MASK(d3_CombatFlagObjects[cut_CombatUnitCount]) = 1;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) =
			(*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) & FLAG_BIT_CLEAR) | FLAG_BIT_SET;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) |= FLAG_BIT_ANIMATED;
		d3_ApplyObjectAnimation(d3_CombatFlagObjects[cut_CombatUnitCount], "sonstiges/anim_FLUCHTFLAGGE.baf", 1);
		cut_CombatUnitCount++;
		return 1;
	}
	if (strstr(dummy, "dummy_CONQUER") != 0) {
		dir[0] = 0.0f;
		dir[1] = 0.0f;
		dir[2] = 0.0f;
		d3_TransformPoint(dummy, (float*) (dummy + 0x4c), pos);
		obj = d3_CreateSceneModelObject(0, pos, dir, "ub_CONQUER");
		d3_CombatFlagObjects[cut_CombatUnitCount] = obj;
		SelectTextureSet(obj, FLAG_CONTEXT(obj), 1, 1);
		sprintf(d3_CombatFlagObjects[cut_CombatUnitCount], "sp_CONQUER_%i", cut_CombatUnitCount);
		*(int*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_OWNER) = 0;
		FLAG_SCENE_KIND(d3_CombatFlagObjects[cut_CombatUnitCount]) = 4;
		FLAG_PICK_MASK(d3_CombatFlagObjects[cut_CombatUnitCount]) = 1;
		*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) =
			(*(unsigned char*) (d3_CombatFlagObjects[cut_CombatUnitCount] + FLAG_BITS) & FLAG_BIT_CLEAR) | FLAG_BIT_SET;
		cut_CombatUnitCount++;
	}
	return 1;
}

/* --- d3_CollectCombatArenaMarkers.c --- */
/* d3_CollectCombatArenaMarkers: start the worker with the fixed queue geometry. */
/* ADDRESS: GOLD 0x004d0ca0 */
/* ADDRESS: GOLDTL 0x004d1cf0 */
/* ADDRESS: GOLDDETL 0x004befe0 */
/* ADDRESS: GOLDDE 0x004d0ca0 */
void d3_CollectCombatArenaMarkers(void)
{
	int handle;

	handle = d3_ActiveScene;
	*&cut_CombatUnitCount = 0;
	d3_VisitSceneObjects(handle, 0, 0x100, (int) d3_SpawnCombatFlagObjects, 0);
}

/* --- gm_FindFirstFreeDuelistSlot.c --- */
/* gm_FindFirstFreeDuelistSlot: first index holding -1 in the 16-int array, else -1. */
/* ADDRESS: GOLD 0x004d0cd0 */
/* ADDRESS: GOLDTL 0x004d1d20 */
/* ADDRESS: GOLDDETL 0x004bf010 */
/* ADDRESS: GOLDDE 0x004d0cd0 */
int gm_FindFirstFreeDuelistSlot(int* slots)
{
	int i;
	for (i = 0; i < 0x10; i++) {
		if (slots[i] == -1) {
			return i;
		}
	}
	return -1;
}
