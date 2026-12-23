#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"

#include <stdio.h>
#include <string.h>

typedef struct {
	int win;
	int items[6];
} CARD_ROW_WIN;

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

extern CARD_GAME d2_CardGameState;
extern CARD_ROW_WIN d2_CardGameRowWindows[];
extern int d2_CardGameFormId;
extern int d2_CardGameButtonIds[];
extern int d2_CardGameBetGaugeId;
#if defined(REBREW_GOLD)
extern char* txt_TextEntries[];
extern unsigned short gm_GameTimeHour;
#endif
extern unsigned char g_14cf701;
extern unsigned char g_14cf71e;

#define CONTROL(i) (((D2_GUI_CONTROL*) d2_Controls)[d2_CardGameRowWindows[0].items[i]])

ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
int gm_CalcPersonWealth(unsigned short);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(int, unsigned char);
float gm_RandomFloat01(void);
int gm_RandomMod(unsigned short);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void io_FormatTextBuffer(char*, int, ...);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int d2_OpenPokerDialog(void);
int gm_InitCardGame(char*, void*);
unsigned short gm_StepCardGameRound(void);
void d2_SetElementEnabled(int, int);
int d2_ShowModalMessageBox(char*, int);
void d2_SetFormVisibility(int, int);
int d2_ShowPokerHandsDialog(void);
void d2_LayoutCardGameRow(int, int, int*);
int d2_SetForm(int, int);
int d2_GetControlValue(int);

