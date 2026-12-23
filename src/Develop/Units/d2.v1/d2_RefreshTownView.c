#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>
#include <string.h>
extern char str_s_A_D_i[10];
extern char str_02i_02i[10];
extern char str_fmt_i[3];
extern char str_STADTWAPPEN_s[16];

/*
 * Town view refresh: element teardown/rebuild plus the label texts.
 *
 * The slot record at 0x007f4ca0 holds a kind byte at +0xa2; the body only
 * runs for kind 6. refreshFlags bit 0 tears the element cache down and rebuilds it,
 * otherwise the cached labels are refreshed with their current texts.
 *
 * Element records live in the 0x2f4-byte (Gold: 0x2ec) instance array behind
 * 0x01015ea0; the created ids are kept in the g_6a25xx globals.
 */

extern unsigned char g_slot_table[];

extern unsigned short gm_LocalPlayerSlot;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
extern int d2_HudRightBarSurface;
extern int d2_HudBottomRightSurface;
extern int d2_HudTopBarSurface;
/* d2_ScreenSurface: declared in d2_gui.h, included below before use. */
extern int d3_ScreenWidth;
extern int d3_ScreenHeight;
extern unsigned char main_ResolutionIndex;
extern unsigned char io_OptPanelHelp;
extern unsigned char gm_ActiveTownIndex;
extern char str_empty[];
extern int d2_HudFamilyTreeButtonId;
extern int d2_HudRankingButtonId;
extern int d2_HudCityStatsButtonId;
extern int d2_HudInventoryButtonId;
extern int d2_HudPlayerStatsButtonId;
extern int d2_HudMsgFilterBtnId;
extern int d2_HudCityMapButtonId;
extern int d2_HudCompassButtonId;
extern int d2_HudPlayerTitleButtonId;
extern int d2_HudTreasuryLabelId;
extern int d2_HudClockRectSlot;
extern int d2_HudThemeResourceId;
extern int d2_EventBarToggleButtonId;
extern int d2_EventBarLastCount;
extern int d2_ActionPopupCount;
extern int d2_ActionPopupSelectedIndex;
extern unsigned char* d2_InteriorBuilding;
extern int d2_VisitedBuilding;
extern int d2_HudTreasuryCitySlot;
extern int d2_PendingTradeCartCostDelta;
extern int d2_EventBarExpanded;
extern int sv_ActiveSceneDialogId;
extern int d2_LastTextWidth;
extern int d2_ActionPopupFormId;
extern int d3_ActiveCamera;

void d2_SetClipRect(int, int, int, int);
int d2_DrawSprite(int, int, int, int);
void d2_UpdateBuildingGroundplan(int);
char* d2_SelectFont(int);
void gm_PackGameTime(int*, char*);
int main_GetLanguage(void);
int gm_GetSeasonFromDate(char*);
void d2_DrawDefaultFontText(int, int, int, char*, int);
void* d2_GetResourceData(int);
int d2_DrawSpriteFromSet(int, int, int, void*, int);
int d2_DrawWordWrappedText(int, int, int, int, int, char*, int);
void d2_SetSlotVisibility(int, int);
void d2_SetLabelText(int, const char*);
int gm_FormatEntityTitleAndName(int, int, int, char*);
char* gm_FindPublicTreasury(int);
int gm_SumContainerCredits(int);
int gm_QueryEntitySum(int, int);
int gm_AmountToUnits(int, int);
int io_FormatTextBuffer(char*, int, ...);
int d2_FindResourceByName(const char*);
int d2_SetForm(int, int);

#define ELEM(i) ((char*) &HUD_CONTROL(i))

extern char gm_TownTable[];

/* Town record: resource name, display name, rest of the 0x2f4-byte row. */
typedef struct {
	char name[0x20];
	char title[0x20];
	char pad_40[0x2f4 - 0x40];
} TOWN_NAME_ROW;
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

int d2_AddElementToWindow(short, short, int, int);
int d2_ShowTxt(short, short, char*, int);
int d2_CreateElement(short, short, int);
void d2_PositionControl(short, short, int);
int d2_BlitShape(int, int, int, int);
int gm_SumQueryEntryValues(int);

