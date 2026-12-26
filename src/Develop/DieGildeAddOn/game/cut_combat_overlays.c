#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/cut_entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) d2_Windows + 0x27c)
#define D2_POPUP_WINDOW_STRIDE 0x3c4
#define D2_POPUP_WINDOW_VALUE_TYPE short
#define OBJECT_FLAG_BYTE 0x212
#define OBJECT_FLAG_BIT 2
#define SCREEN_W d2_ViewportWidth
#define SCREEN_H d2_ScreenHeight
#define HOVER_ENTITY_OFF 0x200
#elif defined(REBREW_GOLDDETL)
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) d2_Windows + 0x28c)
#define D2_POPUP_WINDOW_STRIDE 0x3cc
#define D2_POPUP_WINDOW_VALUE_TYPE int
#define OBJECT_FLAG_BYTE 0x215
#define OBJECT_FLAG_BIT 0x80
#define SCREEN_W d2_ViewportWidth
#define SCREEN_H d2_ScreenHeight
#define HOVER_ENTITY_OFF 0x204
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#define D2_POPUP_WINDOW_VALUE_ADDRESS ((int) d2_Windows + 0x28c)
#define D2_POPUP_WINDOW_STRIDE 0x3cc
#define D2_POPUP_WINDOW_VALUE_TYPE int
#define OBJECT_FLAG_BYTE 0x215
#define OBJECT_FLAG_BIT 0x80
#define SCREEN_W d2_ViewportWidth
#define SCREEN_H d2_ScreenHeight
#define HOVER_ENTITY_OFF 0x204
#endif

typedef struct {
	char pad[0x188];
	char active;
	char tail[0x93];
} Ent21c;
/* SIZE 0x21c */

typedef struct {
	float speed;
	int ticks;
	int handle;
	char* owner;
	int arg;
} Timer14;
/* SIZE 0x14 */

/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V43a3f0;

extern int cut_SkipMode;
extern char io_LastKeyScancode;
extern int d2_EntityStatusPopupWinIds[0x20];
extern Win_1015f40 d2_Windows[0x60];
extern char gm_SmallEntityTable[];
extern Timer14 d3_ActionTimers[16];
extern int d2_CombatCommandFormId;
extern int cut_CombatActive;
extern volatile int gm_GameTicks;
extern int d2_CameraPanModeX;
extern int d2_CameraPanModeY;
extern int cut_CombatSelectedUnitCount;
extern void* cut_HoveredCombatObject;

static const float flt_10_0 = 10.0f;

#ifdef REBREW_GOLD
#define VA_9B4904 ((int) &d3_ActionTimers + 0x4)
#define VA_9B4A44 ((int) &d3_ActionTimers + 0x144)
#else
#define VA_9B4904 ((int) &d3_ActionTimers + 0x4)
#define VA_9B4A44 ((int) &d3_ActionTimers + 0x144)
#endif

#if defined(REBREW_GOLDDETL)
#define ACTION_TIMERS ((int) &d3_ActionTimers + 0x4)
#define ACTION_TIMERS_END ((int) &d3_ActionTimers + 0x144)
#else
#define ACTION_TIMERS VA_9B4904
#define ACTION_TIMERS_END VA_9B4A44
#endif

#define ADDR_772EB8 ((int) &cut_CombatSelectedUnitCount)
#define ADDR_772EA0 ((int) &cut_CombatMoveMarkerObject)
#define ADDR_772E90 ((int) &cut_HoveredCombatObject)
#define ADDR_6640CC ((int) &flt_10_0)

