/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/d2_window.h"
#endif
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/client_types.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

#define CONTROL(i) (((D2_GUI_CONTROL*) d2_GuiElementTable)[d2_CardGameRowWindows[0].items[i]])

#if defined(REBREW_GOLD)
#define gm_ReplaceActivePlayerCardSlot gm_ReplacePlayerCardSlot
#endif

/* SIZE 0x1c */
typedef struct {
	int win;
	int items[6];
} CARD_ROW_WIN;

/* SIZE 0x70 */
typedef struct {
	int form_id;
	int button_ids[5];
	int bet_gauge_id;
	CARD_ROW_WIN rows[3];
} CARD_GAME_UI;

/* SIZE 0x34 */
typedef struct {
	char* info;    /* +0x00 */
	int f_4;       /* +0x04 */
	int cards[7];  /* +0x08 */
	int fixed;     /* +0x24 */
	int pad_28[3]; /* +0x28 */
} CARD_GAME_PLAYER;

/* SIZE 0xc0 */
typedef struct {
	int round;                   /* +0x00 */
	CARD_GAME_PLAYER players[3]; /* +0x04 */
	int pot;                     /* +0xa0 */
	int ante;                    /* +0xa4 */
	int f_a8;                    /* +0xa8 */
	int bet;                     /* +0xac */
	int active;                  /* +0xb0 */
	int f_b4;                    /* +0xb4 */
	int winner;                  /* +0xb8 */
	int hand;                    /* +0xbc */
} CARD_GAME;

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

#if defined(REBREW_GOLD)
typedef struct {
	short width0;
	short pad0;
	int a[142];
	int scroll_content_extent;
	int b[97];
} WINMETRICS;

typedef struct {
	int a[5];
	short width;
	short pad;
	int b[5];
	int value_02c;
	int c[8];
	int value_050;
	int rest[166];
} D2CONTROL;

#endif

extern CARD_GAME_UI d2_CardGameFormId;
#define d2_CardGameButtonIds (d2_CardGameFormId.button_ids)
#define d2_CardGameBetGaugeId (d2_CardGameFormId.bet_gauge_id)
#define d2_CardGameRowWindows (d2_CardGameFormId.rows)
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int dlg, int stage);
void d2_CreateButtonRow(int windowId, int y, int* outIds, int labelCount, ...);

int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int gm_AmountToUnits(int a, unsigned char k);
#if !defined(REBREW_GOLD)
#endif
extern CARD_GAME d2_CardGameState;

#pragma pack(push, 2)
typedef struct {
	int year;
	union {
		int pair;
		struct {
			unsigned short hour;
			unsigned short minute;
		} parts;
	} time;
	int slice;
	short tail;
} GAME_CLOCK_VIEW;
#pragma pack(pop)

#define gameClock (*(GAME_CLOCK_VIEW*) &gm_ClockTimestampNow)
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
int gm_CalcPersonWealth(unsigned short);
int gm_ConvertUnitsToAmount(int, unsigned char);
float gm_RandomFloat01(void);
int gm_RandomMod(unsigned short);
void io_FormatTextBuffer(char*, int, ...);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
int d2_OpenPokerDialog(void);
int gm_InitCardGame(char*, void*);
unsigned short gm_StepCardGameRound(void);
int d2_ShowModalMessageBox(char*, int);
void d2_SetFormVisibility(int, int);
void d2_LayoutCardGameRow(int, int, int*);
int d2_GetControlValue(int);

#if defined(REBREW_GOLD)
void d2_CloseExpelWorkersWindow(void);
int gm_ReplacePlayerCardSlot(int a1);
#else
#endif
extern const int d2_CardSpriteBaseOffset;
void d2_SetElementFont(int, int);
int d2_AddElementToWindow(int x, int y, int gfx, int win);

int d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
void d2_ShowPokerHandsDialog(void);

CARD_GAME_UI d2_CardGameFormId = {-1};
CARD_GAME d2_CardGameState;

