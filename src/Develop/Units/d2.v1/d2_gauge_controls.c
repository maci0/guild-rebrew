typedef struct
{
	char pad0[0x18];
	int x18;
	char pad1c[0x40];
	int x5c;
	char pad60[0xc];
	int x6c;
	char pad70[0x2f4 - 0x70];
} Ctl;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
typedef struct
{
	int x;
	int y;
	int x8;
	int icon;
	int x10;
	int label;
	int value;
	int x1c;
	int x20;
	int x24;
	int a[6];
	int b[6];
	int x58;
} Gauge;

extern int d2_CurrentWindowId;
extern int g_772534;
extern char* d2_Controls;
extern char* txt_NoEntityName;
extern char str_empty[];

#ifdef REBREW_GOLD
int __cdecl d2_AddElementToWindow(short, short, int, int);
#else
int __cdecl d2_AddElementToWindow(int, int, int, int);
#endif
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x3c - 0x16];
	int disabled;
	char pad40[0x4c - 0x40];
	int value_05c;
	char pad50[0x5c - 0x50];
	int value_06c;
	char pad60[0x2e8 - 0x60];
	void *associated_object;
} D2_CONTROL_TL;
#define d2_Controls g_00f8f080
#endif
typedef struct
{
	char pad0[0x18];
	int x18;
	char pad1c[0x30];
	int x4c;
	char pad50[0x1c];
	int x6c;
	char pad70[0x280];
	char* x2f0;
} fcn_005b59c0_Ctl;

typedef struct
{
	int x;
	int y;
	unsigned char* obj;
	int icon;
	int bar;
	int label;
	int value;
	int x1c;
	unsigned char state;
	char pad21[0x58 - 0x21];
	int win;
} fcn_005b59c0_Gauge;

extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char g_68c1c8[];
extern char str_fmt_s[];

void __cdecl d2_SetForm(int, int);
#ifdef REBREW_GOLD
int __cdecl d2_AddElementToWindow(short x, short y, int a3, int win);
#else
int __cdecl d2_AddElementToWindow(int x, int y, int a3, int win);
#endif
void __cdecl gm_FormatEntityTitleAndName(int, int, int, char*);
void __cdecl d2_SetLabelText(int, char*);
int __cdecl d2_AddWindowValueGauge(int x, int y, int a3, int a4, int a5, int a6, int a7, int win);
void __cdecl io_FormatTextBuffer(char*, char*, ...);
void __cdecl d2_DrawSegmentedBar(int x0, int y, int len, int t);
int __cdecl gm_GetEntityRelation(int a1, int a2);

#if defined(REBREW_GOLD)
#define GAUGE_LABEL (*(char**) 0x1440ac8)
#define GAUGE_EMPTY str_empty
#define GAUGE_SAVED_WINDOW (*(int*) 0x6ed958)
#define GAUGE_CONTROL(i) (((D2_CONTROL_GOLD*) g_00f8f080)[i])
#define GAUGE_VISIBLE(i) GAUGE_CONTROL(i).value_04c
#define GAUGE_TEXT_FLAG(i) GAUGE_CONTROL(i).value_05c
#else
#define GAUGE_LABEL txt_NoEntityName
#define GAUGE_EMPTY ""
#define GAUGE_SAVED_WINDOW g_772534
#define GAUGE_CONTROL(i) (((D2_CONTROL_TL*) d2_Controls)[i])
#define GAUGE_VISIBLE(i) GAUGE_CONTROL(i).value_05c
#define GAUGE_TEXT_FLAG(i) GAUGE_CONTROL(i).value_06c
#endif

