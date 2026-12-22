#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#if defined(REBREW_GOLDDETL)
#define CARDGAME_CHANCE_SCALE (((int) &flt_0_66))
#define CARDGAME_SELECTED_ACTION (((int) &d2_CurrentElementId))
#define CARDGAME_CONTROLS (((int) &d2_CardGameFormId))
#define CARDGAME_FORM (0x6570fc)
#define CARDGAME_ROUND (0x71f6c0)
#define CARDGAME_TIME (0x79cca4)
#define CARDGAME_CONTROL_TABLE (((int) &d2_Controls))
#define CARDGAME_TEXT (0x145abbc)
#define CARDGAME_ESCAPE_KEY_DOWN (0x1474601)
#define CARDGAME_A_KEY_DOWN (0x147461e)
#else
#define CARDGAME_CHANCE_SCALE (((int) &flt_0_66))
#define CARDGAME_SELECTED_ACTION (((int) &d2_CurrentElementId))
#define CARDGAME_CONTROLS (((int) &d2_CardGameFormId))
#define CARDGAME_FORM (((int) "Misc\\Messagebox"))
#define CARDGAME_ROUND (0x7765a0)
#define CARDGAME_TIME (0x7f4c04)
#define CARDGAME_CONTROL_TABLE (((int) &d2_Controls))
#define CARDGAME_TEXT (0x14b5c5c)
#define CARDGAME_ESCAPE_KEY_DOWN (0x14cf701)
#define CARDGAME_A_KEY_DOWN (0x14cf71e)
#endif

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <stdio.h>
#include <string.h>
extern float flt_0_66;
extern int d2_CardGameFormId;
#define D(a) (*(int*) (a))
#define B(a) (*(unsigned char*) (a))
#define W(a) (*(unsigned short*) (a))
#define F(a) (*(float*) (a))
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
int gm_CalcPersonWealth(unsigned short);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(int, int);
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
void d2_LayoutCardGameRow(int, int, void*);
int d2_SetForm(int, int);
int d2_GetControlValue(int);