int main_RunFrameLoop(int, int);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
void d2_CloseWindow(int);
char d3_GetObjectScreenRect(void*, int*);
CUT_ENTITY_SLOT* gm_FindOrCreateEntitySlot(int, char*);
int d2_CreateWindow(int, int, int, int, int);
void d2_AddElementToWindow(int, int, int, int);
int gm_GetScaledEntitySkill(char*, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_PositionControl(int x, int y, int slot);
char* gm_GetEquippedCombatGear(char*);
ENTITY_SLOT* gm_LookupEntityRecordIn32SlotTable(int);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowStatusBanner(char*);
int d2_LoadForm(int, int, char*);
char* gm_LookupWeaponSpec(int);
unsigned int cut_RandMod(unsigned int);
int gm_GetEntityControlMask(int, char*);
unsigned char d3_SetSubtreeVisible(int, unsigned char);
void d3_ChangeObjectTransparency(char*, char*, V43a3f0);
int gm_EntitiesDifferByOwnerPtr(char*, char*);
float gm_CalcEntityFlatDistance(char*, char*);
char* gm_FindEntitySlot(char*);
void d3_SetObjectEulerRotation(char*, int, float, int);
void d2_SetClipRect(int, int, int, int);
#if defined(REBREW_GOLD)
int d2_DrawSpriteFromSet(int, int, int, void*, int);
#else
int d2_DrawSpriteFromSet(int, int, int, int, int);
#endif
int d3_SetObjectVisible(int, int);
int d3sm_RaycastScreenPoint(int, int, int, int*, int*);
char d3_GridPointToWorld(int, int, int, float*);

/* ADDRESS: GOLDDETL 0x004bcee0 */
/* ADDRESS: GOLDDE 0x004ceb80 */
void evt_WaitAndCancelScript(int id)
{
	int r;

	if (cut_SkipMode != 0) {
		return;
	}
	if (main_RunFrameLoop(0, 0x7d6c6) != 0) {
		do {
			if (io_RightButtonReleased != 0 || io_LastKeyScancode != 0) {
				break;
			}
			if (evt_FindScriptById(id) == 0) {
				return;
			}
		} while (main_RunFrameLoop(0, 0x7d6c6) != 0);
	}
	r = evt_FindScriptById(id);
	if (r != 0) {
		evt_RequestScriptExit(r);
	}
	io_ClearInputState();
}

/* ADDRESS: GOLDDETL 0x004bcf60 */
/* ADDRESS: GOLDDE 0x004cec00 */
void d2_CloseAllEntityStatusPopups(void)
{
	int slot;
	int window;

	for (slot = (int) &d2_EntityStatusPopupWinIds; slot < ((int) &d2_EntityStatusPopupWinIds + 0x80); slot += 4) {
		window = *(int*) slot;
		if (window != -1) {
			d2_CloseWindow(window);
			*(int*) slot = -1;
		}
	}
}

/* ADDRESS: GOLDTL 0x004cfab0 */
/* ADDRESS: GOLDDETL 0x004bcf90 */
/* ADDRESS: GOLDDE 0x004cec30 */
void d2_OpenEntityStatusPopup(int owner, Ent21c* targetEntity)
{
	int rect[4];
	int w;
	int h;
	int x0;
	int y0;
	int slot;

	if (!d3_GetObjectScreenRect((void*) *(int*) (*(int*) ((int) targetEntity + 0x184) + 0x34), rect)) {
		return;
	}
	x0 = rect[0] - 0x10;
	y0 = rect[1] - 0x10;
	w = rect[2] - rect[0] + 0x20;
	if (w <= 0x6e) {
		w = 0x6e;
	}
	h = rect[3] - rect[1] + 0x20;
	for (slot = 0; slot < 0x20; slot++) {
		if (d2_EntityStatusPopupWinIds[slot] == -1) {
			int scaledValue;
			int rectValue;

			gm_FindOrCreateEntitySlot(owner, (char*) targetEntity);
			d2_EntityStatusPopupWinIds[slot] = d2_CreateWindow(x0, y0, w, h, 0x10);
			d2_AddElementToWindow(0, 0, 0x7b0, d2_CurrentWindowId);
			d2_AddElementToWindow(w - 0x18, 0, 0x7b1, d2_CurrentWindowId);
			*(D2_POPUP_WINDOW_VALUE_TYPE*) (D2_POPUP_WINDOW_VALUE_ADDRESS +
											d2_CurrentWindowId * D2_POPUP_WINDOW_STRIDE) = 0x54;
			d2_DrawSegmentedBar(4, 4, gm_GetScaledEntitySkill((char*) targetEntity, 3), 0x4df);
			scaledValue = (gm_GetEntityHealthRatio((char*) targetEntity) * 100.0);
			rectValue = d2_AddWindowValueGauge(0, 0xe, 0x40, 0, 0x64, 0x75, 0x442, d2_CurrentWindowId);
			d2_SetElementValue(rectValue, 0, 0x64, scaledValue);
			return;
		}
	}
}

/* ADDRESS: GOLDDETL 0x004bd0e0 */
/* ADDRESS: GOLDDE 0x004ced80 */
void d2_UpdateEntityOverlays(int context)
{
	Ent21c* entity;

	d2_CloseAllEntityStatusPopups();
	for (entity = (Ent21c*) gm_SmallEntityTable; (int) entity < (int) ((Ent21c*) gm_SmallEntityTable + 32); entity++) {
		if (entity->active != 0) {
			d2_OpenEntityStatusPopup(context, entity);
		}
	}
}

/* ADDRESS: GOLDDETL 0x004bd120 */
/* ADDRESS: GOLDDE 0x004cedc0 */
void d3_ScheduleActionTimer(char* owner, int duration, int arg)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (d3_ActionTimers[i].ticks == 0) {
			d3_ActionTimers[i].ticks = (duration / (*(float*) (owner + 0x1c) * 0.01));
			d3_ActionTimers[i].owner = owner;
			d3_ActionTimers[i].speed = 64.0f;
			d3_ActionTimers[i].arg = arg;
			return;
		}
	}
}

