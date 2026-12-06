#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d2.v1/control_kinds.h"
typedef struct
{
	char pad00[0x52];
	short f52;
} D2_RES_DEF;
/* SIZE 0x54 */

typedef struct
{
	int i[0x2f4 / 4];
} D2_TEXT_BTN_ENT;
/* SIZE 0x2f4 */

typedef struct
{
	char pad00[0x52];
	short f52;
} D2_TEXT_BTN_DEF;
/* SIZE 0x54 */

#ifdef REBREW_GOLD
extern GuiEnt* d2_Controls; /* 0x00f8f080 */
#endif
#ifdef REBREW_GOLD
extern D2_RES_DEF* d2_FileObjTable; /* 0x006ed918 */
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x00fb9070 */
#endif
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x00fb9072 */
#endif
extern int d2_DefaultFontId; /* 0x005fe73c */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#ifndef REBREW_GOLD
extern char* d2_FileObjTable;
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif

int d2_AllocGuiElement(void);
int d2_AllocateElement(void);
int d2_GetResourceData(int);
void d2_SetControlText(int, int);
void d2_AddRefcount(int);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0046bdf0 */
int d2_CreateTextButton(int x, int y, int a3, int a4)
{
	int idx;

	idx = d2_AllocGuiElement();
	d2_Controls[idx].kind = d2_CONTROL_TEXT_BUTTON;
	d2_Controls[idx].f4c = 1;
	d2_Controls[idx].flags = 3;
	d2_Controls[idx].x = x;
	d2_Controls[idx].f16 = d2_FileObjTable[a3].f52;
	d2_Controls[idx].y = y;
	d2_Controls[idx].f08 = a3;
	d2_Controls[idx].f22 = 0;
	d2_Controls[idx].f24 = d2_ScreenHeight;
	d2_Controls[idx].f1e = 0;
	d2_Controls[idx].f20 = d2_ViewportWidth;
	d2_Controls[idx].font = d2_DefaultFontId;
	d2_Controls[idx].data = (char*) d2_GetResourceData(a3);
	d2_SetControlText(idx, a4);
	d2_AddRefcount(a3);
	return idx;
}
#else
/* ADDRESS: GOLDTL 0x00468cf0 */
/* ADDRESS: GOLDDE 0x0045c670 */
int d2_CreateTextButton(int x, int y, int resourceId, int text)
{
	int idx;

	idx = d2_AllocateElement();
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x20 / 4] = 9;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x5c / 4] = 1;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x1d0 / 4] = 3;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x10 / 4] = x;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x1c / 4] = ((D2_TEXT_BTN_DEF*)d2_FileObjTable)[resourceId].f52;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x14 / 4] = y;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x8 / 4] = resourceId;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x30 / 4] = 0;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x34 / 4] = d2_ScreenHeight;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x28 / 4] = 0;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x2c / 4] = d2_ViewportWidth;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0x84 / 4] = d2_DefaultFont;
	((D2_TEXT_BTN_ENT*)d2_Controls)[idx].i[0xc / 4] = d2_GetResourceData(resourceId);
	d2_SetControlText(idx, text);
	d2_AddRefcount(resourceId);
	return idx;
}
#endif