/* ADDRESS: GOLDTL 0x005b58a0 */
/* ADDRESS: GOLDDE 0x005980a0 */
/* ADDRESS: GOLD 0x005aa220 */
void __cdecl d2_CreateGauge(int x, int y, Gauge* s)
{
	int i;

	s->icon = d2_AddElementToWindow(x, y, 0x5db, d2_CurrentWindowId);
	GAUGE_VISIBLE(s->icon) = 1;
	s->label = d2_ShowTxt(x - 0x36, y - 0x11, GAUGE_LABEL, d2_CurrentWindowId);
	GAUGE_CONTROL(s->label).width = 0xa0;
	GAUGE_TEXT_FLAG(s->label) = 1;
	s->value = d2_ShowTxt(x - 0x36, y + 0x44, GAUGE_EMPTY, d2_CurrentWindowId);
	GAUGE_CONTROL(s->value).width = 0xa0;
	GAUGE_TEXT_FLAG(s->value) = 1;
	s->x1c = -1;
	s->x10 = -1;
	s->x8 = 0;
	s->x24 = 0;
	s->x58 = GAUGE_SAVED_WINDOW;
#ifdef REBREW_GOLD
	s->x = x;
	s->y = y;
#else
	s->y = y;
	s->x = x;
#endif
	for (i = 0; i < 6; i++) {
		s->a[i] = -1;
		s->b[i] = -1;
	}
}

/* ADDRESS: GOLDTL 0x005b59c0 */
/* ADDRESS: GOLDDE 0x005981c0 */
void __cdecl d2_UpdateGauge(int eArg, int gArg, int full)
{
	char buf[0x80];
	BUILDING_PROTOTYPE *rec;
	unsigned char* e;
	fcn_005b59c0_Gauge* g;

	e = (unsigned char*) eArg;
	g = (fcn_005b59c0_Gauge*) gArg;

	rec = &((BUILDING_PROTOTYPE *)lpGebaeudePROT)[**(unsigned char**) (e + 0x16c)];
	d2_SetForm(g->win, 3);
	g->x1c = d2_AddElementToWindow(g->x + 2, g->y, *(int*) (e + 0x18c), d2_CurrentWindowId);
	gm_FormatEntityTitleAndName(*(unsigned short*) e, 1, 1, buf);
	d2_SetLabelText(g->label, buf);
	((D2_CONTROL_TL*) d2_Controls)[g->label].value_06c = 1;
	((D2_CONTROL_TL*) d2_Controls)[g->label].width = 0xa0;
	g->bar = d2_AddWindowValueGauge(g->x - 8, g->y + 0x32, 0x40, 0, 0x64, 0x75, 0x42, d2_CurrentWindowId);
	((D2_CONTROL_TL*) d2_Controls)[g->bar].disabled = 1;
	g->state = 1;
	((D2_CONTROL_TL*) d2_Controls)[g->icon].associated_object = (char*) e;
	if (*(int*) (e + 0x174) != 0 && e[0x164] == 0) {
		if (g->obj[0x165] == rec->role_230)
			io_FormatTextBuffer(buf, g_68c1c8, *(int*) (e + 0x174), 0x1a39);
		else if (g->obj[0x165] == rec->role_22f)
			io_FormatTextBuffer(buf, g_68c1c8, *(int*) (e + 0x174), 0x1a3a);
		d2_SetLabelText(g->value, buf);
		((D2_CONTROL_TL*) d2_Controls)[g->value].value_06c = 1;
		((D2_CONTROL_TL*) d2_Controls)[g->value].width = 0xa0;
	} else if (e[0x164] == 0) {
		if (g->obj[0x165] == rec->role_230)
			io_FormatTextBuffer(buf, "%s", 0x1a3b);
		else if (g->obj[0x165] == rec->role_22f)
			io_FormatTextBuffer(buf, "%s", 0x1a3c);
		d2_SetLabelText(g->value, buf);
		((D2_CONTROL_TL*) d2_Controls)[g->value].value_06c = 1;
		((D2_CONTROL_TL*) d2_Controls)[g->value].width = 0xa0;
	}
	if (full != 0) {
		d2_DrawSegmentedBar(g->x, g->y + 0x64, e[0x83], 0x4df);
		d2_DrawSegmentedBar(g->x, g->y + 0x74, e[0x82], 0x4df);
	}
	if (g->bar != -1)
		d2_SetElementValue(g->bar, 0, 0x64, (int) ((float) ((gm_GetEntityRelation(gm_LocalPlayerSlot, *(unsigned short*) g->obj) + 128.0) * 100.0) / 255.0));
}