extern int d3_ViewportLeft_2;
extern int d3_ViewportTop_2;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
extern int d2_LastTextHeight;

#define HUD_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[(i)])
#define HUD_VISIBLE value_04c
#define HUD_FLAGS flags_1c0
#define HUD_CENTERED value_05c
#define HUD_FRAME value_078
#define HUD_RESOURCE resource_id
#define HUD_TOOLTIP 0xbc
#define HUD_WINDOW GOLD_GUI_WINDOW
#define HUD_WINDOW_Y(w) ((w)->y)
#define HUD_WINDOW_ID(w) ((w)->id)
#define gm_SumContainerCredits gm_SumQueryEntryValues
#else
int d2_AddElementToWindow(int, int, int, int);
int d2_ShowTxt(int, int, char*, int);
int d2_CreateElement(int, int, int);
void d2_PositionControl(int, int, int);

#define HUD_CONTROL(i) (((D2_CONTROL_TL*) d2_Controls)[(i)])
#define HUD_VISIBLE value_05c
#define HUD_FLAGS flags_1d0
#define HUD_CENTERED value_06c
#define HUD_FRAME value_088
#define HUD_RESOURCE value_008
#define HUD_TOOLTIP 0xcc
#define HUD_WINDOW int
#define HUD_WINDOW_Y(w) ((w)[2])
#define HUD_WINDOW_ID(w) ((w)[0x9f])
#endif
extern int gm_GameTime;
extern int d2_HudTopBarXOffsets[];
#if defined(REBREW_GOLDDETL)
#define REFRESH_ADDR_662AD0 0x6159d8
#define REFRESH_ADDR_665DC8 0x618cb0
#elif defined(REBREW_GOLD)
#define REFRESH_ADDR_662AD0 ((int) &dbl_4_0)
#define REFRESH_ADDR_665DC8 ((int) &flt_0_1591549)
extern float flt_0_1591549;
#else
#define REFRESH_ADDR_662AD0 ((int) &dbl_4_0)
#define REFRESH_ADDR_665DC8 0x665dc8
#endif
#include "Develop/client_types.h"
extern double dbl_4_0;
#ifndef REBREW_GOLD
extern Win_1015f40 d2_Windows[0x60];
#endif
extern char* txt_TextEntries[];