/* ADDRESS: GOLDTL 0x004cfca0 */
/* ADDRESS: GOLDDETL 0x004bd180 */
/* ADDRESS: GOLD 0x004cee20 */
/* ADDRESS: GOLDDE 0x004cee20 */
void d2_UpdateFloatingStatTexts(void)
{
	int r[4];
	char buf[64];
	int i;
	int px;
	int py;
	char* owner;

	for (i = 0; i < 16; i++) {
		if (d3_ActionTimers[i].ticks == 0) {
			continue;
		}
		owner = d3_ActionTimers[i].owner;
		if (!d3_GetObjectScreenRect((void*) *(int*) (*(char**) (owner + 0x184) + 0x34), r)) {
			if (d3_ActionTimers[i].handle != -1) {
				d2_SetSlotVisibility(d3_ActionTimers[i].handle, 0);
			}
			return;
		}
		px = r[0] + 0x10;
		py = r[1] - 0x30;
		if (d3_ActionTimers[i].handle == -1) {
			if (d3_ActionTimers[i].arg == 1) {
				sprintf(buf, "%c-%i%c", 0x5c, d3_ActionTimers[i].ticks, 0x5d);
			}
			else if (d3_ActionTimers[i].arg == 2) {
				sprintf(buf, "%c-%i%c", 0x5e, d3_ActionTimers[i].ticks, 0x5f);
			}
			else {
				sprintf(buf, "-%i", d3_ActionTimers[i].ticks);
			}
			d3_ActionTimers[i].handle = d2_CreateShowTxtElement(px, ((float) py + d3_ActionTimers[i].speed), buf);
		}
		else {
			d2_PositionControl(px, ((float) py + d3_ActionTimers[i].speed), d3_ActionTimers[i].handle);
		}
		if (d3_ActionTimers[i].handle != -1) {
			d2_SetSlotVisibility(d3_ActionTimers[i].handle, 1);
		}
		d3_ActionTimers[i].speed = d3_ActionTimers[i].speed - 0.5;
		if (d3_ActionTimers[i].speed <= 0.0f) {
			d2_DestroyElement(d3_ActionTimers[i].handle);
			d3_ActionTimers[i].ticks = 0;
			d3_ActionTimers[i].handle = -1;
			d3_ActionTimers[i].owner = 0;
		}
	}
}

