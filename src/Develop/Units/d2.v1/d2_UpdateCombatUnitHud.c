#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>

typedef struct {
	int icon;
	int frame;
	int win;
	int unused0c;
	int text;
	int name;
	int label;
	char* unit;
} GUI_ENTRY;

extern GUI_ENTRY d2_CombatUnitCards[6];
extern char str_1N1_i[9];
extern char d2_GoldWindowElementIdView[];
extern char str_empty[1];
extern int cut_CombatSelectedUnitCount;

#include "Develop/Units/d2.v1/d2_gui.h"

void ResetDisplayCounters(void);
void d2_ApplyElementEnabled(int id, int flag);
void d2_AddDisplayCounter(int key, int amt);
void d2_SetElementValue(int id, ...);
float gm_GetEntityHealthRatio(char* ent);
void io_FormatTextBuffer(char* output, int format_selector, ...);
void d2_SetControlTextByIndex(int index, char *text);
int gm_GetUnitWeaponSpec(char* obj);
void d2_DestroyGuiElement(int slot);
int d2_AddElementToWindow(short x, short y, int image, int window);
void d2_SetElementScale(int id, int scale);
unsigned short* gm_FindEntityActiveItem(char* entity);

#define HUD_CARD_END 0x9304c0
#define HUD_COUNTER cut_CombatSelectedUnitCount
#define HUD_WINDOW_STRIDE 0x3c4
#define HUD_CONTROL_SELECTION(id) (d2_Controls[id].f28)
#define HUD_CONTROL_VALUE(id) (d2_Controls[id].f08)
/* ADDRESS: GOLD 0x004cf9c0 */
void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	int* r;
	int val;
	int saved;
	unsigned short* item;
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
				d2_ApplyElementEnabled(
					((int*) d2_GoldWindowElementIdView)[d2_CombatUnitCards[i].win * (HUD_WINDOW_STRIDE / 4)],
					0
				);
				d2_ApplyElementEnabled(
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
					(int) str_1N1_i,
					*(unsigned short*) d2_CombatUnitCards[i].unit,
					(int) (gm_GetEntityHealthRatio(d2_CombatUnitCards[i].unit) * dbl_100_0)
				);
				d2_SetControlTextByIndex(d2_CombatUnitCards[i].text, buf);
				r = (int*) gm_GetUnitWeaponSpec(d2_CombatUnitCards[i].unit);
				if (r != 0 && *r != 0) {
					if (d2_CombatUnitCards[i].name != -1) {
						val = HUD_CONTROL_VALUE(d2_CombatUnitCards[i].name);
						if (val != *r + 0xdf) {
							saved = d2_CombatUnitCards[i].name;
							if (saved != -1) {
								d2_DestroyGuiElement(saved);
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
								sprintf(buf, str_fmt_i, *(int*) ((char*) item + 0x20));
								d2_SetControlTextByIndex(d2_CombatUnitCards[i].label, buf);
							}
							else {
								saved = d2_CombatUnitCards[i].label;
								if (saved != -1) {
									d2_SetControlTextByIndex(saved, str_empty);
								}
							}
						}
						else {
							saved = d2_CombatUnitCards[i].label;
							if (saved != -1) {
								d2_SetControlTextByIndex(saved, str_empty);
							}
						}
					}
				}
			}
		}
	}
}
#else
#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
extern char str_1N1_i[9];

