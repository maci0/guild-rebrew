#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "d2_gui.h"
#include "d2_win.h"
extern char* txt_TextEntries[];
extern int d2_ActiveCannonUiState[8];
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	char pad50[0x1c0 - 0x50];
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
#endif
typedef struct {
	char pad00[0x5c];
	int f5c;
	char pad60[0x1d0 - 0x60];
	int f1d0;
	char pad1d4[0x2f4 - 0x1d4];
} GUI_ROW_5893D0;
int d2_CreateElement(int x, int y, int resourceId);
#if defined(REBREW_GOLD)
void d2_PositionControl(short x, short y, int id);
int d2_AddElementToWindow(short x, short y, int image, int window);
int d2_LoadForm(short x, short y, char* name);
#else
int d2_PositionControl(short x, short y, short win);
int d2_AddElementToWindow(int x, int y, int a3, int win);
int d2_LoadForm(int a0, int a1, char* text);
#endif
void d2_CenterForm(int k, int flags);
void d2_SetFormVisibility(int k, int flag);
int d2_SetForm(int k, int i);
void d2_SetValueGaugeLabel(int id, int value);
void d2_SetValueGaugeStepLabels(int slot, int n, ...);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
float gm_GetNormalizedWeatherStrength(void);
extern int gm_GameTicks;
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x56f090: addresses read from its body (D18) */
#define ADDR_9A9214 0xb08689
#define ADDR_9A9218 0xb48689
#elif defined(REBREW_GOLD)
#define ADDR_9A9214 ((int) d2_ActiveCannonUiState + 0x14)
#define ADDR_9A9218 ((int) d2_ActiveCannonUiState + 0x18)
#else
#define ADDR_9A9214 ((int) d2_ActiveCannonUiState + 0x14)
#define ADDR_9A9218 ((int) d2_ActiveCannonUiState + 0x18)
#endif
#if defined(REBREW_GOLD)
#define CANNON_MAIN_FORM "Locations\\domizil\\cannon_bottom"
#define CANNON_WEATHER_FORM "Locations\\domizil\\cannon_top"
#define CANNON_AIM_FORM "Locations\\domizil\\cannon_res"
#define CANNON_LABEL_14B5498 ((int) txt_TextEntries + 0x10178)
#define CANNON_LABEL_14B549C ((int) txt_TextEntries + 0x1017c)
#define CANNON_LABEL_14B54A0 ((int) txt_TextEntries + 0x10180)
#define CANNON_LABEL_14B54A4 ((int) txt_TextEntries + 0x10184)
#define CANNON_LABEL_14B54A8 ((int) txt_TextEntries + 0x10188)
#define CANNON_LABEL_14B54AC ((int) txt_TextEntries + 0x1018c)
#define CANNON_LABEL_14B54B0 ((int) txt_TextEntries + 0x10190)
#define CANNON_LABEL_14B54B4 ((int) txt_TextEntries + 0x10194)
#define CANNON_LABEL_14B54B8 ((int) txt_TextEntries + 0x10198)
#define CANNON_LABEL_14B54BC ((int) txt_TextEntries + 0x1019c)
#else
#define CANNON_MAIN_FORM "Locations\\domizil\\cannon_bottom"
#define CANNON_WEATHER_FORM "Locations\\domizil\\cannon_top"
#define CANNON_AIM_FORM "Locations\\domizil\\cannon_res"
#define CANNON_LABEL_14B5498 ((int) txt_TextEntries + 0x10178)
#define CANNON_LABEL_14B549C ((int) txt_TextEntries + 0x1017c)
#define CANNON_LABEL_14B54A0 ((int) txt_TextEntries + 0x10180)
#define CANNON_LABEL_14B54A4 ((int) txt_TextEntries + 0x10184)
#define CANNON_LABEL_14B54A8 ((int) txt_TextEntries + 0x10188)
#define CANNON_LABEL_14B54AC ((int) txt_TextEntries + 0x1018c)
#define CANNON_LABEL_14B54B0 ((int) txt_TextEntries + 0x10190)
#define CANNON_LABEL_14B54B4 ((int) txt_TextEntries + 0x10194)
#define CANNON_LABEL_14B54B8 ((int) txt_TextEntries + 0x10198)
#define CANNON_LABEL_14B54BC ((int) txt_TextEntries + 0x1019c)
#endif

