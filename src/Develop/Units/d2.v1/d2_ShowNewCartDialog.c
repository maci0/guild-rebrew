#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_DialogButtonAction;

extern int __cdecl gm_CollectEntityCarts(int a0, int a1);
extern int __cdecl io_FormatTextBuffer(char *a0, char *a1, ...);
extern int __cdecl d2_ShowModalMessageBox(char *a0, int a1);
extern int __cdecl d2_LoadForm(int a0, int a1, char *a2);
extern void __cdecl d2_CenterDialogWindows(int a0);
extern void __cdecl d2_SetForm(int a0, int a1);
int __cdecl io_AppendText(char*, ...);
extern int __cdecl d2_GetWindowListItem(int a0, int a1, int a2);
extern void __cdecl d2_DrawPanelFrame(int a0, int a1, int a2);
extern int __cdecl d2_CreateRadioGroup(int a0, int a1, int a2, int a3);
extern int __cdecl d2_SelectRadioGroup(int a0, int a1);

extern int __cdecl main_RunFrameLoop(void *a0, int a1);
extern void __cdecl d2_DestroyForm(int a0);
extern int __cdecl d2_ClearRadioGroup(int a0);
extern float __cdecl eval_ObjektPreis2Credits(int a0, int a1);
extern int __cdecl gm_CheckEntityStock(char *a0, int a1, unsigned char a2);
extern int __cdecl main_GetLanguage(void);
extern int __cdecl d2_ShowModalMessageBox(char *a0, int a1);
extern void __cdecl d2_SetControlText(int a0, char *a1);
extern void __cdecl d2_CenterElement(int a0);
extern void __cdecl cm_RequestTransferCurrencyNoKill(int a0, int a1, char a2, int a3);
extern int __cdecl gm_GetEntityTableEntry(int a0);
extern void __cdecl cm_SendSellObjekt(int a0, int a1, int a2, int a3, char a4, int a5);
extern int d2_RadioGroupItems[1];

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x59c180: addresses read from its body (D18) */
#define ADDR_6AC354 0x655f24
#elif defined(REBREW_GOLD)
#define ADDR_6AC354 0x62cc6c
#else
#define ADDR_6AC354 0x6ac354
#endif
/* ADDRESS: GOLDTL 0x005b9980 */
/* ADDRESS: GOLDDE 0x0059c180 */
void __cdecl d2_ShowNewCartDialog(int sourceObj)
{
    int choiceIndex;
    int confirmButton;
    int groupId;
    int groupOffset;
    int optionButtons[3];
    char messageBuf[512];
    char confirmBuf[1024];
    int h;
    int i;
    int priceValue;
    ENTITY_TABLE_ENTRY* v;

    choiceIndex = 0;
    if (gm_CollectEntityCarts(sourceObj, 0) >= 3)
    {
        io_FormatTextBuffer(messageBuf, (char *)0xf1, 3);
        d2_ShowModalMessageBox(messageBuf, 0);
        return;
    }
    h = d2_LoadForm(0, 0, (char *)ADDR_6AC354);
    d2_CenterDialogWindows(h);
    d2_SetForm(h, 2);
    io_AppendText((char*) (0xd8));
    optionButtons[0] = d2_GetWindowListItem(h, 1, 0);
    optionButtons[1] = d2_GetWindowListItem(h, 1, 1);
    optionButtons[2] = d2_GetWindowListItem(h, 1, 2);
    d2_SetForm(h, 0);
    d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x741);
    d2_SetForm(h, 3);
    confirmButton = d2_GetWindowListItem(h, 3, io_AppendText((char*) (0xdb)));
    groupId = d2_CreateRadioGroup(3, optionButtons[0], optionButtons[1], optionButtons[2]);
    d2_SelectRadioGroup(groupId, 0);
    groupOffset = 35 * groupId;
    do
    {
        if (d2_DialogButtonAction >= 0x5e2 && d2_DialogButtonAction <= 0x5e4)
        {
            for (i = 0; i < 3; i++)
            {
                if (d2_CurrentElementId == optionButtons[i])
                    choiceIndex = i;
            }
        }
        else if (d2_DialogButtonAction ==
#if defined(REBREW_GOLD)
            0
#else
            2
#endif
        )
        {
            if (d2_CurrentElementId == confirmButton)
            {
                priceValue = eval_ObjektPreis2Credits(choiceIndex + 0x134, 100);
                if (gm_CheckEntityStock((gm_LocalPlayerSlot * 0x21c + gm_EntitySlotTable), priceValue,
                        (priceValue & 0xffffff00) | gm_ActiveTownIndex))
                {
                    switch (main_GetLanguage())
                    {
                    case 1:
                        io_FormatTextBuffer(confirmBuf, (char *)0xd9, choiceIndex * 2 + 0xc10, priceValue);
                        break;
                    case 0:
                        io_FormatTextBuffer(confirmBuf, (char *)0xd9, priceValue, choiceIndex * 2 + 0xc10);
                        break;
                    }
                    if (d2_ShowModalMessageBox(confirmBuf, 0x101))
                    {
                        cm_RequestTransferCurrencyNoKill(-1, *(int *)(gm_LocalPlayerSlot * 0x21c + gm_EntityIdField),
                            gm_ActiveTownIndex, priceValue);
                        v = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry(gm_LocalPlayerSlot * 0x21c + (int) gm_EntitySlotTable);
                        if (v != 0)
                            v->f_50 = v->f_50 + priceValue;
                        cm_SendSellObjekt(*(int *)(sourceObj + 1), -1, choiceIndex + 0x134, 1,
                            gm_ActiveTownIndex, 0);
                        d2_DialogCloseRequested = 1;
                    }
                }
            }
        }
        if (*(int *)((int) d2_RadioGroupItems + groupOffset * 4) != -1)
        {
            io_FormatTextBuffer(messageBuf, (char *)0xda, choiceIndex * 2 + 0xc10,
                (int) eval_ObjektPreis2Credits(choiceIndex + 0x134, 100));
            d2_SetControlText(confirmButton, messageBuf);
            d2_CenterElement(confirmButton);
        }
        if (io_RightButtonReleased != 0)
            d2_DialogCloseRequested = 1;
    } while (main_RunFrameLoop((void *)
#if defined(REBREW_GOLD)
        0x5ae390
#elif defined(REBREW_GOLDDE)
        0x59c180
#else
        0x5b9980
#endif
    , 0x677c7) != 0);
    d2_DestroyForm(h);
    d2_ClearRadioGroup(groupId);
}