typedef struct {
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

extern GUI_ENTRY d2_CombatUnitCards[6];
extern char d2_WindowElementIdView[];
#include "Develop/Units/d2.v1/d2_gui.h"

extern char str_empty[];

void d2_AddDisplayCounter(int key, int amt);
void io_FormatTextBuffer(char*, char*, ...);
void d2_SetLabelText(int, char*);
int d2_AddElementToWindow(int, int, int, int);
char* gm_FindEntityActiveItem(char*);
void d2_SetSlotVisibility(int, int);

#if defined(REBREW_GOLD)
extern int cut_CombatSelectedUnitCount;
#define HUD_CARD_END 0x9304c0
#define HUD_COUNTER cut_CombatSelectedUnitCount
#define HUD_WINDOW_STRIDE 0x3c4
#elif defined(REBREW_GOLDDETL)
#define HUD_CARD_END 0x95c680
#define HUD_COUNTER (*(int*) 0x71c1d8)
#define HUD_WINDOW_STRIDE 0x3cc
#else
#define HUD_CARD_END 0x9b4900
#define HUD_COUNTER (*(int*) 0x772eb8)
#define HUD_WINDOW_STRIDE 0x3cc
#endif

#ifdef REBREW_GOLD
#define HUD_CONTROL_SELECTION(id) (d2_Controls[id].f28)
#define HUD_CONTROL_VALUE(id) (d2_Controls[id].f08)
#else
#define HUD_CONTROL_SELECTION(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_038)
#define HUD_CONTROL_VALUE(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_008)
#endif

void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	char* v;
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
			v = d2_CombatUnitCards[i].unit;
			if (*(int*) (*(int*) (*(int*) (v + 0x184) + 0x34) + 0x218) == 1) {
				d2_SetSlotVisibility(
					((int*) d2_WindowElementIdView)[d2_CombatUnitCards[i].win * (HUD_WINDOW_STRIDE / 4)],
					0
				);
				d2_SetSlotVisibility(
					((int*) d2_WindowElementIdView)[d2_CombatUnitCards[i].frame * (HUD_WINDOW_STRIDE / 4)],
					0
				);
			}
			else {
				if (v[0x188] != 0) {
					((void (*)(int, int)) d2_AddDisplayCounter)(*(int*) (v + 0x18c), 1);
					d2_SetElementValue(d2_CombatUnitCards[i].icon, 1);
					HUD_COUNTER += 1;
				}
				else {
					d2_SetElementValue(d2_CombatUnitCards[i].icon, 0);
				}
				v = d2_CombatUnitCards[i].unit;
				io_FormatTextBuffer(
					buf,
					str_1N1_i,
					*(unsigned short*) d2_CombatUnitCards[i].unit,
					(int) (gm_GetEntityHealthRatio(v) * dbl_100_0)
				);
				d2_SetLabelText(d2_CombatUnitCards[i].text, buf);
				r = (int*) gm_GetUnitWeaponSpec(d2_CombatUnitCards[i].unit);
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
					d2_SetElementScale(d2_CombatUnitCards[i].name, 0xfffffffe);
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
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct {
	int icon;
	int frame;
	int win;
	int unused_00c;
	int text;
	int name;
	int label;
	char* unit;
} GUI_ENTRY;

typedef struct {
	int value_000;
	int value_004;
	int value_008;
	unsigned char pad_00c[0x2c];
	int value_038;
	unsigned char pad_03c[0x2b8];
} D2_CONTROL_VIEW;

extern int cut_CombatSelectedUnitCount;
extern GUI_ENTRY g_9b4840[6];
extern int d2_WindowElementIdView[];
extern char str_fmt_i[];
extern char str_1N1_i[];
extern char str_empty[];

void ResetDisplayCounters(void);
void d2_SetSlotVisibility(int slot, int flag);
void d2_AddDisplayCounter(int key, int amt);
float gm_GetEntityHealthRatio(char* ent);
void io_FormatTextBuffer(char* output, char* format_selector, ...);
void d2_SetLabelText(int i, const char* s);
int gm_GetUnitWeaponSpec(char* obj);
void d2_DestroyElement(int id);
int d2_AddElementToWindow(int x, int y, int a3, int win);
void d2_SetElementScale(int id, int scale);
unsigned short* gm_FindEntityActiveItem(char* entity);
int sprintf(char* buffer, const char* format, ...);
long _ftol(double);
/* ADDRESS: GOLDTL 0x004d0a20 */
/* ADDRESS: GOLDDETL 0x004bdd10 */
void d2_UpdateCombatUnitHud(void)
{
	char buf[0x100];
	GUI_ENTRY* q;
	int* r;
	int val;
	int saved;
	unsigned short* item;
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
				d2_SetSlotVisibility(d2_WindowElementIdView[g_9b4840[i].win * 243], 0);
				d2_SetSlotVisibility(d2_WindowElementIdView[g_9b4840[i].frame * 243], 0);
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
					str_1N1_i,
					*(unsigned short*) g_9b4840[i].unit,
					(int) (gm_GetEntityHealthRatio(g_9b4840[i].unit) * 100.0)
				);
				d2_SetLabelText(g_9b4840[i].text, buf);
				r = (int*) gm_GetUnitWeaponSpec(g_9b4840[i].unit);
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
								sprintf(buf, str_fmt_i, *(int*) ((char*) item + 0x20));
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
#endif