/* ADDRESS: GOLD 0x004cef80 */
/* ADDRESS: GOLDTL 0x004cfe00 */
/* ADDRESS: GOLDDETL 0x004bd2e0 */
/* ADDRESS: GOLDDE 0x004cef80 */
void d3_ResetActionTimers(void)
{
	int a;

	for (a = ACTION_TIMERS; a < ACTION_TIMERS_END; a += 0x14) {
		*(int*) (a + 4) = -1;
		*(int*) a = 0;
		*(int*) (a + 8) = 0;
	}
}

/* ADDRESS: GOLDDETL 0x004bd300 */
/* ADDRESS: GOLDDE 0x004cefa0 */
void d3_ClearActionTimers(void)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (d3_ActionTimers[i].handle != -1) {
			d2_DestroyElement(d3_ActionTimers[i].handle);
		}
		d3_ActionTimers[i].handle = -1;
		d3_ActionTimers[i].ticks = 0;
		d3_ActionTimers[i].owner = 0;
	}
}

/* ADDRESS: GOLDTL 0x004cfe60 */
void d2_ShowCombatSlotStatus(int slotId, char* entity)
{
	char buf[0x100];
	CUT_ENTITY_SLOT* rec;
	char* gear;
	ENTITY_SLOT* opponent;
	int top;
	int sceneObj;
	int col;
	int row;
	int height;

	top = *(int*) (d3_ActiveScene + 0xb0);
	rec = gm_FindOrCreateEntitySlot(slotId, entity);
	gear = gm_GetEquippedCombatGear(entity);
	if (rec == 0) {
		return;
	}
	switch (rec->f_4) {
	case 1:
		io_FormatTextBuffer(buf, 0x1174, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	case 2:
		opponent = gm_LookupEntityRecordIn32SlotTable(rec->f_10);
		sceneObj = *(int*) (opponent->character_instance.s32 + 0x34);
		if (d3sm_3D2SuperMap((float*) top, (float*) (sceneObj + 0x4c), &col, &row, (float*) &height)) {
			d3_SetObjectColorRgb((char*) sceneObj, 0xff, 0, 0);
		}
		{
			char* oppGear = gm_GetEquippedCombatGear((char*) opponent);
			io_FormatTextBuffer(
				buf,
				0x1177,
				*(int*) (gear + 0x54),
				*(unsigned short*) entity,
				*(int*) (oppGear + 0x54),
				opponent->entity_index.u16
			);
		}
		d2_ShowStatusBanner(buf);
		return;
	case 3:
		io_FormatTextBuffer(buf, 0x1175, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	case 4:
		io_FormatTextBuffer(buf, 0x117c, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	}
}

/* ADDRESS: GOLDTL 0x004cffe0 */
void d2_ShowCombatCommandForm(int unused, void* object)
{
	int info[4];
	int cx;
	int cy;

	if (d2_CombatCommandFormId != -1) {
		d2_DestroyForm(d2_CombatCommandFormId);
		d2_CombatCommandFormId = -1;
	}
	if (d3_GetObjectScreenRect((void*) *(int*) ((char*) *(int*) ((char*) object + 0x184) + 0x34), info) != 0) {
		cx = info[0] + 0x30;
		cy = info[1] - 0x1e;
		d2_CombatCommandFormId = d2_LoadForm(cx, cy, "Cutscenes\\combat_cmd");
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004cefe0 */
/* ADDRESS: GOLDDE 0x004cefe0 */
void d2_DestroyHudForm(void)
{
	int h;
	h = d2_CombatCommandFormId;
	if (h != -1) {
		d2_DestroyForm(h);
		d2_CombatCommandFormId = -1;
	}
}
#else
/* ADDRESS: GOLDTL 0x004d0050 */
/* ADDRESS: GOLDDETL 0x004bd340 */
void d2_DestroyHudForm(void)
{
	if (*&d2_CombatCommandFormId != -1) {
		d2_DestroyForm(*&d2_CombatCommandFormId);
		*&d2_CombatCommandFormId = -1;
	}
}
#endif

/* Ages the effect timers of the 32 tracked records, then drives their
   proximity/visibility states against the current selection. */
/* ADDRESS: GOLDTL 0x004d0070 */
/* ADDRESS: GOLDDETL 0x004bd360 */
/* ADDRESS: GOLD 0x004cf000 */
/* ADDRESS: GOLDDE 0x004cf000 */
void cut_UpdateCombatEffects(void)
{
	V43a3f0 c;
	char** p;
	char** q;
	char* e;
	char* d;
	char* o;

	ENTITY_SLOT* g;
	char* s;
	unsigned int num;
	float v;
	float rot;
	float best;
	int found;
	int t;
	double dv;

	if (*(int*) ((char*) cut_ActivePlayerEntity + 4) == cut_CombatActive) {
		if ((unsigned int) gm_GameTicks % 350 == 0) {
			for (p = ch_ContextCharacters; (int) p < (int) &d3_DaylightCloudFactor; p++) {
				e = *p;
				if (e == 0) {
					continue;
				}

				if (*(unsigned char*) (e + 8) > 4 || *(unsigned char*) (e + 8) <= 0) {
					continue;
				}

				if (--*(unsigned char*) (e + 8) == 1) {
					*(unsigned char*) (e + 8) = 100;
					continue;
				}
				d = gm_LookupWeaponSpec(0x16e);
				t = (int) ((double) (cut_RandMod(((unsigned char) d[6] - (unsigned char) d[5])) +
									 (unsigned char) d[5]) *
						   *(float*) (e + 0x1c) * 0.01);
				cm_RequestFightPoisonDamage(*(int*) (e + 4), t, *(unsigned char*) (e + 8));
			}
		}
	}
	for (p = ch_ContextCharacters; (int) p < (int) &d3_DaylightCloudFactor; p++) {
		e = *p;
		if (e == 0) {
			continue;
		}
		s = gm_GetEquippedCombatGear(e);
		if (s != 0 && *(int*) s == 0x172) {
			t = 0;
			if (cut_ActivePlayerEntity != 0) {
				t = gm_GetEntityControlMask(*(unsigned short*) cut_ActivePlayerEntity, e);
			}
			if (t & 0x800) {
				*(unsigned int*) &c = 0;
				c.f1 = 0;
				c.r = 0x80;
				d3_SetSubtreeVisible((int) *(char**) (*(char**) (e + 0x184) + 0x34), 1);
				*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) &= ~OBJECT_FLAG_BIT;
				d3_ChangeObjectTransparency(
					*(char**) (*(char**) (e + 0x184) + 0x34),
					*(char**) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x1cc),
					c
				);
				*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) |= OBJECT_FLAG_BIT;
			}
			else {
				found = 0;
				best = 999999.0f;
				for (q = ch_ContextCharacters; (int) q < (int) &d3_DaylightCloudFactor; q++) {
					g = (ENTITY_SLOT*) *q;
					if (g == 0) {
						continue;
					}
					if (gm_EntitiesDifferByOwnerPtr(e, (char*) g) == 0) {
						continue;
					}
					if (g->health.c == 0) {
						continue;
					}
					v = gm_CalcEntityFlatDistance(e, *(char**) (*(char**) ((char*) g + 0x184) + 0x34));
					if (v < 100.0f) {
						found = 1;
						if (v < best) {
							best = v;
						}
					}
				}
				d3_SetSubtreeVisible((int) *(char**) (*(char**) (e + 0x184) + 0x34), found);
				if (found) {
					*(unsigned int*) &c = 0;
					c.f1 = 0;
					v = best * 0.01f;
					c.r = (unsigned char) (int) (255.0f - v * 255.0f);
					*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) &= ~OBJECT_FLAG_BIT;
					d3_ChangeObjectTransparency(
						*(char**) (*(char**) (e + 0x184) + 0x34),
						*(char**) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x1cc),
						c
					);
					*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) |= OBJECT_FLAG_BIT;
				}
			}
		}
		s = gm_FindEntitySlot(e);
		if (s != 0 && *(int*) (s + 4) == 2 && s[0x1d] != 0) {
			g = gm_LookupEntityRecordIn32SlotTable(*(int*) (s + 0x10));
			if (g != 0) {
				if (CompareVector3WithinTolerance(
						(float*) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x4c),
						(float*) (*(char**) (*(char**) ((char*) g + 0x184) + 0x34) + 0x4c),
						10.0f
					) == 0) {
					v = d3_ComputeYawToTarget(
						*(char**) (*(char**) (e + 0x184) + 0x34),
						(float*) (*(char**) (*(char**) ((char*) g + 0x184) + 0x34) + 0x4c)
					);
					o = *(char**) (e + 0x184);
					s = (char*) *(int*) (o + 0x128);
					if (s == 0 || (s[9] != 0x2d && s[9] != 0x3a)) {
						if (0.08 < fabs(v)) {
							rot = v * 0.25;
							s = *(char**) (o + 0x34);
							d3_SetObjectEulerRotation(
								s,
								*(int*) (s + 0x84),
								rot + *(float*) (s + 0x88),
								*(int*) (s + 0x8c)
							);
						}
					}
				}
			}
		}
	}
	d2_UpdateFloatingStatTexts();
}