/* ADDRESS: GOLDTL 0x005e6ba0 */
/* ADDRESS: GOLD 0x005d9f30 */
/* ADDRESS: GOLDDETL 0x005c7e60 */
/* ADDRESS: GOLDDE 0x005d9de0 */
int d2_OpenPokerDialog(void)
{
	int i;

	if (d2_CardGameFormId.form_id != -1) {
		return 0;
	}
	d2_CardGameFormId.form_id = d2_LoadForm(0, 0, "Locations\\zigeuner\\poker");
	if (d2_CardGameFormId.form_id == -1) {
		return 0;
	}
	d2_CardGameBetGaugeId = -1;
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(d2_CardGameFormId.form_id);
	d2_SetForm(d2_CardGameFormId.form_id, 1);
	d2_CardGameRowWindows[1].win = d2_CurrentWindowId;
	for (i = 0; i < 5; i++) {
		d2_CardGameRowWindows[1].items[i] = -1;
	}
	d2_CardGameRowWindows[1].items[5] = 0;
	d2_SetForm(d2_CardGameFormId.form_id, 2);
	d2_CardGameRowWindows[2].win = d2_CurrentWindowId;
	for (i = 0; i < 5; i++) {
		d2_CardGameRowWindows[2].items[i] = -1;
	}
	d2_CardGameRowWindows[2].items[5] = 0;
	d2_SetForm(d2_CardGameFormId.form_id, 3);
	d2_CardGameRowWindows[0].win = d2_CurrentWindowId;
	for (i = 0; i < 5; i++) {
		d2_CardGameRowWindows[0].items[i] = -1;
	}
	d2_CardGameRowWindows[0].items[5] = 1;
	d2_SetForm(d2_CardGameFormId.form_id, 6);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		d2_CardGameButtonIds,
		5,
		txt_TextTable.txt_TextEntries[16970],
		txt_TextTable.txt_TextEntries[16971],
		txt_TextTable.txt_TextEntries[16972],
		txt_TextTable.txt_TextEntries[16973],
		txt_TextTable.txt_TextEntries[16974]
	);
	d2_SetElementEnabled(d2_CardGameButtonIds[2], 0);
	return 1;
}