#if defined(REBREW_GOLD)
void d2_CloseExpelWorkersWindow(void);
int gm_ReplacePlayerCardSlot(int a1);
#define d2_DestroyCardGameForm d2_CloseExpelWorkersWindow
#define gm_ReplaceActivePlayerCardSlot gm_ReplacePlayerCardSlot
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
	spieler_eintrag = gm_GetEntityTableEntry(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c);
	if (!spieler_eintrag) {
		return 0;
	}
	geld = gm_AmountToUnits(gm_CalcPersonWealth(gm_LocalPlayerSlot), gm_ActiveTownIndex);
	if (gm_RandomFloat01() < spieler_eintrag->f_60 && gm_GameTimeHour > 11 && geld >= 10000) {
		spieler_eintrag->f_60 = spieler_eintrag->f_60 * 0.66f - 0.1f;
		g_14cf71e = 0;
		if (!d2_OpenPokerDialog()) {
			return 0;
		}
		if (!gm_InitCardGame(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c, &d2_CardGameState)) {
			d2_DestroyCardGameForm();
			return 0;
		}
		flags = gm_StepCardGameRound();
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
			}
			d2_SetElementEnabled(d2_CardGameButtonIds[0], flags & 1);
			d2_SetElementEnabled(d2_CardGameButtonIds[1], flags & 8);
			d2_SetElementEnabled(d2_CardGameButtonIds[3], flags & 0x10);
			d2_UpdateCardGameBetGauge((flags & 1) && (flags & 0x20));
			if (d2_DialogButtonAction != -1) {
				if (d2_CardGameButtonIds[1] == d2_CurrentElementId) {
					io_FormatTextBuffer(hinweis, 0x4263);
					if (d2_ShowModalMessageBox(hinweis, 0x101)) {
						d2_DialogCloseRequested = 1;
					}
				}
				if (d2_CardGameButtonIds[4] == d2_CurrentElementId) {
					d2_SetFormVisibility(d2_CardGameFormId, 0);
					d2_ShowPokerHandsDialog();
					d2_SetFormVisibility(d2_CardGameFormId, 1);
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
				d2_SetForm(d2_CardGameFormId, 4);
				if (!d2_CardGameState.active) {
					strcpy(text_buf, txt_TextEntries[0x4250]);
					io_AppendText(text_buf);
					if (d2_DialogButtonAction != -1 && d2_CardGameButtonIds[0] == d2_CurrentElementId) {
						d2_CardGameState.bet =
							gm_ConvertUnitsToAmount(d2_GetControlValue(d2_CardGameBetGaugeId), gm_ActiveTownIndex);
						flags = gm_StepCardGameRound();
					}
				}
				else {
					sprintf(
						text_buf,
						txt_TextEntries[0x424f],
						d2_CardGameState.players[d2_CardGameState.active].info + 0x30,
						d2_CardGameState.players[d2_CardGameState.active].info + 0x40
					);
					io_AppendText(text_buf);
					io_FormatTextBuffer(text_buf, 0x4251, d2_CardGameState.ante);
					io_AppendText(text_buf);
					if (d2_DialogButtonAction != -1 && d2_CardGameButtonIds[3] == d2_CurrentElementId) {
						flags = gm_StepCardGameRound();
					}
				}
				break;
			case 2:
				d2_SetForm(d2_CardGameFormId, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4256);
				io_AppendText(text_buf);
				if (d2_CardGameState.active) {
					io_FormatTextBuffer(text_buf, 0x425a, d2_CardGameState.bet);
					io_AppendText(text_buf);
				}
				else {
					io_AppendText(txt_TextEntries[0x4259]);
				}
				d2_LayoutCardGameRow(1, 3, d2_CardGameState.players[1].cards);
				d2_LayoutCardGameRow(2, 3, d2_CardGameState.players[2].cards);
				d2_LayoutCardGameRow(0, 3, d2_CardGameState.players[0].cards);
				flags = gm_StepCardGameRound();
				break;
			case 3:
				if (d2_DialogButtonAction != -1) {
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
				d2_SetForm(d2_CardGameFormId, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4257);
				io_AppendText(text_buf);
				if (d2_CardGameState.active) {
					io_FormatTextBuffer(text_buf, 0x425a, d2_CardGameState.bet);
					io_AppendText(text_buf);
				}
				else {
					io_AppendText(txt_TextEntries[0x4259]);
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
				if (d2_DialogButtonAction != -1) {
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
				d2_SetForm(d2_CardGameFormId, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_AppendText(txt_TextEntries[0x425b]);
				CONTROL(0).value_060 = 0;
				CONTROL(1).value_060 = 0;
				CONTROL(2).value_060 = 1;
				CONTROL(3).value_060 = 1;
				CONTROL(0).value_05c = 1;
				CONTROL(0).flags_1d0 = 3;
				CONTROL(1).value_05c = 1;
				CONTROL(1).flags_1d0 = 3;
				if (d2_DialogButtonAction != -1) {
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
				d2_SetForm(d2_CardGameFormId, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				if (d2_CardGameState.players[1].fixed != -1) {
					sprintf(
						text_buf,
						txt_TextEntries[0x425c],
						d2_CardGameState.players[1].info + 0x30,
						d2_CardGameState.players[1].info + 0x40
					);
					io_AppendText(text_buf);
				}
				else {
					sprintf(
						text_buf,
						txt_TextEntries[0x425d],
						d2_CardGameState.players[1].info + 0x30,
						d2_CardGameState.players[1].info + 0x40
					);
					io_AppendText(text_buf);
				}
				if (d2_CardGameState.players[2].fixed != -1) {
					sprintf(
						text_buf,
						txt_TextEntries[0x425c],
						d2_CardGameState.players[2].info + 0x30,
						d2_CardGameState.players[2].info + 0x40
					);
					io_AppendText(text_buf);
				}
				else {
					sprintf(
						text_buf,
						txt_TextEntries[0x425d],
						d2_CardGameState.players[2].info + 0x30,
						d2_CardGameState.players[2].info + 0x40
					);
					io_AppendText(text_buf);
				}
				if (d2_DialogButtonAction != -1 && d2_CardGameButtonIds[3] == d2_CurrentElementId) {
					flags = gm_StepCardGameRound();
				}
				break;
			case 8:
				d2_SetForm(d2_CardGameFormId, 4);
				io_FormatTextBuffer(text_buf, 0x4252, d2_CardGameState.pot);
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4258);
				io_AppendText(text_buf);
				if (d2_CardGameState.active) {
					io_FormatTextBuffer(text_buf, 0x425a, d2_CardGameState.bet);
					io_AppendText(text_buf);
				}
				else {
					io_AppendText(txt_TextEntries[0x4259]);
				}
				d2_LayoutCardGameRow(1, 5, d2_CardGameState.players[1].cards);
				d2_LayoutCardGameRow(2, 5, d2_CardGameState.players[2].cards);
				d2_LayoutCardGameRow(0, 5, d2_CardGameState.players[0].cards);
				flags = gm_StepCardGameRound();
				break;
			case 9:
				if (d2_DialogButtonAction != -1) {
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
				d2_SetForm(d2_CardGameFormId, 4);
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
				if (d2_DialogButtonAction != -1 && d2_CardGameButtonIds[3] == d2_CurrentElementId) {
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
	d2_CenterDialogWindows(d2_CardGameFormId);
	io_FormatTextBuffer(text_buf, 0x4239, 0x4238);
	io_AppendText(text_buf);
	while (main_RunFrameLoop((void*) d2_RunCardGameDialog, 0x777c7)) {
		if (io_RightButtonReleased || g_14cf701) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(dialog_id);
	return 0;
}
