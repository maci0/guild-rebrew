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
 * Element records live in the 0x2f4-byte instance array behind
 * 0x01015ea0; the created ids are kept in the g_6a25xx globals.
 */

extern unsigned char g_slot_table[];

extern unsigned short gm_LocalPlayerSlot;
#ifndef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#endif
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
int d2_AddElementToWindow(int, int, int, int);
int d2_ShowTxt(int, int, char*, int);
int d2_CreateElement(int, int, int);
int d2_CreateShowTxtElement(int, int, char*);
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
void d2_PositionControl(int, int, int);
void d2_SetLabelText(int, const char*);
int gm_FormatEntityTitleAndName(int, int, int, char*);
char* gm_FindPublicTreasury(int);
int gm_SumContainerCredits(int);
int gm_QueryEntitySum(int, int);
int gm_AmountToUnits(int, int);
int io_FormatTextBuffer(char*, int, ...);
int d2_FindResourceByName(const char*);
int d2_SetForm(int, int);

/* Element record field: 0x2f4-byte stride behind the g_1015ea0 pointer. */
#define ELEM(i) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(i)])
#define EFIELD(i, off) (*(int*) (ELEM(i) + (off)))

/*
 * The frame keeps the two scalars ahead of the text buffers; the 8 bytes at
 * 0x18 are unreferenced padding the native frame still carries, so the
 * buffers stay at 0x20/0x120/0x220.
 */