#ifdef REBREW_GOLD
#define WINDOW_X(i) (d2_Windows[(i)].x)
#else
/* Window record: x at +4. */
#define WINDOW_X(i) (*(int*) ((char*) &d2_Windows[(i)] + 4))
#endif
/* Packed clock record at gm_GameTime: hour (short) at +4, minute at +6. */
#define CLOCK_HOUR (*(int*) ((char*) &gm_GameTime + 4) & 0xffff)
#define CLOCK_MINUTE (*(int*) ((char*) &gm_GameTime + 6))
/* ADDRESS: GOLDTL 0x00527f60 */
/* ADDRESS: GOLD 0x00522f50 */
/* ADDRESS: GOLDDE 0x00522f10 */
/* ADDRESS: GOLDDETL 0x00511170 */
void d2_RefreshTownView(unsigned char refreshFlags, int groundplanId)
{
	char buf[0x100];
	char name[0x100];
	char text[0x100];
	char date[12];
	int tmp;
	int id;
	int val;
	int si;
	void* res;
	HUD_WINDOW* w;

	if (g_slot_table[2 + gm_LocalPlayerSlot * 0x21c] != 6) {
		return;
	}
#ifdef REBREW_GOLD
	if (d2_HudRightBarSurface) {
		d2_BlitShape(d3_ViewportLeft_2, d3_ViewportTop_2, d2_ScreenSurface, d2_HudRightBarSurface);
	}
#else
	d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	if (d2_HudRightBarSurface) {
		d2_DrawSprite(d3_ScreenWidth - 0x80, 0, d2_ScreenSurface, d2_HudRightBarSurface);
	}
	if (d2_HudBottomRightSurface) {
		d2_DrawSprite(d3_ScreenWidth - 0x100, d3_ScreenHeight - 0x80, d2_ScreenSurface, d2_HudBottomRightSurface);
	}
	if (d2_HudTopBarSurface) {
		d2_DrawSprite(d2_HudTopBarXOffsets[main_ResolutionIndex], 0, d2_ScreenSurface, d2_HudTopBarSurface);
	}
#endif

	if (refreshFlags & 1) {
		if (d2_HudFamilyTreeButtonId != -1) {
			d2_DestroyElement(d2_HudFamilyTreeButtonId);
			d2_HudFamilyTreeButtonId = -1;
		}
		if (d2_HudRankingButtonId != -1) {
			d2_DestroyElement(d2_HudRankingButtonId);
			d2_HudRankingButtonId = -1;
		}
		if (d2_HudCityStatsButtonId != -1) {
			d2_DestroyElement(d2_HudCityStatsButtonId);
			d2_HudCityStatsButtonId = -1;
		}
		if (d2_HudPlayerTitleButtonId != -1) {
			d2_DestroyElement(d2_HudPlayerTitleButtonId);
			d2_HudPlayerTitleButtonId = -1;
		}
		if (d2_HudTreasuryLabelId != -1) {
			d2_DestroyElement(d2_HudTreasuryLabelId);
			d2_HudTreasuryLabelId = -1;
		}
		if (d2_HudInventoryButtonId != -1) {
			d2_DestroyElement(d2_HudInventoryButtonId);
			d2_HudInventoryButtonId = -1;
		}
		if (d2_HudPlayerStatsButtonId != -1) {
			d2_DestroyElement(d2_HudPlayerStatsButtonId);
			d2_HudPlayerStatsButtonId = -1;
		}
		if (d2_HudMsgFilterBtnId != -1) {
			d2_DestroyElement(d2_HudMsgFilterBtnId);
			d2_HudMsgFilterBtnId = -1;
		}
		if (d2_HudCityMapButtonId != -1) {
			d2_DestroyElement(d2_HudCityMapButtonId);
			d2_HudCityMapButtonId = -1;
		}
		if (d2_HudCompassButtonId != -1) {
			d2_DestroyElement(d2_HudCompassButtonId);
			d2_HudCompassButtonId = -1;
		}

		d2_HudFamilyTreeButtonId = d2_AddElementToWindow(
			0x10,
			8,
			*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c),
			d2_HudTopBarWindowId
		);
		HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_VISIBLE = 1;

		d2_HudRankingButtonId = d2_AddElementToWindow(0x23a, 0xd, 0x522, d2_HudTopBarWindowId);
		HUD_CONTROL(d2_HudRankingButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudRankingButtonId).HUD_VISIBLE = 1;

		d2_HudPlayerTitleButtonId = d2_ShowTxt(0x39, 0xd, str_empty, d2_HudTopBarWindowId);
		HUD_CONTROL(d2_HudPlayerTitleButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudPlayerTitleButtonId).HUD_VISIBLE = 1;
		HUD_CONTROL(d2_HudPlayerTitleButtonId).font = 0x55;

		d2_HudPlayerStatsButtonId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x8d), (short) (d2_ScreenHeight - 0x73), 0x583);
		HUD_CONTROL(d2_HudPlayerStatsButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudPlayerStatsButtonId).HUD_VISIBLE = 1;

		d2_HudMsgFilterBtnId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x57), (short) (d2_ScreenHeight - 0x4f), 0x7d9);
		HUD_CONTROL(d2_HudMsgFilterBtnId).HUD_FLAGS = 3;
		HUD_CONTROL(d2_HudMsgFilterBtnId).HUD_VISIBLE = 1;

		d2_HudInventoryButtonId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x2a), (short) (d2_ScreenHeight - 0x66), 0x584);
		HUD_CONTROL(d2_HudInventoryButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudInventoryButtonId).HUD_VISIBLE = 1;

		d2_HudCityMapButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x4a), 0xd6, 0x585);
		HUD_CONTROL(d2_HudCityMapButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudCityMapButtonId).HUD_VISIBLE = 1;

		d2_HudCompassButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x48), 0xd7, 0x551);
		HUD_CONTROL(d2_HudCompassButtonId).HUD_FLAGS = 0x43;
		HUD_CONTROL(d2_HudCompassButtonId).HUD_VISIBLE = 1;
		HUD_CONTROL(d2_HudCompassButtonId).kind = 8;

		d2_HudTreasuryLabelId =
			d2_CreateShowTxtElement((short) (d2_ViewportWidth - 0x6a), (short) (d2_ScreenHeight - 0x7e), str_empty);
		HUD_CONTROL(d2_HudTreasuryLabelId).HUD_CENTERED = 1;
		HUD_CONTROL(d2_HudTreasuryLabelId).font = 0x54;
		HUD_CONTROL(d2_HudTreasuryLabelId).width = 0x6b;
		HUD_CONTROL(d2_HudTreasuryLabelId).height = 0x20;
	}
	else {
		if (io_OptPanelHelp) {
			if (d2_HudFamilyTreeButtonId != -1) {
				strcpy(ELEM(d2_HudFamilyTreeButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f45]);
			}
			if (d2_HudRankingButtonId != -1) {
				strcpy(ELEM(d2_HudRankingButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f48]);
			}
			if (d2_HudPlayerTitleButtonId != -1) {
				strcpy(ELEM(d2_HudPlayerTitleButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f44]);
			}
			if (d2_HudPlayerStatsButtonId != -1) {
				strcpy(ELEM(d2_HudPlayerStatsButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f43]);
			}
			if (d2_HudInventoryButtonId != -1) {
				strcpy(ELEM(d2_HudInventoryButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f42]);
			}
			if (d2_HudCompassButtonId != -1) {
				strcpy(ELEM(d2_HudCompassButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f46]);
			}
		}
		else {
			if (d2_HudFamilyTreeButtonId != -1) {
				*(ELEM(d2_HudFamilyTreeButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudRankingButtonId != -1) {
				*(ELEM(d2_HudRankingButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudPlayerTitleButtonId != -1) {
				*(ELEM(d2_HudPlayerTitleButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudPlayerStatsButtonId != -1) {
				*(ELEM(d2_HudPlayerStatsButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudInventoryButtonId != -1) {
				*(ELEM(d2_HudInventoryButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			if (d2_HudCompassButtonId != -1) {
				*(ELEM(d2_HudCompassButtonId) + HUD_TOOLTIP) = *str_empty;
			}
		}

		d2_UpdateBuildingGroundplan(groundplanId);
		d2_SelectFont(0x55);
		gm_PackGameTime(&gm_GameTime, date);
		if (main_GetLanguage() == 2) {
			sprintf(text, str_s_A_D_i, txt_TextEntries[0x4c + gm_GetSeasonFromDate(date)], *(short*) (date + 2));
			d2_DrawDefaultFontText(WINDOW_X(d2_HudTopBarWindowId) + 0x181, 0x17, d2_ScreenSurface, text, 0);
		}
		else {
			sprintf(text, str_s_A_D_i, txt_TextEntries[0x4c + gm_GetSeasonFromDate(date)], *(short*) (date + 2));
			d2_DrawDefaultFontText(WINDOW_X(d2_HudTopBarWindowId) + 0x195, 0x17, d2_ScreenSurface, text, 0);
		}

		tmp = CLOCK_MINUTE % 0x3c;
		val = (int) (tmp * 0.8);
		res = d2_GetResourceData(0x581);
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x50, 0x11, d2_ScreenSurface, res, val);
#ifdef REBREW_GOLD
		d2_AddDirtyRect(d2_ViewportWidth - 0x50, 0x11, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
#endif

		tmp = CLOCK_HOUR * 0x3c + CLOCK_MINUTE;
		val = (int) (tmp * *(double*) REFRESH_ADDR_662AD0 * 0.016666666666666666) % 0x30;
		res = d2_GetResourceData(0x582);
		d2_DrawSpriteFromSet(d2_ViewportWidth - 0x50, 0x11, d2_ScreenSurface, res, val);
#ifdef REBREW_GOLD
		d2_AddDirtyRect(d2_ViewportWidth - 0x50, 0x11, d2_LastDrawnShapeWidth, d2_LastDrawnShapeHeight);
#endif

		if (sv_ActiveSceneDialogId == d2_HudClockRectSlot) {
			sprintf(text, str_02i_02i, CLOCK_HOUR, CLOCK_MINUTE);
			d2_SelectFont(0x54);
			d2_DrawWordWrappedText(d2_ViewportWidth - 0x50, 2, 0x2e, 0x14, d2_ScreenSurface, text, 0x28);
#ifdef REBREW_GOLD
			d2_AddDirtyRect(d2_ViewportWidth - 0x50, 2, d2_LastTextWidth, d2_LastTextHeight);
#endif
			d2_SelectFont(0x55);
		}

		if (d2_InteriorBuilding == 0 && d2_VisitedBuilding == 0 && d2_HudCompassButtonId != -1) {
			if (d2_HudCityMapButtonId != -1) {
				d2_SetSlotVisibility(d2_HudCityMapButtonId, 0);
				d2_SetSlotVisibility(d2_HudCompassButtonId, 1);
				HUD_CONTROL(d2_HudCompassButtonId).HUD_FRAME =
					(int) (fmod(*(float*) (d3_ActiveCamera + 0x88), 6.2831855f) * *(float*) REFRESH_ADDR_665DC8 * 48.0 +
						   48.5) %
					0x30;
				goto hidden;
			}
		}
		else if (d2_HudCityMapButtonId != -1) {
			d2_SetSlotVisibility(d2_HudCityMapButtonId, 1);
		}
		if (d2_HudCompassButtonId != -1) {
			d2_SetSlotVisibility(d2_HudCompassButtonId, 0);
		}
	hidden:
		d2_SelectFont(0x55);

		if (d2_HudPlayerTitleButtonId != -1) {
			gm_FormatEntityTitleAndName(gm_LocalPlayerSlot, 1, 2, name);
			strcpy(text, name);
			d2_SetLabelText(d2_HudPlayerTitleButtonId, text);
		}
		sprintf(text, str_fmt_i, *(int*) (g_slot_table + 0x194 + gm_LocalPlayerSlot * 0x21c));
		d2_DrawDefaultFontText(WINDOW_X(d2_HudTopBarWindowId) + 0x23a, 0x17, d2_ScreenSurface, text, 0);
		if (d2_HudRankingButtonId != -1) {
			d2_PositionControl(WINDOW_X(d2_HudTopBarWindowId) + d2_LastTextWidth + 0x23d, 0x18, d2_HudRankingButtonId);
		}

		if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
			if (d2_HudCityStatsButtonId != -1) {
				d2_DestroyElement(d2_HudCityStatsButtonId);
				d2_HudCityStatsButtonId = -1;
			}
		}
		else {
			if (d2_HudCityStatsButtonId == -1) {
				strcpy(name, ((TOWN_NAME_ROW*) gm_TownTable)[gm_ActiveTownIndex].name);
				strupr(name);
				sprintf(buf, str_STADTWAPPEN_s, name);
				id = d2_FindResourceByName(buf);
				if (id != -1) {
					d2_HudCityStatsButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x6e), 0x5b, id);
				}
				else {
					d2_HudCityStatsButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x6e), 0x5b, 0x5b1);
				}
				HUD_CONTROL(d2_HudCityStatsButtonId).HUD_FLAGS = 0x43;
				HUD_CONTROL(d2_HudCityStatsButtonId).HUD_VISIBLE = 1;
			}
			if (io_OptPanelHelp) {
				if (d2_HudCityStatsButtonId != -1) {
					strcpy(ELEM(d2_HudCityStatsButtonId) + HUD_TOOLTIP, txt_TextEntries[0x1f47]);
				}
			}
			else if (d2_HudCityStatsButtonId != -1) {
				*(ELEM(d2_HudCityStatsButtonId) + HUD_TOOLTIP) = *str_empty;
			}
			d2_SelectFont(0x56);
			strcpy(name, ((TOWN_NAME_ROW*) gm_TownTable)[gm_ActiveTownIndex].title);
			d2_DrawWordWrappedText(d2_ViewportWidth - 0x70, 0x5d, 0x68, 0x14, d2_ScreenSurface, name, 8);
#ifdef REBREW_GOLD
			d2_AddDirtyRect(d2_ViewportWidth - 0x70, 0x5d, d2_LastTextWidth, d2_LastTextHeight);
#endif
		}
		d2_SelectFont(0x54);

		if (d2_HudTreasuryCitySlot == 0) {
			if (d2_InteriorBuilding != 0 && *d2_InteriorBuilding == 'G') {
				si = *(int*) (d2_InteriorBuilding + 0x65);
			}
			else {
				si = gm_ActiveTownIndex;
			}
			val = gm_QueryEntitySum(*(int*) (g_slot_table + 0x178 + gm_LocalPlayerSlot * 0x21c), si) +
				  d2_PendingTradeCartCostDelta;
		}
		else {
			val = gm_SumContainerCredits(*(int*) (gm_FindPublicTreasury(d2_HudTreasuryCitySlot) + 0x14)) +
				  d2_PendingTradeCartCostDelta;
			si = gm_ActiveTownIndex;
		}
		if (d2_HudTreasuryLabelId != -1) {
			if (val != 0) {
				tmp = gm_AmountToUnits(val, si);
				io_FormatTextBuffer(text, (int) "%I~ %w", (int) (float) tmp, si);
				d2_SetLabelText(d2_HudTreasuryLabelId, text);
			}
			else {
				d2_SetLabelText(d2_HudTreasuryLabelId, txt_TextEntries[0x1f00]);
			}
		}
	}

	if (d2_HudFamilyTreeButtonId != -1) {
		if (HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_RESOURCE !=
			*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c)) {
			d2_DestroyElement(d2_HudFamilyTreeButtonId);
			d2_HudFamilyTreeButtonId = -1;
			d2_HudFamilyTreeButtonId = d2_AddElementToWindow(
				0x10,
				8,
				*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c),
				d2_HudTopBarWindowId
			);
			HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_FLAGS = 3;
			HUD_CONTROL(d2_HudFamilyTreeButtonId).HUD_VISIBLE = 1;
		}
	}
	if (d2_ActionPopupSelectedIndex < 0) {
		return;
	}
	if (d2_ActionPopupCount > 3) {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 1);
	}
	else {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
		d2_EventBarExpanded = 0;
	}
	if (d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_EventBarToggleButtonId) {
		d2_EventBarExpanded = (d2_EventBarExpanded == 0);
	}
	if (d2_EventBarLastCount != d2_ActionPopupCount ||
		(d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_EventBarToggleButtonId)) {
		if (d2_EventBarExpanded) {
			d2_SetForm(d2_ActionPopupFormId, 0);
			w = (HUD_WINDOW*) &d2_Windows[d2_CurrentWindowId];
			d2_PositionControl(d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x1d, HUD_WINDOW_Y(w), HUD_WINDOW_ID(w));
			d2_PositionControl(
				d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x4d,
				d2_ScreenHeight - 0x21,
				d2_EventBarToggleButtonId
			);
		}
		else {
			d2_SetForm(d2_ActionPopupFormId, 0);
			w = (HUD_WINDOW*) &d2_Windows[d2_CurrentWindowId];
			d2_PositionControl(d2_ViewportWidth - 0x7d, HUD_WINDOW_Y(w), HUD_WINDOW_ID(w));
			d2_PositionControl(d2_ViewportWidth - 0xad, d2_ScreenHeight - 0x21, d2_EventBarToggleButtonId);
		}
		d2_EventBarLastCount = d2_ActionPopupCount;
	}
	if (d2_EventBarExpanded) {
		d2_SetClipRect(0, 0, d2_ViewportWidth - 0x8c, d2_ScreenHeight);
		res = d2_GetResourceData(d2_HudThemeResourceId + 3);
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x37,
			d2_ScreenHeight - 0x37,
			d2_ScreenSurface,
			res,
			0
		);
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	}
}