/* ADDRESS: GOLD 0x005da0a0 */
/* ADDRESS: GOLDDE 0x005d9f50 */
/* ADDRESS: GOLDDETL 0x005c7fd0 */
void d2_UpdateCardGameBetGauge(int show)
{
	if (show != 0) {
		if (d2_CardGameBetGaugeId == -1) {
			d2_SetForm(d2_CardGameFormId.form_id, 5);
			d2_CardGameBetGaugeId = d2_AddWindowValueGauge(
				0,
				0,
#if defined(REBREW_GOLD)
				((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[d2_CurrentWindowId].width - 0xb4,
#else
				((int*) ((s_1015f4c*) ((char*) d2_FramePool.d2_Windows + 0xc)))[d2_CurrentWindowId * 243] - 0xb4,
#endif
				0,
				100,
				0x7b,
				2,
				d2_CurrentWindowId
			);
			d2_SetElementValue(
				d2_CardGameBetGaugeId,
				gm_AmountToUnits(d2_CardGameState.ante, ((char) gm_ActiveTownIndex)),
				gm_AmountToUnits(d2_CardGameState.f_a8, ((char) gm_ActiveTownIndex)),
				gm_AmountToUnits(d2_CardGameState.ante, ((char) gm_ActiveTownIndex)),
				1
			);
		}
		else {
			d2_SetSlotVisibility(d2_CardGameBetGaugeId, show);
		}
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x005da010 */
void d2_CloseExpelWorkersWindow(void)
{
	d2_DestroyForm(d2_CardGameFormId.form_id);
	d2_CardGameFormId.form_id = -1;
}

#else
/* ADDRESS: GOLDTL 0x005e6dd0 */
/* ADDRESS: GOLDDETL 0x005c8090 */
void d2_DestroyCardGameForm(void)
{
	d2_DestroyForm(*&d2_CardGameFormId.form_id);
	*&d2_CardGameFormId.form_id = -1;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005e6df0 */
void d2_FinalizeCardGameFormNoop(void)
{
}

#endif
#if defined(REBREW_GOLD)
#define d2_DestroyCardGameForm d2_CloseExpelWorkersWindow
#endif
/* ADDRESS: GOLDTL 0x005e6e00 */
/* ADDRESS: GOLD 0x005da180 */
/* ADDRESS: GOLDDE 0x005da030 */
/* ADDRESS: GOLDDETL 0x005c80b0 */
int d2_RunCardGameDialog(void)
{
	char text_buf[256], hinweis[256];
	ENTITY_TABLE_ENTRY* spieler_eintrag;
	int geld, dialog_id, vorherige;
	unsigned short flags;

	vorherige = -1;
	spieler_eintrag =
		gm_GetEntityTableEntry(((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c);
	if (!spieler_eintrag) {
		return 0;
	}
	geld = gm_AmountToUnits(gm_CalcPersonWealth(gm_LocalPlayerSlot), gm_ActiveTownIndex);
	if (gm_RandomFloat01() < spieler_eintrag->f_60 && gameClock.time.parts.hour > 11 && geld >= 10000) {
		spieler_eintrag->f_60 = spieler_eintrag->f_60 * 0.66f - 0.1f;
		(*(unsigned char*) ((char*) &control_QueueBuffers.io_KeyDownTable + 0x1e)) = 0;
		if (!d2_OpenPokerDialog()) {
			return 0;
		}
		if (!gm_InitCardGame(
				((char*) spiel_ActorSlots.gm_EntitySlotTable) + gm_LocalPlayerSlot * 0x21c,
				&d2_CardGameState
			)) {
			d2_DestroyCardGameForm();
			return 0;
		}
		flags = gm_StepCardGameRound();
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
				d2_DialogCloseRequested = 1;
			}
			d2_SetElementEnabled(d2_CardGameButtonIds[0], flags & 1);
			d2_SetElementEnabled(d2_CardGameButtonIds[1], flags & 8);
			d2_SetElementEnabled(d2_CardGameButtonIds[3], flags & 0x10);
			d2_UpdateCardGameBetGauge((flags & 1) && (flags & 0x20));
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CardGameButtonIds[1] == d2_CurrentElementId) {
					io_FormatTextBuffer(hinweis, 0x4263);
					if (d2_ShowModalMessageBox(hinweis, 0x101)) {
						d2_DialogCloseRequested = 1;
					}
				}
				if (d2_CardGameButtonIds[4] == d2_CurrentElementId) {
					d2_SetFormVisibility(d2_CardGameFormId.form_id, 0);
					d2_ShowPokerHandsDialog();
					d2_SetFormVisibility(d2_CardGameFormId.form_id, 1);
				}
			}
			switch (d2_CardGameState.round) {
			case 1:
				if (vorherige != 1) {
					vorherige = 1;
					d2_LayoutCardGameRow(1, 0, 0);
					d2_LayoutCardGameRow(2, 0, 0);
					d2_LayoutCardGameRow(0, 0, 0);
				}
				d2_SetForm(d2_CardGameFormId.form_id, 4);
				if (!d2_CardGameState.active) {
					strcpy(text_buf, txt_TextTable.txt_TextEntries[0x4250]);
					io_AppendText(text_buf);
					if (d2_MouseInputTables.d2_DialogButtonAction != -1 &&
						d2_CardGameButtonIds[0] == d2_CurrentElementId) {
						d2_CardGameState.bet =
							gm_ConvertUnitsToAmount(d2_GetControlValue(d2_CardGameBetGaugeId), gm_ActiveTownIndex);
						flags = gm_StepCardGameRound();
					}
				}
				else {
					sprintf(
						text_buf,
						txt_TextTable.txt_TextEntries[0x424f],
						d2_CardGameState.players[d2_CardGameState.active].info + 0x30,
						d2_CardGameState.players[d2_CardGameState.active].info + 0x40
					);
					io_AppendText(text_buf);
					io_FormatTextBuffer(text_buf, 0x4251, d2_CardGameState.ante);
					io_AppendText(text_buf);
					if (d2_MouseInputTables.d2_DialogButtonAction != -1 &&
						d2_CardGameButtonIds[3] == d2_CurrentElementId) {
						flags = gm_StepCardGameRound();
					}
				}
				break;
			case 2:
				d2_SetForm(d2_CardGameFormId.form_id, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4256);
				io_AppendText(text_buf);
				if (d2_CardGameState.active) {
					io_FormatTextBuffer(text_buf, 0x425a, d2_CardGameState.bet);
					io_AppendText(text_buf);
				}
				else {
					io_AppendText(txt_TextTable.txt_TextEntries[0x4259]);
				}
				d2_LayoutCardGameRow(1, 3, d2_CardGameState.players[1].cards);
				d2_LayoutCardGameRow(2, 3, d2_CardGameState.players[2].cards);
				d2_LayoutCardGameRow(0, 3, d2_CardGameState.players[0].cards);
				flags = gm_StepCardGameRound();
				break;
			case 3:
				if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
					if (d2_CardGameButtonIds[0] == d2_CurrentElementId) {
						if (!d2_CardGameState.active) {
							d2_CardGameState.bet =
								gm_ConvertUnitsToAmount(d2_GetControlValue(d2_CardGameBetGaugeId), gm_ActiveTownIndex);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, d2_CardGameState.players[0].cards);
						d2_LayoutCardGameRow(1, 4, d2_CardGameState.players[1].cards);
						d2_LayoutCardGameRow(2, 4, d2_CardGameState.players[2].cards);
					}
					else if (d2_CardGameButtonIds[1] == d2_CurrentElementId) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 4:
				d2_SetForm(d2_CardGameFormId.form_id, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4257);
				io_AppendText(text_buf);
				if (d2_CardGameState.active) {
					io_FormatTextBuffer(text_buf, 0x425a, d2_CardGameState.bet);
					io_AppendText(text_buf);
				}
				else {
					io_AppendText(txt_TextTable.txt_TextEntries[0x4259]);
				}
				if (vorherige != 4) {
					vorherige = 4;
					d2_LayoutCardGameRow(1, 4, d2_CardGameState.players[1].cards);
					d2_LayoutCardGameRow(2, 4, d2_CardGameState.players[2].cards);
					d2_LayoutCardGameRow(0, 4, d2_CardGameState.players[0].cards);
				}
				flags = gm_StepCardGameRound();
				break;
			case 5:
				if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
					if (d2_CardGameButtonIds[0] == d2_CurrentElementId) {
						if (!d2_CardGameState.active) {
							d2_CardGameState.bet =
								gm_ConvertUnitsToAmount(d2_GetControlValue(d2_CardGameBetGaugeId), gm_ActiveTownIndex);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, d2_CardGameState.players[0].cards);
						d2_LayoutCardGameRow(1, 4, d2_CardGameState.players[1].cards);
						d2_LayoutCardGameRow(2, 4, d2_CardGameState.players[2].cards);
					}
					else if (d2_CardGameButtonIds[1] == d2_CurrentElementId) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 6:
				d2_SetForm(d2_CardGameFormId.form_id, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_AppendText(txt_TextTable.txt_TextEntries[0x425b]);
				CONTROL(0).value_060 = 0;
				CONTROL(1).value_060 = 0;
				CONTROL(2).value_060 = 1;
				CONTROL(3).value_060 = 1;
				CONTROL(0).value_05c = 1;
				CONTROL(0).flags_1d0 = 3;
				CONTROL(1).value_05c = 1;
				CONTROL(1).flags_1d0 = 3;
				if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
					if (d2_CardGameRowWindows[0].items[0] == d2_CurrentElementId) {
						CONTROL(0).value_038 = !CONTROL(0).value_038;
						CONTROL(1).value_038 = 0;
						if (CONTROL(0).value_038) {
							d2_SetElementEnabled(d2_CardGameButtonIds[2], 1);
						}
						else {
							d2_SetElementEnabled(d2_CardGameButtonIds[2], 0);
						}
					}
					else if (d2_CardGameRowWindows[0].items[1] == d2_CurrentElementId) {
						CONTROL(1).value_038 = !CONTROL(1).value_038;
						CONTROL(0).value_038 = 0;
						if (CONTROL(1).value_038) {
							d2_SetElementEnabled(d2_CardGameButtonIds[2], 1);
						}
						else {
							d2_SetElementEnabled(d2_CardGameButtonIds[2], 0);
						}
					}
					else if (d2_CardGameButtonIds[2] == d2_CurrentElementId) {
						d2_SetElementEnabled(d2_CardGameButtonIds[2], 0);
						if (CONTROL(0).value_038) {
							gm_ReplaceActivePlayerCardSlot(0);
						}
						else if (CONTROL(1).value_038) {
							gm_ReplaceActivePlayerCardSlot(1);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, d2_CardGameState.players[0].cards);
						d2_LayoutCardGameRow(1, 4, d2_CardGameState.players[1].cards);
						d2_LayoutCardGameRow(2, 4, d2_CardGameState.players[2].cards);
					}
					else if (d2_CardGameButtonIds[3] == d2_CurrentElementId) {
						d2_SetElementEnabled(d2_CardGameButtonIds[2], 0);
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, d2_CardGameState.players[0].cards);
						d2_LayoutCardGameRow(1, 4, d2_CardGameState.players[1].cards);
						d2_LayoutCardGameRow(2, 4, d2_CardGameState.players[2].cards);
					}
					else if (d2_CardGameButtonIds[1] == d2_CurrentElementId) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 7:
				CONTROL(0).value_060 = 1;
				CONTROL(1).value_060 = 1;
				CONTROL(2).value_060 = 0;
				CONTROL(3).value_060 = 0;
				CONTROL(0).value_05c = 0;
				CONTROL(0).flags_1d0 = 0;
				CONTROL(1).value_05c = 0;
				CONTROL(1).flags_1d0 = 0;
				d2_SetForm(d2_CardGameFormId.form_id, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				if (d2_CardGameState.players[1].fixed != -1) {
					sprintf(
						text_buf,
						txt_TextTable.txt_TextEntries[0x425c],
						d2_CardGameState.players[1].info + 0x30,
						d2_CardGameState.players[1].info + 0x40
					);
					io_AppendText(text_buf);
				}
				else {
					sprintf(
						text_buf,
						txt_TextTable.txt_TextEntries[0x425d],
						d2_CardGameState.players[1].info + 0x30,
						d2_CardGameState.players[1].info + 0x40
					);
					io_AppendText(text_buf);
				}
				if (d2_CardGameState.players[2].fixed != -1) {
					sprintf(
						text_buf,
						txt_TextTable.txt_TextEntries[0x425c],
						d2_CardGameState.players[2].info + 0x30,
						d2_CardGameState.players[2].info + 0x40
					);
					io_AppendText(text_buf);
				}
				else {
					sprintf(
						text_buf,
						txt_TextTable.txt_TextEntries[0x425d],
						d2_CardGameState.players[2].info + 0x30,
						d2_CardGameState.players[2].info + 0x40
					);
					io_AppendText(text_buf);
				}
				if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CardGameButtonIds[3] == d2_CurrentElementId) {
					flags = gm_StepCardGameRound();
				}
				break;
			case 8:
				d2_SetForm(d2_CardGameFormId.form_id, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4258);
				io_AppendText(text_buf);
				if (d2_CardGameState.active) {
					io_FormatTextBuffer(text_buf, 0x425a, d2_CardGameState.bet);
					io_AppendText(text_buf);
				}
				else {
					io_AppendText(txt_TextTable.txt_TextEntries[0x4259]);
				}
				d2_LayoutCardGameRow(1, 5, d2_CardGameState.players[1].cards);
				d2_LayoutCardGameRow(2, 5, d2_CardGameState.players[2].cards);
				d2_LayoutCardGameRow(0, 5, d2_CardGameState.players[0].cards);
				flags = gm_StepCardGameRound();
				break;
			case 9:
				if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
					if (d2_CardGameButtonIds[0] == d2_CurrentElementId) {
						if (!d2_CardGameState.active) {
							d2_CardGameState.bet =
								gm_ConvertUnitsToAmount(d2_GetControlValue(d2_CardGameBetGaugeId), gm_ActiveTownIndex);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 5, d2_CardGameState.players[0].cards);
						d2_LayoutCardGameRow(1, 5, d2_CardGameState.players[1].cards);
						d2_LayoutCardGameRow(2, 5, d2_CardGameState.players[2].cards);
					}
					else if (d2_CardGameButtonIds[1] == d2_CurrentElementId) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 10:
				gm_StepCardGameRound();
				d2_LayoutCardGameRow(0, 5, d2_CardGameState.players[0].cards);
				d2_LayoutCardGameRow(1, 5, d2_CardGameState.players[1].cards);
				d2_LayoutCardGameRow(2, 5, d2_CardGameState.players[2].cards);
				d2_SetForm(d2_CardGameFormId.form_id, 4);
				if (!(unsigned short) d2_CardGameState.winner) {
					io_FormatTextBuffer(text_buf, 0x4265, d2_CardGameState.hand + 0x4266, d2_CardGameState.pot);
				}
				else {
					io_FormatTextBuffer(
						text_buf,
						0x4264,
						d2_CardGameState.players[(unsigned short) d2_CardGameState.winner].info + 0x30,
						d2_CardGameState.players[(unsigned short) d2_CardGameState.winner].info + 0x40,
						d2_CardGameState.hand + 0x4266,
						d2_CardGameState.pot
					);
				}
				io_AppendText(text_buf);
				break;
			case 11:
				if (d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CardGameButtonIds[3] == d2_CurrentElementId) {
					d2_DialogCloseRequested = 1;
				}
				break;
			}
		} while (main_RunFrameLoop((void*) d2_RunCardGameDialog, 0x777c7));
		d2_DestroyCardGameForm();
		return 1;
	}
	dialog_id = d2_LoadForm(0, 0, "Misc\\Messagebox");
	if (!dialog_id) {
		return 0;
	}
	d2_CenterDialogWindows(d2_CardGameFormId.form_id);
	io_FormatTextBuffer(text_buf, 0x4239, 0x4238);
	io_AppendText(text_buf);
	while (main_RunFrameLoop((void*) d2_RunCardGameDialog, 0x777c7)) {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) ||
			(*(unsigned char*) ((char*) &control_QueueBuffers.io_KeyDownTable + 0x1))) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(dialog_id);
	return 0;
}
#if defined(REBREW_GOLD)
#undef d2_DestroyCardGameForm
#endif

#if defined(REBREW_GOLD)
#endif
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
	w = ((D2_CARD_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].w;
	h = ((D2_CARD_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[d2_CurrentWindowId].h;
	x = (w - 0xc4) / 2;
	info = ((CARD_PLAYER_SLOT*) &d2_CardGameState)[row].info;
	sprintf(
		buf,
		"%s %s %s",
		txt_TextTable.txt_TextEntries[(info[9] ? 0x11e : 0x114) + info[0xd]],
		info + 0x30,
		info + 0x40
	);
	c = d2_ShowTxt(0, 5, buf, d2_CardGameRowWindows[row].win);
	((D2_CARD_CTL*) d2_GuiElementTable)[c].w = w;
	((D2_CARD_CTL*) d2_GuiElementTable)[c].x6c = 1;
	d2_SetElementFont(c, 0x54);
	if (row != 0) {
		icon = ((CARD_PLAYER_SLOT*) &d2_CardGameState)[row].icon;
		y = h / 2;
		d2_AddElementToWindow(
			x - 0x37,
			y - ((D2_CARD_GFX*) d2_FileObjTable)[icon].w / 2,
			icon,
			d2_CardGameRowWindows[row].win
		);
	}
	else {
		icon = ((CARD_PLAYER_ENT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].icon;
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
		if (((CARD_PLAYER_SLOT*) &d2_CardGameState)[row].fixed >= 0) {
			d2_CardGameRowWindows[row].items[i] = d2_AddElementToWindow(
				x,
				y - ((D2_CARD_GFX*) d2_FileObjTable)[d2_CardSpriteBaseOffset + 0x775].w / 2,
				d2_CardSpriteBaseOffset + 0x775,
				d2_CardGameRowWindows[row].win
			);
		}
		else if (row != 0 && i < 2 && *(short*) &d2_CardGameState.winner == 4) {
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
				((D2_CARD_CTL*) d2_GuiElementTable)[d2_CardGameRowWindows[0].items[i]].x60 = 1;
			}
		}
	}
}
#if defined(REBREW_GOLD)
#endif

#if defined(REBREW_GOLD)
#define d2_ShowTxt ((int (*)(int, int, char*, int)) d2_ShowTxt)
/* ADDRESS: GOLD 0x005db260 */
/* ADDRESS: GOLDDE 0x005db110 */
void d2_ShowPokerHandsDialog(void)
{
	int window_id, ui_index, close_button_id, spin_text_id, upper_button_id, lower_button_id, text_width;
	window_id = d2_LoadForm(0, 0, "Locations\\zigeuner\\poker2");
	if (window_id == -1) {
		return;
	}
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(window_id);
	d2_SetForm(window_id, 1);
	io_AppendText((char*) 0x423e);
	d2_SetForm(window_id, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, &close_button_id, 1, txt_TextTable.txt_TextEntries[16969]);
	d2_SetForm(window_id, 2);
	text_width = ((WINMETRICS*) ((char*) d2_FramePool.d2_Windows + 0x8))[d2_CurrentWindowId].width0 - 0xd2;
	ui_index = d2_CurrentWindowId;
	d2_SetForm(window_id, 4);
	d2_CreateWindowScrollbar(
		0,
		0,
		d2_CurrentWindowId,
		ui_index,
		0x35,
		&lower_button_id,
		&upper_button_id,
		&spin_text_id
	);
	d2_SetForm(window_id, 2);
	io_AppendText((char*) 0x4247);
	io_AppendText((char*) 0x4248);
	ui_index = d2_AddElementToWindow(5, 0xa0, 0x779, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0xa0, 0x77a, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0xa0, 0x77f, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_050 = 1;
	ui_index = d2_AddElementToWindow(0x65, 0xa0, 0x784, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_050 = 1;
	ui_index = d2_AddElementToWindow(0x85, 0xa0, 0x78a, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0xc9, txt_TextTable.txt_TextEntries[16959], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x10d, 0x779, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x10d, 0x77a, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x10d, 0x785, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x10d, 0x786, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x10d, 0x78a, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0x136, txt_TextTable.txt_TextEntries[16960], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x17a, 0x781, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x17a, 0x782, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x17a, 0x783, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x17a, 0x777, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_050 = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x17a, 0x77b, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0x1a3, txt_TextTable.txt_TextEntries[16961], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x1e7, 0x775, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x1e7, 0x77a, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x1e7, 0x77f, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x1e7, 0x782, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x1e7, 0x786, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x210, txt_TextTable.txt_TextEntries[16962], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x254, 0x781, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x254, 0x782, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x254, 0x783, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x254, 0x789, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x254, 0x78a, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x27d, txt_TextTable.txt_TextEntries[16963], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x2c1, 0x777, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x2c1, 0x77b, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x2c1, 0x783, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x2c1, 0x787, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x2c1, 0x78b, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x2ea, txt_TextTable.txt_TextEntries[16964], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x32e, 0x789, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x32e, 0x78a, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x32e, 0x78b, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x32e, 0x78c, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x32e, 0x77b, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_050 = 1;
	ui_index = d2_ShowTxt(0xcb, 0x357, txt_TextTable.txt_TextEntries[16965], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	ui_index = d2_AddElementToWindow(5, 0x39b, 0x778, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x25, 0x39b, 0x77c, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x45, 0x39b, 0x780, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x65, 0x39b, 0x784, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_AddElementToWindow(0x85, 0x39b, 0x788, d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].value_02c = 1;
	ui_index = d2_ShowTxt(0xcb, 0x3c4, txt_TextTable.txt_TextEntries[16966], d2_CurrentWindowId);
	((D2CONTROL*) d2_GuiElementTable)[ui_index].width = text_width;
	d2_SetElementFont(ui_index, 0x54);
	d2_MouseInputTables.d2_DialogButtonAction = 1;
	((WINMETRICS*) ((char*) d2_FramePool.d2_Windows + 0x8))[d2_CurrentWindowId].scroll_content_extent += 8;
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
		if ((d2_MouseInputTables.d2_DialogButtonAction != -1) && (d2_CurrentElementId == close_button_id)) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowPokerHandsDialog, 0x777c7));
	d2_DestroyForm(window_id);
}
#undef d2_ShowTxt

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x005e7e30 */
/* ADDRESS: GOLDDETL 0x005c90e0 */
void d2_ShowPokerHandsDialog(void)
{
	int dialog_id, content_window_or_control_id, close_button_id, scroll_count_label, scroll_up_control,
		scroll_down_control, description_width;
	dialog_id = d2_LoadForm(0, 0, "Locations\\zigeuner\\poker2");
	if (dialog_id == -1) {
		return;
	}
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dialog_id);
	d2_SetForm(dialog_id, 1);
	io_AppendText((char*) 0x423e);
	d2_SetForm(dialog_id, 3);
	d2_CreateButtonRow(
		(d2_CurrentWindowId),
		0,
		&close_button_id,
		1,
		(*(char**) ((int) txt_TextTable.txt_TextEntries + 0x10924))
	);
	d2_SetForm(dialog_id, 2);
	description_width =
		*(int*) ((d2_CurrentWindowId) * 0x3cc + (int) ((s_1015f4c*) ((char*) d2_FramePool.d2_Windows + 0xc))) - 0xd2;
	content_window_or_control_id = (d2_CurrentWindowId);
	d2_SetForm(dialog_id, 4);
	d2_CreateWindowScrollbar(
		0,
		0,
		(d2_CurrentWindowId),
		content_window_or_control_id,
		0x35,
		&scroll_down_control,
		&scroll_up_control,
		&scroll_count_label
	);
	d2_SetForm(dialog_id, 2);
	io_AppendText((char*) 0x4247);
	io_AppendText((char*) 0x4248);
	content_window_or_control_id = d2_AddElementToWindow(5, 0xa0, 0x779, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0xa0, 0x77a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0xa0, 0x77f, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0xa0, 0x784, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0xa0, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0xc9, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x108fc)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x10d, 0x779, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x10d, 0x77a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x10d, 0x785, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x10d, 0x786, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x10d, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0x136, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x10900)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x17a, 0x781, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x17a, 0x782, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x17a, 0x783, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x17a, 0x777, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x17a, 0x77b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0x1a3, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x10904)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x1e7, 0x775, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x1e7, 0x77a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x1e7, 0x77f, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x1e7, 0x782, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x1e7, 0x786, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0x210, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x10908)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x254, 0x781, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x254, 0x782, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x254, 0x783, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x254, 0x789, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x254, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0x27d, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x1090c)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x2c1, 0x777, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x2c1, 0x77b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x2c1, 0x783, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x2c1, 0x787, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x2c1, 0x78b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0x2ea, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x10910)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x32e, 0x789, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x32e, 0x78a, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x32e, 0x78b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x32e, 0x78c, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x32e, 0x77b, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_060 = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0x357, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x10914)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	content_window_or_control_id = d2_AddElementToWindow(5, 0x39b, 0x778, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x25, 0x39b, 0x77c, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x45, 0x39b, 0x780, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x65, 0x39b, 0x784, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id = d2_AddElementToWindow(0x85, 0x39b, 0x788, (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].value_03c = 1;
	content_window_or_control_id =
		d2_ShowTxt(0xcb, 0x3c4, (*(char**) ((int) txt_TextTable.txt_TextEntries + 0x10918)), (d2_CurrentWindowId));
	((D2_CONTROL_TL*) d2_GuiElementTable)[content_window_or_control_id].width = description_width;
	d2_SetElementFont(content_window_or_control_id, 0x54);
	d2_MouseInputTables.d2_DialogButtonAction = 1;
	*(int*) ((char*) &((s_1015f4c*) ((char*) d2_FramePool.d2_Windows + 0xc))[d2_CurrentWindowId] + 0x248) += 8;
	do {
		if (((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)))) {
			(d2_DialogCloseRequested) = 1;
		}
		if ((d2_MouseInputTables.d2_DialogButtonAction != -1) && ((d2_CurrentElementId) == close_button_id)) {
			(d2_DialogCloseRequested) = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowPokerHandsDialog, 0x777c7));
	d2_DestroyForm(dialog_id);
}

#endif