struct town_frame {
	int tmp;          /* 0x10 */
	int pos;          /* 0x14, two shorts */
	int pad0;         /* 0x18 */
	int pad1;         /* 0x1c */
	char text[0x100]; /* 0x20 */
	char name[0x100]; /* 0x120 */
	char buf[0x100];  /* 0x220 */
};
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern char gm_CityDisplayNames[];
extern char gm_EntitySlotTable[];
extern char* txt_TextEntries[];
extern double dbl_0_8;
extern double dbl_inv_60;
extern double dbl_two_pi;
extern int gm_GameTime;
extern int d2_HudTopBarXOffsets[];
#if defined(REBREW_GOLDDETL)
#define REFRESH_ADDR_14AD034 ((int) txt_TextEntries + 0x7d14)
#define REFRESH_ADDR_14AD040 ((int) txt_TextEntries + 0x7d20)
#define REFRESH_ADDR_14AD030 ((int) txt_TextEntries + 0x7d10)
#define REFRESH_ADDR_14AD02C ((int) txt_TextEntries + 0x7d0c)
#define REFRESH_ADDR_14AD028 ((int) txt_TextEntries + 0x7d08)
#define REFRESH_ADDR_14AD038 ((int) txt_TextEntries + 0x7d18)
#define REFRESH_ADDR_14A5450 ((int) txt_TextEntries + 0x130)
#define REFRESH_ADDR_1015F44 ((int) d2_Windows + 0x4)
#define REFRESH_ADDR_7F4C06 ((int) &gm_GameTime + 0x6)
#define REFRESH_ADDR_664108 ((int) &dbl_0_8)
#define REFRESH_ADDR_7F4C04 ((int) &gm_GameTime + 0x4)
#define REFRESH_ADDR_662AD0 0x6159d8
#define REFRESH_ADDR_665DD0 ((int) &dbl_inv_60)
#define REFRESH_ADDR_662958 ((int) &dbl_two_pi)
#define REFRESH_ADDR_665DC8 0x618cb0
#define REFRESH_ADDR_665DC0 0x618ca8
#define REFRESH_ADDR_665DB8 0x618ca0
#define REFRESH_ADDR_7F4E34 ((int) gm_EntitySlotTable + 0x194)
#define REFRESH_ADDR_868060 0x810100
#define REFRESH_ADDR_14AD03C ((int) txt_TextEntries + 0x7d1c)
#define REFRESH_ADDR_868080 0x810120
#define REFRESH_ADDR_7F4E18 ((int) gm_EntitySlotTable + 0x178)
#define REFRESH_ADDR_6A2E48 "%I~ %w"
#define REFRESH_ADDR_14ACF20 ((int) txt_TextEntries + 0x7c00)
#define REFRESH_ADDR_10161BC ((int) d2_Windows + 0x27c)
#else
#define REFRESH_ADDR_14AD034 ((int) txt_TextEntries + 0x7d14)
#define REFRESH_ADDR_14AD040 ((int) txt_TextEntries + 0x7d20)
#define REFRESH_ADDR_14AD030 ((int) txt_TextEntries + 0x7d10)
#define REFRESH_ADDR_14AD02C ((int) txt_TextEntries + 0x7d0c)
#define REFRESH_ADDR_14AD028 ((int) txt_TextEntries + 0x7d08)
#define REFRESH_ADDR_14AD038 ((int) txt_TextEntries + 0x7d18)
#define REFRESH_ADDR_14A5450 ((int) txt_TextEntries + 0x130)
#define REFRESH_ADDR_1015F44 ((int) d2_Windows + 0x4)
#define REFRESH_ADDR_7F4C06 ((int) &gm_GameTime + 0x6)
#define REFRESH_ADDR_664108 ((int) &dbl_0_8)
#define REFRESH_ADDR_7F4C04 ((int) &gm_GameTime + 0x4)
#define REFRESH_ADDR_662AD0 0x662ad0
#define REFRESH_ADDR_665DD0 0x665dd0
#define REFRESH_ADDR_662958 ((int) &dbl_two_pi)
#define REFRESH_ADDR_665DC8 0x665dc8
#define REFRESH_ADDR_665DC0 0x665dc0
#define REFRESH_ADDR_665DB8 0x665db8
#define REFRESH_ADDR_7F4E34 ((int) gm_EntitySlotTable + 0x194)
#define REFRESH_ADDR_868060 0x868060
#define REFRESH_ADDR_14AD03C ((int) txt_TextEntries + 0x7d1c)
#define REFRESH_ADDR_868080 ((int) gm_CityDisplayNames)
#define REFRESH_ADDR_7F4E18 ((int) gm_EntitySlotTable + 0x178)
#define REFRESH_ADDR_6A2E48 "%I~ %w"
#define REFRESH_ADDR_14ACF20 ((int) txt_TextEntries + 0x7c00)
#define REFRESH_ADDR_10161BC ((int) d2_Windows + 0x27c)
#endif
/* ADDRESS: GOLDTL 0x00527f60 */
/* ADDRESS: GOLDDETL 0x00511170 */
void d2_RefreshTownView(unsigned char refreshFlags, int groundplanId)
{
	struct town_frame fr;
	int three = 3;
	int id;
	int val;
	int si;

	if (g_slot_table[2 + gm_LocalPlayerSlot * 0x21c] != 6) {
		return;
	}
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
		((D2_CONTROL_TL*) d2_Controls)[d2_HudFamilyTreeButtonId].flags_1d0 = 0x43;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudFamilyTreeButtonId].value_05c = 1;

		d2_HudRankingButtonId = d2_AddElementToWindow(0x23a, 0xd, 0x522, d2_HudTopBarWindowId);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudRankingButtonId].flags_1d0 = 0x43;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudRankingButtonId].value_05c = 1;

		d2_HudPlayerTitleButtonId = d2_ShowTxt(0x39, 0xd, str_empty, d2_HudTopBarWindowId);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudPlayerTitleButtonId].flags_1d0 = 0x43;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudPlayerTitleButtonId].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudPlayerTitleButtonId].font = 0x55;

		d2_HudPlayerStatsButtonId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x8d), (short) (d2_ScreenHeight - 0x73), 0x583);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudPlayerStatsButtonId].flags_1d0 = 0x43;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudPlayerStatsButtonId].value_05c = 1;

		d2_HudMsgFilterBtnId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x57), (short) (d2_ScreenHeight - 0x4f), 0x7d9);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudMsgFilterBtnId].flags_1d0 = three;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudMsgFilterBtnId].value_05c = 1;

		d2_HudInventoryButtonId =
			d2_CreateElement((short) (d2_ViewportWidth - 0x2a), (short) (d2_ScreenHeight - 0x66), 0x584);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudInventoryButtonId].flags_1d0 = 0x43;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudInventoryButtonId].value_05c = 1;

		d2_HudCityMapButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x4a), 0xd6, 0x585);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudCityMapButtonId].flags_1d0 = 0x43;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudCityMapButtonId].value_05c = 1;

		d2_HudCompassButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x48), 0xd7, 0x551);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudCompassButtonId].flags_1d0 = 0x43;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudCompassButtonId].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudCompassButtonId].kind = 8;

		d2_HudTreasuryLabelId =
			d2_CreateShowTxtElement((short) (d2_ViewportWidth - 0x6a), (short) (d2_ScreenHeight - 0x7e), str_empty);
		((D2_CONTROL_TL*) d2_Controls)[d2_HudTreasuryLabelId].value_06c = 1;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudTreasuryLabelId].font = 0x54;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudTreasuryLabelId].width = 0x6b;
		((D2_CONTROL_TL*) d2_Controls)[d2_HudTreasuryLabelId].height = 0x20;
	}
	else if (io_OptPanelHelp) {
		if (d2_HudFamilyTreeButtonId != -1) {
			strcpy(ELEM(d2_HudFamilyTreeButtonId) + 0xcc, *(char**) REFRESH_ADDR_14AD034);
		}
		if (d2_HudRankingButtonId != -1) {
			strcpy(ELEM(d2_HudRankingButtonId) + 0xcc, *(char**) REFRESH_ADDR_14AD040);
		}
		if (d2_HudPlayerTitleButtonId != -1) {
			strcpy(ELEM(d2_HudPlayerTitleButtonId) + 0xcc, *(char**) REFRESH_ADDR_14AD030);
		}
		if (d2_HudPlayerStatsButtonId != -1) {
			strcpy(ELEM(d2_HudPlayerStatsButtonId) + 0xcc, *(char**) REFRESH_ADDR_14AD02C);
		}
		if (d2_HudInventoryButtonId != -1) {
			strcpy(ELEM(d2_HudInventoryButtonId) + 0xcc, *(char**) REFRESH_ADDR_14AD028);
		}
		if (d2_HudCompassButtonId != -1) {
			strcpy(ELEM(d2_HudCompassButtonId) + 0xcc, *(char**) REFRESH_ADDR_14AD038);
		}
	}
	else {
		if (d2_HudFamilyTreeButtonId != -1) {
			*(ELEM(d2_HudFamilyTreeButtonId) + 0xcc) = *str_empty;
		}
		if (d2_HudRankingButtonId != -1) {
			*(ELEM(d2_HudRankingButtonId) + 0xcc) = *str_empty;
		}
		if (d2_HudPlayerTitleButtonId != -1) {
			*(ELEM(d2_HudPlayerTitleButtonId) + 0xcc) = *str_empty;
		}
		if (d2_HudPlayerStatsButtonId != -1) {
			*(ELEM(d2_HudPlayerStatsButtonId) + 0xcc) = *str_empty;
		}
		if (d2_HudInventoryButtonId != -1) {
			*(ELEM(d2_HudInventoryButtonId) + 0xcc) = *str_empty;
		}
		if (d2_HudCompassButtonId != -1) {
			*(ELEM(d2_HudCompassButtonId) + 0xcc) = *str_empty;
		}
	}

	d2_UpdateBuildingGroundplan(groundplanId);
	d2_SelectFont(0x55);
	gm_PackGameTime(&gm_GameTime, (char*) &fr.pos);
	if (main_GetLanguage() == 2) {
		sprintf(
			fr.text,
			str_s_A_D_i,
			*(int*) (REFRESH_ADDR_14A5450 + gm_GetSeasonFromDate((char*) &fr.pos) * 4),
			*(short*) ((char*) &fr.pos + 2)
		);
		d2_DrawDefaultFontText(
			*(int*) (REFRESH_ADDR_1015F44 + d2_HudTopBarWindowId * 0x3cc) + 0x181,
			0x17,
			d2_ScreenSurface,
			fr.text,
			0
		);
	}
	else {
		sprintf(
			fr.text,
			str_s_A_D_i,
			*(int*) (REFRESH_ADDR_14A5450 + gm_GetSeasonFromDate((char*) &fr.pos) * 4),
			*(short*) ((char*) &fr.pos + 2)
		);
		d2_DrawDefaultFontText(
			*(int*) (REFRESH_ADDR_1015F44 + d2_HudTopBarWindowId * 0x3cc) + 0x195,
			0x17,
			d2_ScreenSurface,
			fr.text,
			0
		);
	}

	fr.tmp = *(int*) REFRESH_ADDR_7F4C06 % 0x3c;
	d2_DrawSpriteFromSet(
		d2_ViewportWidth - 0x50,
		0x11,
		d2_ScreenSurface,
		d2_GetResourceData(0x581),
		(fr.tmp * *(double*) REFRESH_ADDR_664108)
	);

	fr.tmp = (*(int*) REFRESH_ADDR_7F4C04 & 0xffff) * 0x3c + *(int*) REFRESH_ADDR_7F4C06;
	d2_DrawSpriteFromSet(
		d2_ViewportWidth - 0x50,
		0x11,
		d2_ScreenSurface,
		d2_GetResourceData(0x582),
		(int) (fr.tmp * *(double*) REFRESH_ADDR_662AD0 * *(double*) REFRESH_ADDR_665DD0) % 0x30
	);

	if (sv_ActiveSceneDialogId == d2_HudClockRectSlot) {
		sprintf(fr.text, str_02i_02i, *(int*) REFRESH_ADDR_7F4C04 & 0xffff, *(int*) REFRESH_ADDR_7F4C06);
		d2_SelectFont(0x54);
		d2_DrawWordWrappedText(d2_ViewportWidth - 0x50, 2, 0x2e, 0x14, d2_ScreenSurface, fr.text, 0x28);
		d2_SelectFont(0x55);
	}

	if (d2_InteriorBuilding == 0 && d2_VisitedBuilding == 0 && d2_HudCompassButtonId != -1) {
		if (d2_HudCityMapButtonId != -1) {
			d2_SetSlotVisibility(d2_HudCityMapButtonId, 0);
			d2_SetSlotVisibility(d2_HudCompassButtonId, 1);
			((D2_CONTROL_TL*) d2_Controls)[d2_HudCompassButtonId].value_088 =
				(int) (fmod(*(float*) (d3_ActiveCamera + 0x88), *(double*) REFRESH_ADDR_662958) *
						   *(float*) REFRESH_ADDR_665DC8 * *(double*) REFRESH_ADDR_665DC0 +
					   *(double*) REFRESH_ADDR_665DB8) %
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
		gm_FormatEntityTitleAndName(gm_LocalPlayerSlot, 1, 2, fr.name);
		strcpy(fr.text, fr.name);
		d2_SetLabelText(d2_HudPlayerTitleButtonId, fr.text);
	}
	sprintf(fr.text, str_fmt_i, *(int*) (REFRESH_ADDR_7F4E34 + gm_LocalPlayerSlot * 0x21c));
	d2_DrawDefaultFontText(
		*(int*) (REFRESH_ADDR_1015F44 + d2_HudTopBarWindowId * 0x3cc) + 0x23a,
		0x17,
		d2_ScreenSurface,
		fr.text,
		0
	);
	if (d2_HudRankingButtonId != -1) {
		d2_PositionControl(
			*(int*) (REFRESH_ADDR_1015F44 + d2_HudTopBarWindowId * 0x3cc) + d2_LastTextWidth + 0x23d,
			0x18,
			d2_HudRankingButtonId
		);
	}

	if (d2_VisitedBuilding != 0 || d2_InteriorBuilding != 0) {
		if (d2_HudCityStatsButtonId != -1) {
			d2_DestroyElement(d2_HudCityStatsButtonId);
			d2_HudCityStatsButtonId = -1;
		}
	}
	else {
		if (d2_HudCityStatsButtonId == -1) {
			strcpy(fr.name, (char*) (REFRESH_ADDR_868060 + gm_ActiveTownIndex * 0x2f4));
			strupr(fr.name);
			sprintf(fr.buf, str_STADTWAPPEN_s, fr.name);
			id = d2_FindResourceByName(fr.buf);
			if (id != -1) {
				d2_HudCityStatsButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x6e), 0x5b, id);
			}
			else {
				d2_HudCityStatsButtonId = d2_CreateElement((short) (d2_ViewportWidth - 0x6e), 0x5b, 0x5b1);
			}
			((D2_CONTROL_TL*) d2_Controls)[d2_HudCityStatsButtonId].flags_1d0 = 0x43;
			((D2_CONTROL_TL*) d2_Controls)[d2_HudCityStatsButtonId].value_05c = 1;
		}
		if (io_OptPanelHelp) {
			if (d2_HudCityStatsButtonId != -1) {
				strcpy(ELEM(d2_HudCityStatsButtonId) + 0xcc, *(char**) REFRESH_ADDR_14AD03C);
			}
		}
		else if (d2_HudCityStatsButtonId != -1) {
			*(ELEM(d2_HudCityStatsButtonId) + 0xcc) = *str_empty;
		}
		d2_SelectFont(0x56);
		strcpy(fr.name, (char*) (REFRESH_ADDR_868080 + gm_ActiveTownIndex * 0x2f4));
		d2_DrawWordWrappedText(d2_ViewportWidth - 0x70, 0x5d, 0x68, 0x14, d2_ScreenSurface, fr.name, 8);
	}
	d2_SelectFont(0x54);

	if (d2_HudTreasuryCitySlot == 0) {
		if (d2_InteriorBuilding != 0 && *d2_InteriorBuilding == 'G') {
			si = *(int*) (d2_InteriorBuilding + 0x65);
		}
		else {
			si = gm_ActiveTownIndex;
		}
		val = gm_QueryEntitySum(*(int*) (REFRESH_ADDR_7F4E18 + gm_LocalPlayerSlot * 0x21c), si) +
			  d2_PendingTradeCartCostDelta;
	}
	else {
		val = gm_SumContainerCredits(*(int*) (gm_FindPublicTreasury(d2_HudTreasuryCitySlot) + 0x14)) +
			  d2_PendingTradeCartCostDelta;
		si = gm_ActiveTownIndex;
	}
	if (d2_HudTreasuryLabelId != -1) {
		if (val != 0) {
			fr.tmp = gm_AmountToUnits(val, si);
			io_FormatTextBuffer(fr.text, REFRESH_ADDR_6A2E48, (int) (float) fr.tmp, si);
			d2_SetLabelText(d2_HudTreasuryLabelId, fr.text);
		}
		else {
			d2_SetLabelText(d2_HudTreasuryLabelId, (char*) *(int*) REFRESH_ADDR_14ACF20);
		}
	}

	if (d2_HudFamilyTreeButtonId != -1) {
		if (((D2_CONTROL_TL*) d2_Controls)[d2_HudFamilyTreeButtonId].value_008 !=
			*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c)) {
			d2_DestroyElement(d2_HudFamilyTreeButtonId);
			d2_HudFamilyTreeButtonId = -1;
			d2_HudFamilyTreeButtonId = d2_AddElementToWindow(
				0x10,
				8,
				*(int*) (g_slot_table + 0x54 + gm_LocalPlayerSlot * 0x21c),
				d2_HudTopBarWindowId
			);
			((D2_CONTROL_TL*) d2_Controls)[d2_HudFamilyTreeButtonId].flags_1d0 = three;
			((D2_CONTROL_TL*) d2_Controls)[d2_HudFamilyTreeButtonId].value_05c = 1;
		}
	}
	if (d2_ActionPopupSelectedIndex < 0) {
		return;
	}
	if (d2_ActionPopupCount > three) {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 1);
		val = d2_EventBarExpanded;
	}
	else {
		d2_SetSlotVisibility(d2_EventBarToggleButtonId, 0);
		val = 0;
		d2_EventBarExpanded = val;
	}
	if (d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_EventBarToggleButtonId) {
		val = (val == 0);
		d2_EventBarExpanded = val;
	}
	if (d2_EventBarLastCount == d2_ActionPopupCount &&
		(d2_DialogButtonAction == -1 || d2_CurrentElementId != d2_EventBarToggleButtonId)) {
		goto stored;
	}
	if (val) {
		d2_SetForm(d2_ActionPopupFormId, 0);
		d2_PositionControl(
			d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x1d,
			*(int*) (0x1015f48 + d2_CurrentWindowId * 0x3cc),
			*(int*) (REFRESH_ADDR_10161BC + d2_CurrentWindowId * 0x3cc)
		);
		d2_PositionControl(
			d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x4d,
			d2_ScreenHeight - 0x21,
			d2_EventBarToggleButtonId
		);
	}
	else {
		d2_SetForm(d2_ActionPopupFormId, 0);
		d2_PositionControl(
			d2_ViewportWidth - 0x7d,
			*(int*) (0x1015f48 + d2_CurrentWindowId * 0x3cc),
			*(int*) (REFRESH_ADDR_10161BC + d2_CurrentWindowId * 0x3cc)
		);
		d2_PositionControl(d2_ViewportWidth - 0xad, d2_ScreenHeight - 0x21, d2_EventBarToggleButtonId);
	}
stored:
	d2_EventBarLastCount = d2_ActionPopupCount;
	if (d2_EventBarExpanded) {
		d2_SetClipRect(0, 0, d2_ViewportWidth - 0x8c, d2_ScreenHeight);
		d2_DrawSpriteFromSet(
			d2_ViewportWidth - d2_ActionPopupCount * 0x20 - 0x37,
			d2_ScreenHeight - 0x37,
			d2_ScreenSurface,
			d2_GetResourceData(d2_HudThemeResourceId + 3),
			0
		);
		d2_SetClipRect(0, 0, d2_ViewportWidth, d2_ScreenHeight);
	}
}
