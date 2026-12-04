#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#if defined(REBREW_GOLDDE)
#define CARDGAME_CHANCE_SCALE (0x617068)
#define CARDGAME_SELECTED_ACTION (0x627b78)
#define CARDGAME_CONTROLS (0x657070)
#define CARDGAME_FORM (0x6570fc)
#define CARDGAME_ROUND (0x71f6c0)
#define CARDGAME_TIME (0x79cca4)
#define CARDGAME_CONTROL_TABLE (0xfbb300)
#define CARDGAME_TEXT (0x145abbc)
#define CARDGAME_CLOSE_INPUT (0x1474601)
#define CARDGAME_RESET_INPUT (0x147461e)
#else
#define CARDGAME_CHANCE_SCALE (0x664178)
#define CARDGAME_SELECTED_ACTION (0x67d370)
#define CARDGAME_CONTROLS (0x6ad568)
#define CARDGAME_FORM (0x6ad5f4)
#define CARDGAME_ROUND (0x7765a0)
#define CARDGAME_TIME (0x7f4c04)
#define CARDGAME_CONTROL_TABLE (0x1015ea0)
#define CARDGAME_TEXT (0x14b5c5c)
#define CARDGAME_CLOSE_INPUT (0x14cf701)
#define CARDGAME_RESET_INPUT (0x14cf71e)
#endif

#include <stdio.h>
#include <string.h>
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#define D(a) (*(int *)(a))
#define B(a) (*(unsigned char *)(a))
#define W(a) (*(unsigned short *)(a))
#define F(a) (*(float *)(a))
ENTITY_TABLE_ENTRY*__cdecl gm_GetEntityTableEntry(char *);
int __cdecl gm_CalcPersonWealth(unsigned short);
int __cdecl gm_AmountToUnits(int, unsigned char);
int __cdecl gm_ConvertUnitsToAmount(int, int);
float __cdecl gm_RandomFloat01(void);
int __cdecl gm_RandomMod(unsigned short);
int __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl io_FormatTextBuffer(char *, int, ...);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void *, int);
void __cdecl d2_DestroyForm(int);
int __cdecl d2_OpenPokerDialog(void);
int __cdecl gm_InitCardGame(char *, void *);
void __cdecl d2_DestroyCardGameForm(void);
unsigned short __cdecl gm_StepCardGameRound(void);
void __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_UpdateCardGameBetGauge(int);
int __cdecl d2_ShowModalMessageBox(char *, int);
void __cdecl d2_SetFormVisibility(int, int);
int __cdecl d2_ShowPokerHandsDialog(void);
void __cdecl d2_LayoutCardGameRow(int, int, void *);
int __cdecl d2_SetForm(int, int);
int __cdecl d2_GetControlValue(int);
int __cdecl gm_ReplaceActivePlayerCardSlot(int);