/* Draws the four direction arrows of the camera pad: each mode is 1 or 2
 * depending on whether the camera vector already sits at its limit. */
#if defined(REBREW_GOLD)
#define CAM(off) ((float*) (d3_ActiveCamera + (off)))
#define SAME(off) CompareVector3WithinTolerance(CAM(off), (float*) d3_ZeroVec4, 0.2f)
#define HALF_W (d2_ScreenHeight / 2)
#define HALF_H (d2_ViewportWidth / 2)

/* ADDRESS: GOLD 0x004cf370 */
/* ADDRESS: GOLDDE 0x004cf370 */
void d2_DrawCameraPanArrows(void)
{
	void* rec;
	int a;
	int b;
	int c;
	int d;
	int mode;

	a = 0;
	b = 0;
	c = 0;
	d = 0;
	rec = d2_GetResourceData(0x52c);
	mode = d2_CameraPanModeX;
	if (mode == -1) {
		a = 1;
		if (!SAME(0xfc)) {
			a = 2;
		}
	}
	else if (mode == 1) {
		b = 1;
		if (!SAME(0xe4)) {
			b = 2;
		}
	}
	else if (mode == 0) {
		if (!SAME(0xe4)) {
			b = 1;
		}
		if (!SAME(0xfc)) {
			a = 1;
		}
	}
	mode = d2_CameraPanModeY;
	if (mode == -1) {
		c = 1;
		if (!SAME(0xb4)) {
			c = 2;
		}
	}
	else if (mode == 1) {
		d = 1;
		if (!SAME(0xcc)) {
			d = 2;
		}
	}
	else if (mode == 0) {
		if (!SAME(0xb4)) {
			c = 1;
		}
		if (!SAME(0xcc)) {
			d = 1;
		}
	}
	d2_SetClipRect(0, 0, ((int*) d2_ScreenSurface)[1], ((int*) d2_ScreenSurface)[2]);
	if (c == 2) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 525.0f - 30.0f), d2_ScreenSurface, rec, 0);
	}
	else if (c == 1) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 525.0f - 30.0f), d2_ScreenSurface, rec, c);
	}
	if (b == 2) {
		d2_DrawSpriteFromSet(8, HALF_W + 0x14, d2_ScreenSurface, rec, b);
	}
	else if (b == 1) {
		d2_DrawSpriteFromSet(8, HALF_W + 0x14, d2_ScreenSurface, rec, 3);
	}
	if (a == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, HALF_W + 0x14, d2_ScreenSurface, rec, 4);
	}
	else if (a == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, HALF_W + 0x14, d2_ScreenSurface, rec, 5);
	}
	if (d == 2) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, rec, 6);
	}
	else if (d == 1) {
		d2_DrawSpriteFromSet(HALF_H - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, rec, 7);
	}
}
#else
/* ADDRESS: GOLDTL 0x004d03e0 */
/* ADDRESS: GOLDDETL 0x004bd6d0 */
void d2_DrawCameraPanArrows(void)
{
	int res;
	int left;
	int right;
	int up;
	int down;

	right = 0;
	left = 0;
	up = 0;
	down = 0;
	res = (int) d2_GetResourceData(0x52c);
	if (d3_CameraHorizontalIndex == -1) {
		right = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			right = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 1) {
		left = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			left = 2;
		}
	}
	else if (d3_CameraHorizontalIndex == 0) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xe4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			left = 1;
		}
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xfc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			right = 1;
		}
	}
	if (d3_CameraVerticalStep == -1) {
		up = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			up = 2;
		}
	}
	else if (d3_CameraVerticalStep == 1) {
		down = 1;
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			down = 2;
		}
	}
	else if (d3_CameraVerticalStep == 0) {
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xb4), (float*) d3_ZeroVec4, 0.2f) == 0) {
			up = 1;
		}
		if (CompareVector3WithinTolerance((float*) (d3_ActiveCamera + 0xcc), (float*) d3_ZeroVec4, 0.2f) == 0) {
			down = 1;
		}
	}
	d2_SetClipRect(0, 0, *(int*) (d2_ScreenSurface + 4), *(int*) (d2_ScreenSurface + 8));
	if (up == 2) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth / 2 - 0x14,
			(525.0f * d2_UiCenterScale - 30.0f),
			d2_ScreenSurface,
			res,
			0
		);
	}
	else if (up == 1) {
		d2_DrawSpriteFromSet(
			d2_ViewportWidth / 2 - 0x14,
			(525.0f * d2_UiCenterScale - 30.0f),
			d2_ScreenSurface,
			res,
			1
		);
	}
	if (left == 2) {
		d2_DrawSpriteFromSet(8, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 2);
	}
	else if (left == 1) {
		d2_DrawSpriteFromSet(8, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 3);
	}
	if (right == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 4);
	}
	else if (right == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x28, d2_ScreenHeight / 2 + 0x14, d2_ScreenSurface, res, 5);
	}
	if (down == 2) {
		d2_DrawSpriteFromSet(d2_ViewportWidth / 2 - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, res, 6);
	}
	else if (down == 1) {
		d2_DrawSpriteFromSet(d2_ViewportWidth / 2 - 0x14, (d2_UiCenterScale * 75.0f), d2_ScreenSurface, res, 7);
	}
}
#endif