/* ADDRESS: GOLD 0x00580d50 */
/* ADDRESS: GOLDTL 0x005893d0 */
/* ADDRESS: GOLDDETL 0x0056f090 */
/* ADDRESS: GOLDDE 0x00580a90 */
void d2_CreateCannonControls(D2_CANNON_STATE* w, int a1)
{
	int height;
	int half;
	int one;
	int v;
	int id;
	int id2;
#if defined(REBREW_GOLD)
	GOLD_GUI_WINDOW* win;
#else
	int tmp;
#endif

	height = d2_ScreenHeight;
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
	w->f_d4 = ((int (*)(short, short, int)) d2_CreateElement)(0, 0, id);
	w->f_d8 = ((int (*)(short, short, int)) d2_CreateElement)(0, d2_ScreenHeight - ((D2_BILD_GROESSE*) d2_FileObjTable)[id2].hoehe, id2);
#else
	w->f_d4 = d2_CreateElement(0, 0, id);
	tmp = d2_ScreenHeight - (int) ((D2_BILD_GROESSE*) d2_FileObjTable)[id2].hoehe;
	w->f_d8 = d2_CreateElement(0, tmp, id2);
#endif
	w->f_a4 = d2_LoadForm(0, 0, (char*) CANNON_MAIN_FORM);
	one = 1;
	d2_CenterForm(w->f_a4, one);
	d2_SetForm(w->f_a4, 0);
#if defined(REBREW_GOLD)
	win = &d2_Windows[d2_CurrentWindowId];
	d2_PositionControl(win->x, v - 0x19, win->id);
#else
	d2_PositionControl(
		((int*) d2_Windows)[d2_CurrentWindowId * 243 + 1],
		v - 0x19,
		((D2_WIN*) d2_Windows)[d2_CurrentWindowId].slot
	);
#endif
	d2_SetForm(w->f_a4, 2);
	w->f_b8 = d2_AddElementToWindow(0x59, 0xf, 0x7d5, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_b8].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_b8].flags_1d0) = 3;
	w->f_bc = d2_AddElementToWindow(0x9b, 0xf, 0x7d4, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_bc].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_bc].flags_1d0) = 3;
	d2_SetForm(w->f_a4, one);
	w->f_b0 = d2_AddWindowValueGauge(0x140, 0x14, 100, 0, 100, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(w->f_b0, 0, 4, *(int*) ADDR_9A9214, one);
	d2_SetValueGaugeLabel(w->f_b0, *(int*) CANNON_LABEL_14B54A4);
	d2_SetValueGaugeStepLabels(
		w->f_b0,
		5,
		*(int*) CANNON_LABEL_14B54AC,
		*(int*) CANNON_LABEL_14B54B0,
		*(int*) CANNON_LABEL_14B54B4,
		*(int*) CANNON_LABEL_14B54B8,
		*(int*) CANNON_LABEL_14B54BC
	);
	w->f_b4 = d2_AddWindowValueGauge(0x140, 0x32, 100, 0, 100, 0x7b, 0x82, *&d2_CurrentWindowId);
	d2_SetElementValue(w->f_b4, 0, 100, *(int*) ADDR_9A9218, one);
	d2_SetValueGaugeLabel(w->f_b4, *(int*) CANNON_LABEL_14B54A8);
	w->f_c8 = d2_AddElementToWindow(0x14, 0x17, 0x7d3, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_c8].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_c8].flags_1d0) = 3;
	w->f_cc = d2_AddElementToWindow(0x56, 0x17, 0x7d1, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_cc].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_cc].flags_1d0) = 3;
	w->f_d0 = d2_AddElementToWindow(0x98, 0x17, 0x7d2, *&d2_CurrentWindowId);
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_d0].value_05c) = one;
	(*&((D2_CONTROL_TL*) d2_Controls)[w->f_d0].flags_1d0) = 3;
	w->f_c0 = d2_LoadForm(0, 0, (char*) CANNON_WEATHER_FORM);
	d2_CenterForm(w->f_c0, one);
	d2_SetForm(w->f_c0, 0);
#if defined(REBREW_GOLD)
	win = &d2_Windows[d2_CurrentWindowId];
	d2_PositionControl(win->x, half - 0x4b, win->id);
#else
	d2_PositionControl(
		((int*) d2_Windows)[d2_CurrentWindowId * 243 + 1],
		half + -0x4b,
		((D2_WIN*) d2_Windows)[d2_CurrentWindowId].slot
	);
#endif
	d2_SetForm(w->f_c0, one);
	w->f_a8 = d2_AddWindowValueGauge(0x96, 0xb, 200, 0, 100, 0x75, 0x4c2, *&d2_CurrentWindowId);
	d2_SetElementValue(w->f_a8, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), one);
	d2_SetValueGaugeLabel(w->f_a8, *(int*) CANNON_LABEL_14B5498);
	w->f_ac = d2_AddWindowValueGauge(0x96, 0x1f, 200, 0, 100, 0x75, 0x4c2, *&d2_CurrentWindowId);
	d2_SetElementValue(w->f_ac, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), one);
	d2_SetValueGaugeLabel(w->f_ac, *(int*) CANNON_LABEL_14B549C);
	w->f_c4 = d2_AddWindowValueGauge(0x96, 0x33, 200, 0, 100, 0x75, 0x4c2, *&d2_CurrentWindowId);
	d2_SetElementValue(w->f_c4, 0, 100, (int) (*(float*) (a1 + w->f_a0 * 4 + 8) * 100.0f), one);
	d2_SetValueGaugeLabel(w->f_c4, *(int*) CANNON_LABEL_14B54A0);
	w->f_74 = d2_LoadForm(0, 0, (char*) CANNON_AIM_FORM);
	d2_CenterForm(w->f_74, 3);
	d2_SetFormVisibility(w->f_74, 0);
	w->f_70 = *&gm_GameTicks;
}