/* ADDRESS: GOLDTL 0x005e6e00 */
/* ADDRESS: GOLD 0x005da180 */
/* ADDRESS: GOLDDE 0x005da030 */
/* ADDRESS: GOLDDETL 0x005c80b0 */
int d2_RunCardGameDialog(void)
{
	char text_buf[256], hinweis[256];
	ENTITY_TABLE_ENTRY* spieler_eintrag;
	int geld, dialog_id, vorherige, auswahl, steuerung;
	unsigned short flags;

	vorherige = -1;
	spieler_eintrag = gm_GetEntityTableEntry(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c);
	if (!spieler_eintrag) {
		return 0;
	}
	geld = gm_AmountToUnits(gm_CalcPersonWealth(gm_LocalPlayerSlot), gm_ActiveTownIndex);
	if (gm_RandomFloat01() < spieler_eintrag->f_60 && W(CARDGAME_TIME) > 11 && geld >= 10000) {
		spieler_eintrag->f_60 = spieler_eintrag->f_60 * F(CARDGAME_CHANCE_SCALE) - flt_0_1;
		B(CARDGAME_A_KEY_DOWN) = 0;
		if (!d2_OpenPokerDialog()) {
			return 0;
		}
		if (!gm_InitCardGame(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c, (void*) CARDGAME_ROUND)) {
			d2_DestroyCardGameForm();
			return 0;
		}
		flags = gm_StepCardGameRound();
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased) {
				d2_DialogCloseRequested = 1;
			}
			d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0x4)), flags & 1);
			d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0x8)), flags & 8);
			d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0x10)), flags & 0x10);
			d2_UpdateCardGameBetGauge((flags & 1) && (flags & 0x20));
			if (d2_DialogButtonAction != -1) {
				if (D((CARDGAME_CONTROLS + 0x8)) == D(CARDGAME_SELECTED_ACTION)) {
					io_FormatTextBuffer(hinweis, 0x4263);
					if (d2_ShowModalMessageBox(hinweis, 0x101)) {
						d2_DialogCloseRequested = 1;
					}
				}
				if (D((CARDGAME_CONTROLS + 0x14)) == D(CARDGAME_SELECTED_ACTION)) {
					d2_SetFormVisibility(D(CARDGAME_CONTROLS), 0);
					d2_ShowPokerHandsDialog();
					d2_SetFormVisibility(D(CARDGAME_CONTROLS), 1);
				}
			}
			auswahl = D(CARDGAME_SELECTED_ACTION);
			switch (D(CARDGAME_ROUND)) {
			case 1:
				if (vorherige != 1) {
					vorherige = 1;
					d2_LayoutCardGameRow(1, 0, 0);
					d2_LayoutCardGameRow(2, 0, 0);
					d2_LayoutCardGameRow(0, 0, 0);
				}
				d2_SetForm(D(CARDGAME_CONTROLS), 4);
				auswahl = D((CARDGAME_ROUND + 0xb0));
				if (!auswahl) {
					strcpy(text_buf, (char*) D((CARDGAME_TEXT + 0x4)));
					io_AppendText(text_buf);
					if (d2_DialogButtonAction != -1 && D((CARDGAME_CONTROLS + 0x4)) == D(CARDGAME_SELECTED_ACTION)) {
						D((CARDGAME_ROUND + 0xac)) = ((int (*)(int, unsigned char)) gm_ConvertUnitsToAmount)(
							d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18))),
							gm_ActiveTownIndex
						);
						flags = gm_StepCardGameRound();
					}
				}
				else {
					auswahl = ((int*) (CARDGAME_ROUND + 4))[auswahl * 13];
					sprintf(text_buf, (char*) D(CARDGAME_TEXT), auswahl + 0x30, auswahl + 0x40);
					io_AppendText(text_buf);
					io_FormatTextBuffer(text_buf, 0x4251, D((CARDGAME_ROUND + 0xa4)));
					io_AppendText(text_buf);
					if (d2_DialogButtonAction != -1 && D((CARDGAME_CONTROLS + 0x10)) == D(CARDGAME_SELECTED_ACTION)) {
						flags = gm_StepCardGameRound();
					}
				}
				break;
			case 2:
				d2_SetForm(D(CARDGAME_CONTROLS), 4);
				io_FormatTextBuffer(text_buf, 0x4252, D((CARDGAME_ROUND + 0xa0)));
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4256);
				io_AppendText(text_buf);
				if (D((CARDGAME_ROUND + 0xb0))) {
					io_FormatTextBuffer(text_buf, 0x425a, D((CARDGAME_ROUND + 0xac)));
					io_AppendText(text_buf);
				}
				else {
					io_AppendText((char*) D((CARDGAME_TEXT + 0x28)));
				}
				d2_LayoutCardGameRow(1, 3, (void*) (CARDGAME_ROUND + 0x40));
				d2_LayoutCardGameRow(2, 3, (void*) (CARDGAME_ROUND + 0x74));
				d2_LayoutCardGameRow(0, 3, (void*) (CARDGAME_ROUND + 0xc));
				flags = gm_StepCardGameRound();
				break;
			case 3:
				if (d2_DialogButtonAction != -1) {
					if (D((CARDGAME_CONTROLS + 0x4)) == auswahl) {
						if (!D((CARDGAME_ROUND + 0xb0))) {
							D((CARDGAME_ROUND + 0xac)) = ((int (*)(int, unsigned char)) gm_ConvertUnitsToAmount)(
								d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18))),
								gm_ActiveTownIndex
							);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, (void*) (CARDGAME_ROUND + 0xc));
						d2_LayoutCardGameRow(1, 4, (void*) (CARDGAME_ROUND + 0x40));
						d2_LayoutCardGameRow(2, 4, (void*) (CARDGAME_ROUND + 0x74));
					}
					else if (D((CARDGAME_CONTROLS + 0x8)) == auswahl) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 4:
				d2_SetForm(D(CARDGAME_CONTROLS), 4);
				io_FormatTextBuffer(text_buf, 0x4252, D((CARDGAME_ROUND + 0xa0)));
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4257);
				io_AppendText(text_buf);
				if (D((CARDGAME_ROUND + 0xb0))) {
					io_FormatTextBuffer(text_buf, 0x425a, D((CARDGAME_ROUND + 0xac)));
					io_AppendText(text_buf);
				}
				else {
					io_AppendText((char*) D((CARDGAME_TEXT + 0x28)));
				}
				if (vorherige != 4) {
					vorherige = 4;
					d2_LayoutCardGameRow(1, 4, (void*) (CARDGAME_ROUND + 0x40));
					d2_LayoutCardGameRow(2, 4, (void*) (CARDGAME_ROUND + 0x74));
					d2_LayoutCardGameRow(0, 4, (void*) (CARDGAME_ROUND + 0xc));
				}
				flags = gm_StepCardGameRound();
				break;
			case 5:
				if (d2_DialogButtonAction != -1) {
					if (D((CARDGAME_CONTROLS + 0x4)) == auswahl) {
						if (!D((CARDGAME_ROUND + 0xb0))) {
							D((CARDGAME_ROUND + 0xac)) = ((int (*)(int, unsigned char)) gm_ConvertUnitsToAmount)(
								d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18))),
								gm_ActiveTownIndex
							);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, (void*) (CARDGAME_ROUND + 0xc));
						d2_LayoutCardGameRow(1, 4, (void*) (CARDGAME_ROUND + 0x40));
						d2_LayoutCardGameRow(2, 4, (void*) (CARDGAME_ROUND + 0x74));
					}
					else if (D((CARDGAME_CONTROLS + 0x8)) == auswahl) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 6:
				d2_SetForm(D(CARDGAME_CONTROLS), 4);
				io_FormatTextBuffer(text_buf, 0x4252, D((CARDGAME_ROUND + 0xa0)));
				io_AppendText(text_buf);
				io_AppendText((char*) D((CARDGAME_TEXT + 0x30)));
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 0;
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 0;
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x28)) * 0x2f4) = 1;
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x2c)) * 0x2f4) = 1;
				D(D(CARDGAME_CONTROL_TABLE) + 0x5c + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 1;
				D(D(CARDGAME_CONTROL_TABLE) + 0x1d0 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 3;
				D(D(CARDGAME_CONTROL_TABLE) + 0x5c + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 1;
				D(D(CARDGAME_CONTROL_TABLE) + 0x1d0 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 3;
				if (d2_DialogButtonAction != -1) {
					if (auswahl == D((CARDGAME_CONTROLS + 0x20))) {
						steuerung = D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4;
						D(steuerung) = !D(steuerung);
						D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 0;
						steuerung = D((CARDGAME_CONTROLS + 0x20));
						goto set_btn;
					}
					else if (D((CARDGAME_CONTROLS + 0x24)) == auswahl) {
						steuerung = D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4;
						D(steuerung) = !D(steuerung);
						D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 0;
						steuerung = D((CARDGAME_CONTROLS + 0x24));
					set_btn:
						if (D(D(CARDGAME_CONTROL_TABLE) + 0x38 + steuerung * 0x2f4) != 0) {
							d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 1);
						}
						else {
							d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 0);
						}
					}
					else if (D((CARDGAME_CONTROLS + 0xc)) == auswahl) {
						d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 0);
						if (D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4)) {
							gm_ReplaceActivePlayerCardSlot(0);
						}
						else if (D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4)) {
							gm_ReplaceActivePlayerCardSlot(1);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, (void*) (CARDGAME_ROUND + 0xc));
						d2_LayoutCardGameRow(1, 4, (void*) (CARDGAME_ROUND + 0x40));
						d2_LayoutCardGameRow(2, 4, (void*) (CARDGAME_ROUND + 0x74));
					}
					else if (D((CARDGAME_CONTROLS + 0x10)) == auswahl) {
						d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 0);
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 4, (void*) (CARDGAME_ROUND + 0xc));
						d2_LayoutCardGameRow(1, 4, (void*) (CARDGAME_ROUND + 0x40));
						d2_LayoutCardGameRow(2, 4, (void*) (CARDGAME_ROUND + 0x74));
					}
					else if (auswahl == D((CARDGAME_CONTROLS + 0x8))) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 7:
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 1;
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 1;
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x28)) * 0x2f4) = 0;
				D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x2c)) * 0x2f4) = 0;
				D(D(CARDGAME_CONTROL_TABLE) + 0x5c + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 0;
				D(D(CARDGAME_CONTROL_TABLE) + 0x1d0 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 0;
				D(D(CARDGAME_CONTROL_TABLE) + 0x5c + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 0;
				D(D(CARDGAME_CONTROL_TABLE) + 0x1d0 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 0;
				d2_SetForm(D(CARDGAME_CONTROLS), 4);
				io_FormatTextBuffer(text_buf, 0x4252, D((CARDGAME_ROUND + 0xa0)));
				io_AppendText(text_buf);
				if (D((CARDGAME_ROUND + 0x5c)) != -1) {
					auswahl = D((CARDGAME_ROUND + 0x38));
					sprintf(text_buf, (char*) D((CARDGAME_TEXT + 0x34)), auswahl + 0x30, auswahl + 0x40);
					io_AppendText(text_buf);
				}
				else {
					auswahl = D((CARDGAME_ROUND + 0x38));
					sprintf(text_buf, (char*) D((CARDGAME_TEXT + 0x38)), auswahl + 0x30, auswahl + 0x40);
					io_AppendText(text_buf);
				}
				if (D((CARDGAME_ROUND + 0x90)) != -1) {
					auswahl = D((CARDGAME_ROUND + 0x6c));
					sprintf(text_buf, (char*) D((CARDGAME_TEXT + 0x34)), auswahl + 0x30, auswahl + 0x40);
					io_AppendText(text_buf);
				}
				else {
					auswahl = D((CARDGAME_ROUND + 0x6c));
					sprintf(text_buf, (char*) D((CARDGAME_TEXT + 0x38)), auswahl + 0x30, auswahl + 0x40);
					io_AppendText(text_buf);
				}
				if (d2_DialogButtonAction != -1 && D(CARDGAME_SELECTED_ACTION) == D((CARDGAME_CONTROLS + 0x10))) {
					flags = gm_StepCardGameRound();
				}
				break;
			case 8:
				d2_SetForm(D(CARDGAME_CONTROLS), 4);
				io_FormatTextBuffer(text_buf, 0x4252, D((CARDGAME_ROUND + 0xa0)));
				io_AppendText(text_buf);
				io_FormatTextBuffer(text_buf, (unsigned short) gm_RandomMod(3) + 0x4253, 0x4258);
				io_AppendText(text_buf);
				if (D((CARDGAME_ROUND + 0xb0))) {
					io_FormatTextBuffer(text_buf, 0x425a, D((CARDGAME_ROUND + 0xac)));
					io_AppendText(text_buf);
				}
				else {
					io_AppendText((char*) D((CARDGAME_TEXT + 0x28)));
				}
				d2_LayoutCardGameRow(1, 5, (void*) (CARDGAME_ROUND + 0x40));
				d2_LayoutCardGameRow(2, 5, (void*) (CARDGAME_ROUND + 0x74));
				d2_LayoutCardGameRow(0, 5, (void*) (CARDGAME_ROUND + 0xc));
				flags = gm_StepCardGameRound();
				break;
			case 9:
				if (d2_DialogButtonAction != -1) {
					if (D((CARDGAME_CONTROLS + 0x4)) == auswahl) {
						if (!D((CARDGAME_ROUND + 0xb0))) {
							D((CARDGAME_ROUND + 0xac)) = ((int (*)(int, unsigned char)) gm_ConvertUnitsToAmount)(
								d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18))),
								gm_ActiveTownIndex
							);
						}
						flags = gm_StepCardGameRound();
						d2_LayoutCardGameRow(0, 5, (void*) (CARDGAME_ROUND + 0xc));
						d2_LayoutCardGameRow(1, 5, (void*) (CARDGAME_ROUND + 0x40));
						d2_LayoutCardGameRow(2, 5, (void*) (CARDGAME_ROUND + 0x74));
					}
					else if (D((CARDGAME_CONTROLS + 0x8)) == auswahl) {
						d2_DialogCloseRequested = 1;
					}
				}
				break;
			case 10:
				gm_StepCardGameRound();
				d2_LayoutCardGameRow(0, 5, (void*) (CARDGAME_ROUND + 0xc));
				d2_LayoutCardGameRow(1, 5, (void*) (CARDGAME_ROUND + 0x40));
				d2_LayoutCardGameRow(2, 5, (void*) (CARDGAME_ROUND + 0x74));
				d2_SetForm(D(CARDGAME_CONTROLS), 4);
				auswahl = D((CARDGAME_ROUND + 0xb8));
				if (!W((CARDGAME_ROUND + 0xb8))) {
					io_FormatTextBuffer(
						text_buf,
						0x4265,
						D((CARDGAME_ROUND + 0xbc)) + 0x4266,
						D((CARDGAME_ROUND + 0xa0))
					);
				}
				else {
					auswahl = ((int*) (CARDGAME_ROUND + 4))[(auswahl & 0xffff) * 13];
					io_FormatTextBuffer(
						text_buf,
						0x4264,
						auswahl + 0x30,
						auswahl + 0x40,
						D((CARDGAME_ROUND + 0xbc)) + 0x4266,
						D((CARDGAME_ROUND + 0xa0))
					);
				}
				io_AppendText(text_buf);
				break;
			case 11:
				if (d2_DialogButtonAction != -1 && D((CARDGAME_CONTROLS + 0x10)) == D(CARDGAME_SELECTED_ACTION)) {
					d2_DialogCloseRequested = 1;
				}
				break;
			}
		} while (main_RunFrameLoop((void*) d2_RunCardGameDialog, 0x777c7));
		d2_DestroyCardGameForm();
		return 1;
	}
	dialog_id = d2_LoadForm(0, 0, (char*) CARDGAME_FORM);
	if (!dialog_id) {
		return 0;
	}
	d2_CenterDialogWindows(D(CARDGAME_CONTROLS));
	io_FormatTextBuffer(text_buf, 0x4239, 0x4238);
	io_AppendText(text_buf);
	while (main_RunFrameLoop((void*) d2_RunCardGameDialog, 0x777c7)) {
		if (io_RightButtonReleased || B(CARDGAME_ESCAPE_KEY_DOWN)) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(dialog_id);
	return 0;
}