/* ADDRESS: GOLDTL 0x004d06d0 */
/* ADDRESS: GOLDDETL 0x004bd9c0 */
/* ADDRESS: GOLDDE 0x004cf670 */
void cut_UpdateCombatHoverTarget(void)
{
	float buf[4];
	char* obj;
	int* rec;
	int* meta;
	unsigned int sceneObj;
	int i;
	int count;
	int x;
	int y;
	int kind;
	int same;
	unsigned short code;

	sceneObj = *(unsigned int*) (*&d3_ActiveScene + 0xb0);
	code = 0x23;
	i = 0;
	*(int*) &d2_HoveredSceneObject = 0;
	d2_CursorStateId = 0;
	if (*&io_ActiveCursorX > 0 && *&io_ActiveCursorX < SCREEN_W && *&io_ActiveCursorY > 0 &&
		*&io_ActiveCursorY < SCREEN_H && d2_CurrentElementId == -1) {
		*(int*) &d2_HoveredSceneObject =
			(int) d3_FindSceneObjectAtScreenPoint(*&io_ActiveCursorX, *&io_ActiveCursorY, 0x40, 1);
		if (*(int*) &d2_HoveredSceneObject == 0 && *(int*) ADDR_772EB8 != 0) {
			/* NOLINTBEGIN(misc-redundant-expression): Native comparison preserves the measured match. */
			if ((d3sm_RaycastScreenPoint(sceneObj, *&io_ActiveCursorX + 0x1a, *&io_ActiveCursorY + 0x1a, &x, &y) &
				 0xff) != 0xffffffff) {
				/* NOLINTEND(misc-redundant-expression) */
				d3_GridPointToWorld(sceneObj, x, y, buf);
				buf[1] += 10.0f;
				d2_CursorStateId = 0;
			}
		}
		else {
			same = *(int*) ADDR_772EA0;
			if (same != 0) {
				d3_SetObjectVisible(same, 0);
			}
		}
	}
	if (*(int*) &d2_HoveredSceneObject == 0) {
		*(int*) ADDR_772E90 = 0;
		*(int*) &sv_HoveredCharacter = 0;
		return;
	}
	count = 0;
	for (rec = (int*) &ch_ContextCharacters; (int) rec < (int) &ch_ContextCharacters[31]; rec++) {
		i = *rec;
		if (i != 0 && *(char*) (i + 0x188) != 0) {
			if ((gm_GetEntityControlMask(*cut_ActivePlayerEntity, (char*) i) & 0x800) != 0 &&
				io_RightShiftKeyDown == 0) {
				kind = 0;
				meta = (int*) gm_GetEquippedCombatGear((char*) i);
				if (meta != 0) {
					if (*meta == 0x160) {
						code = 0x18;
					}
					else if (*meta == 0x174) {
						code = 0x19;
					}
					else if (*meta == 0x16e) {
						code = 0x1e;
					}
					else if (*meta == 0x154) {
						code = 0x1a;
					}
					else if (*meta == 0x158) {
						code = 0x1f;
					}
					else if (*meta == 0x15e) {
						code = 0x21;
					}
					else if (*meta == 0x156) {
						code = 0x23;
					}
					else if (*meta == 0x176) {
						code = 0x25;
					}
				}
				count += 1;
			}
		}
	}
	if (count > 1) {
		code = 0x23;
	}
	if (*(int*) &d2_HoveredSceneObject == 0 || d2_CurrentElementId != -1) {
		d2_CursorStateId = 0;
		return;
	}
	obj = (char*) *(int*) &d2_HoveredSceneObject;
	if (strcmp(obj, "sp_ESCAPE") == 0 && count != 0) {
		d2_CursorStateId = 0x1c;
	}
	else if (strncmp((char*) *(int*) &d2_HoveredSceneObject, "sp_CONQUER", 10) == 0 && count != 0) {
		d2_CursorStateId = 0x1b;
	}
	else if (strncmp((char*) *(int*) &d2_HoveredSceneObject, "WARE", 4) == 0 && count != 0) {
		d2_CursorStateId = 0xe;
	}
	else if (((SCENE_OBJECT_VIEW*) *(int*) &d2_HoveredSceneObject)->scene_kind == 2 && count != 0) {
		if ((gm_GetEntityControlMask(
				 *cut_ActivePlayerEntity,
				 (char*) *(int*) (*(int*) &d2_HoveredSceneObject + HOVER_ENTITY_OFF)
			 ) &
			 0x800) == 0 ||
			io_RightShiftKeyDown != 0) {
			d2_CursorStateId = code;
		}
	}
	else {
		d2_CursorStateId = 0;
	}
	sceneObj = *(unsigned int*) &d2_HoveredSceneObject;
	*(int*) ADDR_772E90 = sceneObj;
}