/* ADDRESS: GOLDTL 0x005e6e00 */
/* ADDRESS: GOLDDE 0x005c80b0 */
int __cdecl d2_RunCardGameDialog(void)
{
    char text[256], prompt[256];
    ENTITY_TABLE_ENTRY* entry;
    int money, dialog, previous, choice, control;
    unsigned short flags;

    previous = -1;
    entry = gm_GetEntityTableEntry(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c);
    if (!entry) return 0;
    money = gm_AmountToUnits(gm_CalcPersonWealth(gm_LocalPlayerSlot), gm_ActiveTownIndex);
    if (gm_RandomFloat01() < entry->f_60 && W(CARDGAME_TIME) > 11 && money >= 10000) {
    entry->f_60 = entry->f_60 * F(CARDGAME_CHANCE_SCALE) - g_662a3c;
    B(CARDGAME_RESET_INPUT) = 0;
    if (!d2_OpenPokerDialog()) return 0;
    if (!gm_InitCardGame(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c, (void *)CARDGAME_ROUND)) {
        d2_DestroyCardGameForm();
        return 0;
    }
    flags = gm_StepCardGameRound();
    d2_DialogButtonAction = -1;
    do {
        if (io_RightButtonReleased) d2_DialogCloseRequested = 1;
        d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0x4)), flags & 1);
        d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0x8)), flags & 8);
        d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0x10)), flags & 0x10);
        d2_UpdateCardGameBetGauge((flags & 1) && (flags & 0x20));
        if (d2_DialogButtonAction != -1) {
            if (D((CARDGAME_CONTROLS + 0x8)) == D(CARDGAME_SELECTED_ACTION)) {
                io_FormatTextBuffer(prompt, 0x4263);
                if (d2_ShowModalMessageBox(prompt, 0x101)) d2_DialogCloseRequested = 1;
            }
            if (D((CARDGAME_CONTROLS + 0x14)) == D(CARDGAME_SELECTED_ACTION)) {
                d2_SetFormVisibility(D(CARDGAME_CONTROLS), 0);
                d2_ShowPokerHandsDialog();
                d2_SetFormVisibility(D(CARDGAME_CONTROLS), 1);
            }
        }
        switch (D(CARDGAME_ROUND)) {
        case 1:
            if (previous != 1) {
                previous = 1;
                d2_LayoutCardGameRow(1, 0, 0); d2_LayoutCardGameRow(2, 0, 0); d2_LayoutCardGameRow(0, 0, 0);
            }
            d2_SetForm(D(CARDGAME_CONTROLS), 4);
            if (!D((CARDGAME_ROUND + 0xb0))) {
                strcpy(text, (char *)D((CARDGAME_TEXT + 0x4))); io_AppendText(text);
                if (d2_DialogButtonAction != -1 && D((CARDGAME_CONTROLS + 0x4)) == D(CARDGAME_SELECTED_ACTION)) {
                    choice = d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18)));
                    D((CARDGAME_ROUND + 0xac)) = gm_ConvertUnitsToAmount(choice, gm_ActiveTownIndex);
                    flags = gm_StepCardGameRound();
                }
            } else {
                choice = *(int *)((char *)(CARDGAME_ROUND + 0x4) + D((CARDGAME_ROUND + 0xb0)) * 0x34);
                sprintf(text, (char *)D(CARDGAME_TEXT), choice + 0x30, choice + 0x40);
                io_AppendText(text);
                io_FormatTextBuffer(text, 0x4251, D((CARDGAME_ROUND + 0xa4))); io_AppendText(text);
                if (d2_DialogButtonAction != -1 && D((CARDGAME_CONTROLS + 0x10)) == D(CARDGAME_SELECTED_ACTION)) flags = gm_StepCardGameRound();
            }
            break;
        case 2:
            d2_SetForm(D(CARDGAME_CONTROLS), 4);
            io_FormatTextBuffer(text, 0x4252, D((CARDGAME_ROUND + 0xa0))); io_AppendText(text);
            io_FormatTextBuffer(text, (unsigned short)gm_RandomMod(3) + 0x4253, 0x4256); io_AppendText(text);
            if (D((CARDGAME_ROUND + 0xb0))) {
                io_FormatTextBuffer(text, 0x425a, D((CARDGAME_ROUND + 0xac))); io_AppendText(text);
            } else io_AppendText((char *)D((CARDGAME_TEXT + 0x28)));
            d2_LayoutCardGameRow(1, 3, (void *)(CARDGAME_ROUND + 0x40));
            d2_LayoutCardGameRow(2, 3, (void *)(CARDGAME_ROUND + 0x74));
            d2_LayoutCardGameRow(0, 3, (void *)(CARDGAME_ROUND + 0xc));
            flags = gm_StepCardGameRound();
            break;
        case 3:
            if (d2_DialogButtonAction != -1) {
                if (D((CARDGAME_CONTROLS + 0x4)) == D(CARDGAME_SELECTED_ACTION)) {
                    if (!D((CARDGAME_ROUND + 0xb0))) {
                        choice = d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18)));
                        D((CARDGAME_ROUND + 0xac)) = gm_ConvertUnitsToAmount(choice, gm_ActiveTownIndex);
                    }
                    flags = gm_StepCardGameRound();
                    d2_LayoutCardGameRow(0, 4, (void *)(CARDGAME_ROUND + 0xc));
                    d2_LayoutCardGameRow(1, 4, (void *)(CARDGAME_ROUND + 0x40));
                    d2_LayoutCardGameRow(2, 4, (void *)(CARDGAME_ROUND + 0x74));
                } else if (D((CARDGAME_CONTROLS + 0x8)) == D(CARDGAME_SELECTED_ACTION)) d2_DialogCloseRequested = 1;
            }
            break;
        case 4:
            d2_SetForm(D(CARDGAME_CONTROLS), 4);
            io_FormatTextBuffer(text, 0x4252, D((CARDGAME_ROUND + 0xa0))); io_AppendText(text);
            io_FormatTextBuffer(text, (unsigned short)gm_RandomMod(3) + 0x4253, 0x4257); io_AppendText(text);
            if (D((CARDGAME_ROUND + 0xb0))) {
                io_FormatTextBuffer(text, 0x425a, D((CARDGAME_ROUND + 0xac))); io_AppendText(text);
            } else io_AppendText((char *)D((CARDGAME_TEXT + 0x28)));
            if (previous != 4) {
                previous = 4;
                d2_LayoutCardGameRow(1, 4, (void *)(CARDGAME_ROUND + 0x40));
                d2_LayoutCardGameRow(2, 4, (void *)(CARDGAME_ROUND + 0x74));
                d2_LayoutCardGameRow(0, 4, (void *)(CARDGAME_ROUND + 0xc));
            }
            flags = gm_StepCardGameRound();
            break;
        case 5:
            if (d2_DialogButtonAction != -1) {
                if (D((CARDGAME_CONTROLS + 0x4)) == D(CARDGAME_SELECTED_ACTION)) {
                    if (!D((CARDGAME_ROUND + 0xb0))) {
                        choice = d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18)));
                        D((CARDGAME_ROUND + 0xac)) = gm_ConvertUnitsToAmount(choice, gm_ActiveTownIndex);
                    }
                    flags = gm_StepCardGameRound();
                    d2_LayoutCardGameRow(0, 4, (void *)(CARDGAME_ROUND + 0xc));
                    d2_LayoutCardGameRow(1, 4, (void *)(CARDGAME_ROUND + 0x40));
                    d2_LayoutCardGameRow(2, 4, (void *)(CARDGAME_ROUND + 0x74));
                } else if (D((CARDGAME_CONTROLS + 0x8)) == D(CARDGAME_SELECTED_ACTION)) d2_DialogCloseRequested = 1;
            }
            break;
        case 6:
            d2_SetForm(D(CARDGAME_CONTROLS), 4);
            io_FormatTextBuffer(text, 0x4252, D((CARDGAME_ROUND + 0xa0))); io_AppendText(text);
            io_AppendText((char *)D((CARDGAME_TEXT + 0x30)));
            D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 0;
            D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 0;
            D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x28)) * 0x2f4) = 1;
            D(D(CARDGAME_CONTROL_TABLE) + 0x60 + D((CARDGAME_CONTROLS + 0x2c)) * 0x2f4) = 1;
            D(D(CARDGAME_CONTROL_TABLE) + 0x5c + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 1;
            D(D(CARDGAME_CONTROL_TABLE) + 0x1d0 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 3;
            D(D(CARDGAME_CONTROL_TABLE) + 0x5c + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 1;
            D(D(CARDGAME_CONTROL_TABLE) + 0x1d0 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 3;
            if (d2_DialogButtonAction != -1) {
                int clk = D(CARDGAME_SELECTED_ACTION);
                if (D((CARDGAME_CONTROLS + 0x20)) == clk) {
                    control = D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4;
                    D(control) = !D(control);
                    D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4) = 0;
                    control = D((CARDGAME_CONTROLS + 0x20));
                    goto set_btn;
                } else if (D((CARDGAME_CONTROLS + 0x24)) == clk) {
                    control = D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4;
                    D(control) = !D(control);
                    D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4) = 0;
                    control = D((CARDGAME_CONTROLS + 0x24));
                set_btn:
                    if (D(D(CARDGAME_CONTROL_TABLE) + 0x38 + control * 0x2f4) != 0) d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 1);
                    else d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 0);
                } else if (D((CARDGAME_CONTROLS + 0xc)) == clk) {
                    d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 0);
                    if (D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x20)) * 0x2f4)) gm_ReplaceActivePlayerCardSlot(0);
                    else if (D(D(CARDGAME_CONTROL_TABLE) + 0x38 + D((CARDGAME_CONTROLS + 0x24)) * 0x2f4)) gm_ReplaceActivePlayerCardSlot(1);
                    flags = gm_StepCardGameRound();
                    d2_LayoutCardGameRow(0, 4, (void *)(CARDGAME_ROUND + 0xc));
                    d2_LayoutCardGameRow(1, 4, (void *)(CARDGAME_ROUND + 0x40));
                    d2_LayoutCardGameRow(2, 4, (void *)(CARDGAME_ROUND + 0x74));
                } else if (D((CARDGAME_CONTROLS + 0x10)) == clk) {
                    d2_SetElementEnabled(D((CARDGAME_CONTROLS + 0xc)), 0);
                    flags = gm_StepCardGameRound();
                    d2_LayoutCardGameRow(0, 4, (void *)(CARDGAME_ROUND + 0xc));
                    d2_LayoutCardGameRow(1, 4, (void *)(CARDGAME_ROUND + 0x40));
                    d2_LayoutCardGameRow(2, 4, (void *)(CARDGAME_ROUND + 0x74));
                } else if (D((CARDGAME_CONTROLS + 0x8)) == clk) d2_DialogCloseRequested = 1;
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
            io_FormatTextBuffer(text, 0x4252, D((CARDGAME_ROUND + 0xa0))); io_AppendText(text);
            if (D((CARDGAME_ROUND + 0x5c)) != -1) sprintf(text, (char *)D((CARDGAME_TEXT + 0x34)), D((CARDGAME_ROUND + 0x38)) + 0x30, D((CARDGAME_ROUND + 0x38)) + 0x40);
            else sprintf(text, (char *)D((CARDGAME_TEXT + 0x38)), D((CARDGAME_ROUND + 0x38)) + 0x30, D((CARDGAME_ROUND + 0x38)) + 0x40);
            io_AppendText(text);
            if (D((CARDGAME_ROUND + 0x90)) != -1) sprintf(text, (char *)D((CARDGAME_TEXT + 0x34)), D((CARDGAME_ROUND + 0x6c)) + 0x30, D((CARDGAME_ROUND + 0x6c)) + 0x40);
            else sprintf(text, (char *)D((CARDGAME_TEXT + 0x38)), D((CARDGAME_ROUND + 0x6c)) + 0x30, D((CARDGAME_ROUND + 0x6c)) + 0x40);
            io_AppendText(text);
            if (d2_DialogButtonAction != -1 && D((CARDGAME_CONTROLS + 0x10)) == D(CARDGAME_SELECTED_ACTION)) flags = gm_StepCardGameRound();
            break;
        case 8:
            d2_SetForm(D(CARDGAME_CONTROLS), 4);
            io_FormatTextBuffer(text, 0x4252, D((CARDGAME_ROUND + 0xa0))); io_AppendText(text);
            io_FormatTextBuffer(text, (unsigned short)gm_RandomMod(3) + 0x4253, 0x4258); io_AppendText(text);
            if (D((CARDGAME_ROUND + 0xb0))) {
                io_FormatTextBuffer(text, 0x425a, D((CARDGAME_ROUND + 0xac))); io_AppendText(text);
            } else io_AppendText((char *)D((CARDGAME_TEXT + 0x28)));
            d2_LayoutCardGameRow(1, 5, (void *)(CARDGAME_ROUND + 0x40));
            d2_LayoutCardGameRow(2, 5, (void *)(CARDGAME_ROUND + 0x74));
            d2_LayoutCardGameRow(0, 5, (void *)(CARDGAME_ROUND + 0xc));
            flags = gm_StepCardGameRound();
            break;
        case 9:
            if (d2_DialogButtonAction != -1) {
                if (D((CARDGAME_CONTROLS + 0x4)) == D(CARDGAME_SELECTED_ACTION)) {
                    if (!D((CARDGAME_ROUND + 0xb0))) {
                        choice = d2_GetControlValue(D((CARDGAME_CONTROLS + 0x18)));
                        D((CARDGAME_ROUND + 0xac)) = gm_ConvertUnitsToAmount(choice, gm_ActiveTownIndex);
                    }
                    flags = gm_StepCardGameRound();
                    d2_LayoutCardGameRow(0, 5, (void *)(CARDGAME_ROUND + 0xc));
                    d2_LayoutCardGameRow(1, 5, (void *)(CARDGAME_ROUND + 0x40));
                    d2_LayoutCardGameRow(2, 5, (void *)(CARDGAME_ROUND + 0x74));
                } else if (D((CARDGAME_CONTROLS + 0x8)) == D(CARDGAME_SELECTED_ACTION)) d2_DialogCloseRequested = 1;
            }
            break;
        case 10:
            gm_StepCardGameRound();
            d2_LayoutCardGameRow(0,
       5,
       (void *)(CARDGAME_ROUND + 0xc)); d2_LayoutCardGameRow(1,
       5,
       (void *)(CARDGAME_ROUND + 0x40)); d2_LayoutCardGameRow(2,
       5,
       (void *)(CARDGAME_ROUND + 0x74));
            d2_SetForm(D(CARDGAME_CONTROLS), 4);
            if (!W((CARDGAME_ROUND + 0xb8))) {
                io_FormatTextBuffer(text, 0x4265, D((CARDGAME_ROUND + 0xbc)) + 0x4266, D((CARDGAME_ROUND + 0xa0)));
            } else {
                choice = *(int *)((char *)(CARDGAME_ROUND + 0x4) + W((CARDGAME_ROUND + 0xb8)) * 0x34);
                io_FormatTextBuffer(text, 0x4264, choice + 0x30, choice + 0x40, D((CARDGAME_ROUND + 0xbc)) + 0x4266, D((CARDGAME_ROUND + 0xa0)));
            }
            io_AppendText(text);
            break;
        case 11:
            if (d2_DialogButtonAction != -1 && D((CARDGAME_CONTROLS + 0x10)) == D(CARDGAME_SELECTED_ACTION)) d2_DialogCloseRequested = 1;
            break;
        }
    } while (main_RunFrameLoop((void *)d2_RunCardGameDialog, 0x777c7));
    d2_DestroyCardGameForm();
    return 1;
    }
    dialog = d2_LoadForm(0, 0, (char *)CARDGAME_FORM);
    if (!dialog) return 0;
    d2_CenterDialogWindows(D(CARDGAME_CONTROLS));
    io_FormatTextBuffer(text, 0x4239, 0x4238);
    io_AppendText(text);
    while (main_RunFrameLoop((void *)d2_RunCardGameDialog, 0x777c7)) {
        if (io_RightButtonReleased || B(CARDGAME_CLOSE_INPUT)) d2_DialogCloseRequested = 1;
    }
    d2_DestroyForm(dialog);
    return 0;
}
