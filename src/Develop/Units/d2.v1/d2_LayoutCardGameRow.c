/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
/* clang-format on */

/* SIZE 0x1c */
typedef struct {
	int win;
	int items[6];
} CARD_ROW_WIN;

/* SIZE 0x34 */
typedef struct {
	int pad0;
	unsigned char* info;
	int icon;
	char padc[0x20];
	int fixed;
	char pad30[4];
} CARD_PLAYER_SLOT;

#if defined(REBREW_GOLD)
/* SIZE 0x3c4 */
typedef struct {
	char pad0[8];
	short w;
	short h;
	char padc[0x3b8];
} D2_CARD_WIN;

/* SIZE 0x2ec */
typedef struct {
	char pad0[0x14];
	short w;
	char pad16[0x3a];
	int x60;
	char pad54[8];
	int x6c;
	char pad60[0x28c];
} D2_CARD_CTL;
#else
/* SIZE 0x3cc */
typedef struct {
	char pad0[0xc];
	int w;
	int h;
	char pad14[0x3b8];
} D2_CARD_WIN;

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int w;
	char pad1c[0x44];
	int x60;
	char pad64[8];
	int x6c;
	char pad70[0x284];
} D2_CARD_CTL;
#endif

/* SIZE 0x54 */
typedef struct {
	char pad0[0x52];
	short w;
} D2_CARD_GFX;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x18c];
	int icon;
	char pad190[0x8c];
} CARD_PLAYER_ENT;

extern CARD_ROW_WIN d2_CardGameRowWindows[];
extern CARD_PLAYER_SLOT d2_CardGameState[];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
extern short g_776658;
extern const int d2_CardSpriteBaseOffset;
#if defined(REBREW_GOLD)
extern char* txt_TextEntries[];
#endif

int io_AppendText(char*, ...);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_SetElementFont(int, int);
int d2_AddElementToWindow(int x, int y, int gfx, int win);

/* ADDRESS: GOLDTL 0x005e7b70 */
/* ADDRESS: GOLD 0x005daf40 */
/* ADDRESS: GOLDDE 0x005dadf0 */

/* Lays out one row of the panel: caption, icon, then one button per item. */
/* ADDRESS: GOLDDETL 0x005c8e20 */
void d2_LayoutCardGameRow(int row, int count, int* list)
{
	char buf[0x100];
	int w;
	int h;
	int x;
	int y;
	int i;
	int c;
	int icon;
	unsigned char* info;

	d2_CurrentWindowId = d2_CardGameRowWindows[row].win;
	io_AppendText((char*) ((int) "$C"));
	w = ((D2_CARD_WIN*) d2_Windows)[d2_CurrentWindowId].w;
	h = ((D2_CARD_WIN*) d2_Windows)[d2_CurrentWindowId].h;
	x = (w - 0xc4) / 2;
	info = d2_CardGameState[row].info;
	sprintf(buf, "%s %s %s", txt_TextEntries[(info[9] ? 0x11e : 0x114) + info[0xd]], info + 0x30, info + 0x40);
	c = d2_ShowTxt(0, 5, buf, d2_CardGameRowWindows[row].win);
	((D2_CARD_CTL*) d2_Controls)[c].w = w;
	((D2_CARD_CTL*) d2_Controls)[c].x6c = 1;
	d2_SetElementFont(c, 0x54);
	if (row != 0) {
		icon = d2_CardGameState[row].icon;
		y = h / 2;
		d2_AddElementToWindow(
			x - 0x37,
			y - ((D2_CARD_GFX*) d2_FileObjTable)[icon].w / 2,
			icon,
			d2_CardGameRowWindows[row].win
		);
	}
	else {
		icon = ((CARD_PLAYER_ENT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].icon;
		y = h / 2;
		d2_AddElementToWindow(
			x - 0x37,
			y - ((D2_CARD_GFX*) d2_FileObjTable)[icon].w / 2,
			icon,
			d2_CardGameRowWindows[row].win
		);
	}
	for (i = 0; i < count; i++, x += 0x20) {
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (d2_CardGameState[row].fixed >= 0) {
			d2_CardGameRowWindows[row].items[i] = d2_AddElementToWindow(
				x,
				y - ((D2_CARD_GFX*) d2_FileObjTable)[d2_CardSpriteBaseOffset + 0x775].w / 2,
				d2_CardSpriteBaseOffset + 0x775,
				d2_CardGameRowWindows[row].win
			);
		}
		else if (row != 0 && i < 2 && g_776658 == 4) {
			d2_CardGameRowWindows[row].items[i] = d2_AddElementToWindow(
				x,
				y - ((D2_CARD_GFX*) d2_FileObjTable)[d2_CardSpriteBaseOffset + 0x775].w / 2,
				d2_CardSpriteBaseOffset + 0x775,
				d2_CardGameRowWindows[row].win
			);
		}
		else {
			d2_CardGameRowWindows[row].items[i] = d2_AddElementToWindow(
				x,
				y - ((D2_CARD_GFX*) d2_FileObjTable)[list[i] + 0x775].w / 2,
				list[i] + 0x775,
				d2_CardGameRowWindows[row].win
			);
			if (row == 0 && i < 2) {
				((D2_CARD_CTL*) d2_Controls)[d2_CardGameRowWindows[0].items[i]].x60 = 1;
			}
		}
	}
}
