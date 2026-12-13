#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_cannon_state.h"
extern char g_14b54c0[];
extern char str_T_a[];
extern char g_14b54c4[];
extern char g_9a9214[];
extern char g_9a9218[];
extern char g_9a921c[];
extern char g_9a9208[];
extern char g_9a920c[];
extern char g_9a9210[];
/* Refreshes the portrait graphics of one animation object: three slot frames,
   bars, the two counter labels and the position/displacement fields. */
#include "Develop/DieGildeAddOn/game/client_data.h"
int d2_GetControlValue(int);
float gm_CalcArtilleryVolleyCost(int, int, int);
void gm_GetArtilleryLimits(char*, int*, int*);
void d2_SetElementValue(int, ...);
void d2_SetElementEnabled(int, int);
int gm_CanFireCannonShot(char*, int, int, int, int*, int*);
float gm_GetNormalizedWeatherStrength(void);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x28 - 0x16];
	int value_038;
	int value_03c;
	char pad30[0x5c - 0x30];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL;
#endif
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_ShowTxt(int, int, char*, int);
void d2_SetElementFont(int, int);
void io_FormatTextBuffer(char*, char*, ...);
int gm_GetSeasonTreasury(char*, unsigned char);
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLD 0x0057fb50 */
void d2_UpdateKanoneDialog(char* obj, D2_CANNON_STATE* panel, char* a2)
{
	int level;
	int percent;
	int max;
	int rec;
	int show;
	unsigned int v1;
	unsigned int v2;
	float f;
	char text[64];

	level = d2_GetControlValue(panel->f_b0);
	percent = d2_GetControlValue(panel->f_b4);
	f = gm_CalcArtilleryVolleyCost(level, percent, 1);
	gm_GetArtilleryLimits(obj, (int*) (((char *) panel) + 0xdc), (int*) (((char *) panel) + 0xe0));
	max = panel->f_e0;
	if (max < level) {
		level = max;
	}
	d2_SetElementValue(panel->f_b0, 0, max, level);
	d2_SetElementEnabled(panel->f_cc, 1 <= panel->f_dc);
	d2_SetElementEnabled(panel->f_d0, 2 <= panel->f_dc);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_c8].value_03c =
	    panel->f_a0 == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_cc].value_03c =
	    panel->f_a0 == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_d0].value_03c =
	    panel->f_a0 == 2;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_c8].value_038 =
	    panel->f_a0 == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_cc].value_038 =
	    panel->f_a0 == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_d0].value_038 =
	    panel->f_a0 == 2;
	rec = gm_CanFireCannonShot((char*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntitySlotTable), level,
	                   percent, panel->f_a0 + 1, (int*) &v1, (int*) &v2);
	show = panel->f_20 <= 0.01f && rec != 0 &&
	       *(float*) (a2 + 8 + panel->f_a0 * 4) >= f &&
	       (*(unsigned char*) (a2 + 4) & 2) == 0;
	d2_SetElementEnabled(panel->f_b8, show);
	d2_SetElementEnabled(panel->f_bc,
	             (~*(unsigned int*) (a2 + 4) >> 1) & 1);
	d2_SetElementValue(panel->f_a8, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), 1);
	d2_SetElementValue(panel->f_ac, 0, 100, (int) (d2_CalcKanoneProgress((float*) panel) * 100.0f), 1);
	d2_SetElementValue(panel->f_c4, 0, 100,
	             (int) (*(float*) (a2 + 8 + panel->f_a0 * 4) * 100.0f), 1);
	d2_SetForm(panel->f_c0, 2);
	io_AppendText((char*) ((int) &str_dollar_C));
	rec = d2_ShowTxt(0, 0xf, *(char**) &g_14b54c0, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(short*) (*&d2_CurrentWindowId * 0x3c4 + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	io_FormatTextBuffer(text, (char*) &str_T_a, v2, v1);
	rec = d2_ShowTxt(0, 0x23, text, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(short*) (*&d2_CurrentWindowId * 0x3c4 + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	rec = d2_ShowTxt(*(short*) (*&d2_CurrentWindowId * 0x3c4 + (unsigned long)&d2_WindowMetricsView) / 2,
	                   0xf, *(char**) &g_14b54c4, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(short*) (*&d2_CurrentWindowId * 0x3c4 + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	io_FormatTextBuffer(text, (char*) &str_T_a,
	             gm_GetSeasonTreasury((char*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntitySlotTable),
	                          *&gm_ActiveTownIndex),
	             *(int*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntitySlotTable + 0x194));
	rec = d2_ShowTxt(*(short*) (*&d2_CurrentWindowId * 0x3c4 + (unsigned long)&d2_WindowMetricsView) / 2,
	                   0x23, text, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(short*) (*&d2_CurrentWindowId * 0x3c4 + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	*(int*) &g_9a9214 = level;
	*(int*) &g_9a9218 = percent;
	*(int*) &g_9a921c = panel->f_a0;
	*(int*) &g_9a9208 = panel->f_10.s32;
	*(int*) &g_9a920c = panel->f_14.s32;
	*(int*) &g_9a9210 = panel->f_18.s32;
}
#else
#include "Develop/Units/d2.v1/d2_cannon_state.h"
extern char g_14b54c0[];
extern char str_T_a[];
extern char g_14b54c4[];
extern char g_9a9214[];
extern char g_9a9218[];
extern char g_9a921c[];
extern char g_9a9208[];
extern char g_9a920c[];
extern char g_9a9210[];
/* Refreshes the portrait graphics of one animation object: three slot frames,
   bars, the two counter labels and the position/displacement fields. */
#include "Develop/DieGildeAddOn/game/client_data.h"
int d2_GetControlValue(int);
float gm_CalcArtilleryVolleyCost(int, int, int);
void gm_GetArtilleryLimits(char*, int*, int*);
void d2_CreateGuiWindow(int, ...);
void d2_SetElementEnabled(int, int);
int gm_CanFireCannonShot(char*, int, int, int, int*, int*);
float gm_GetNormalizedWeatherStrength(void);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x28 - 0x16];
	int value_038;
	int value_03c;
	char pad30[0x5c - 0x30];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL;
#endif
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_EqualizeWindowButtonWidths(int, int, char*, int);
void d2_SetElementFont(int, int);
void io_FormatTextBuffer(char*, char*, ...);
int gm_GetSeasonTreasury(char*, unsigned char);
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x00588200 */
/* ADDRESS: GOLDDE 0x0056dec0 */
void d2_UpdateKanoneDialog(char* obj, D2_CANNON_STATE* panel, char* a2)
{
	int level;
	int percent;
	int max;
	int rec;
	int show;
	unsigned int v1;
	unsigned int v2;
	float f;
	char text[64];

	level = d2_GetControlValue(panel->f_b0);
	percent = d2_GetControlValue(panel->f_b4);
	f = gm_CalcArtilleryVolleyCost(level, percent, 1);
	gm_GetArtilleryLimits(obj, (int*) (((char *) panel) + 0xdc), (int*) (((char *) panel) + 0xe0));
	max = panel->f_e0;
	if (max < level) {
		level = max;
	}
	d2_CreateGuiWindow(panel->f_b0, 0, max, level);
	d2_SetElementEnabled(panel->f_cc, 1 <= panel->f_dc);
	d2_SetElementEnabled(panel->f_d0, 2 <= panel->f_dc);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_c8].value_03c =
	    panel->f_a0 == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_cc].value_03c =
	    panel->f_a0 == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_d0].value_03c =
	    panel->f_a0 == 2;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_c8].value_038 =
	    panel->f_a0 == 0;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_cc].value_038 =
	    panel->f_a0 == 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[panel->f_d0].value_038 =
	    panel->f_a0 == 2;
	rec = gm_CanFireCannonShot((char*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntitySlotTable), level,
	                   percent, panel->f_a0 + 1, (int*) &v1, (int*) &v2);
	show = panel->f_20 <= 0.01f && rec != 0 &&
	       *(float*) (a2 + 8 + panel->f_a0 * 4) >= f &&
	       (*(unsigned char*) (a2 + 4) & 2) == 0;
	d2_SetElementEnabled(panel->f_b8, show);
	d2_SetElementEnabled(panel->f_bc,
	             (~*(unsigned int*) (a2 + 4) >> 1) & 1);
	d2_CreateGuiWindow(panel->f_a8, 0, 100, (int) (gm_GetNormalizedWeatherStrength() * 100.0f), 1);
	d2_CreateGuiWindow(panel->f_ac, 0, 100, (int) (d2_CalcKanoneProgress((float*) panel) * 100.0f), 1);
	d2_CreateGuiWindow(panel->f_c4, 0, 100,
	             (int) (*(float*) (a2 + 8 + panel->f_a0 * 4) * 100.0f), 1);
	d2_SetForm(panel->f_c0, 2);
	io_AppendText((char*) ((int) &str_dollar_C));
	rec = d2_EqualizeWindowButtonWidths(0, 0xf, *(char**) &g_14b54c0, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(int*) (*&d2_CurrentWindowId * 0x3cc + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	io_FormatTextBuffer(text, (char*) &str_T_a, v2, v1);
	rec = d2_EqualizeWindowButtonWidths(0, 0x23, text, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(int*) (*&d2_CurrentWindowId * 0x3cc + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	rec = d2_EqualizeWindowButtonWidths(*(int*) (*&d2_CurrentWindowId * 0x3cc + (unsigned long)&d2_WindowMetricsView) / 2,
	                   0xf, *(char**) &g_14b54c4, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(int*) (*&d2_CurrentWindowId * 0x3cc + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	io_FormatTextBuffer(text, (char*) &str_T_a,
	             gm_GetSeasonTreasury((char*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntitySlotTable),
	                          *&gm_ActiveTownIndex),
	             *(int*) (*&gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntitySlotTable + 0x194));
	rec = d2_EqualizeWindowButtonWidths(*(int*) (*&d2_CurrentWindowId * 0x3cc + (unsigned long)&d2_WindowMetricsView) / 2,
	                   0x23, text, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].value_06c = 1;
	((D2_CONTROL_TL*) (*(int*) &d2_Controls))[rec].width =
	    *(int*) (*&d2_CurrentWindowId * 0x3cc + (unsigned long)&d2_WindowMetricsView) / 2;
	d2_SetElementFont(rec, 0x54);
	*(int*) &g_9a9214 = level;
	*(int*) &g_9a9218 = percent;
	*(int*) &g_9a921c = panel->f_a0;
	*(int*) &g_9a9208 = panel->f_10.s32;
	*(int*) &g_9a920c = panel->f_14.s32;
	*(int*) &g_9a9210 = panel->f_18.s32;
}
#endif
