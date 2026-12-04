#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/g_7f4ca2.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_fmt_s[];

extern unsigned short gm_LocalPlayerSlot;
extern unsigned char gm_InWorldHud;
extern char* d2_VisitedBuilding;
extern char* d2_InteriorBuilding;
extern char* sv_SelectedBuilding;
extern int tp_d2_ActiveHudSlot;
extern char d2_UiActionModalActive;
extern unsigned char gm_ClientModeFlags;
extern char* d3snd_SystemSampleBank;
extern int he_ActivePromptActorId;
extern int io_LeftButtonPressed;
extern int io_MessageBoxClickPending;
extern pos14_7f4c00 gm_GameTime;
extern Slot7f4ca2 gm_SlotTableKindView[768];
extern int gm_EntityIdField;
extern char str_fmt_s[];

int gm_CompareGameTime(void*, void*);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void he_FreeAction(char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(int, ...);
void sb_PlayVoice(int, char*, int, int, int, int, int);
void d2_HighlightSelectedControl(int);
int d3snd_QueueSound(int, int, char*, int, int);
void sb_StopVoice(void*, int);
void gm_AddTime(void*, int, int, int);
char* cut_FindCutsceneById(int);
int cut_RemoveParticipant(int, int);
int gm_StartFilteredEntitySearch(int, int, int);
void d2_EnterBuildingObjekt(char*, int, char*);
void io_ClearInputState(void);

/* ADDRESS: GOLDTL 0x0055f590 */
/* ADDRESS: GOLDDE 0x005457a0 */
void he_StartEventMessagebox(char* e)
{
    ((HE_ACTION_RECORD*) e)->f_70 = 0;
    ((HE_ACTION_RECORD*) e)->f_ec = 0;
    if (gm_SlotTableKindView[((HE_ACTION_RECORD*) e)->house].kind == 6)
        return;
    he_FreeAction((char *) e);
}

/* One stage of the event message-box tick; state lives at +0x70. */
/* ADDRESS: GOLDTL 0x0055f5c0 */
/* ADDRESS: GOLDDE 0x005457d0 */
void he_RunEventMessagebox(char* e)
{
    char text[0x80];
    char* win;
    char* rec;
    char* str;
    int state;

    if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) e)->house)
        return;
    if (!gm_InWorldHud)
        return;

    switch (((HE_ACTION_RECORD*) e)->f_70) {
    case 0:
        if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 2) {
            win = 0;
            if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 1)
                d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_QJ_BIG", ((HE_ACTION_RECORD*) e)->f_ac.s32);
            else
                d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_QJ", ((HE_ACTION_RECORD*) e)->f_ac.s32);
            if (*(int*) (e + 0x74) == 0) {
                he_FreeAction(e);
                return;
            }
            if (d2_VisitedBuilding != 0)
                win = d2_VisitedBuilding;
            else if (d2_InteriorBuilding != 0)
                win = d2_InteriorBuilding;
            d2_SetForm(*(int*) (*(int*) (e + 0x74) + 8), 1);
            if (win != 0 && *(int*) (win + 1) == ((HE_ACTION_RECORD*) e)->f_b0 && *(unsigned char*) (e + 0xbc) == 0
                && ((sv_SelectedBuilding != 0 && *(int*) (sv_SelectedBuilding + 2) == ((HE_ACTION_RECORD*) e)->f_b4.s32) || ((HE_ACTION_RECORD*) e)->f_b4.s32 == -1)) {
                io_AppendText(0x1ba2);
            } else {
                io_AppendText(0x1ba1);
            }
        } else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 1) {
            d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_BIG", ((HE_ACTION_RECORD*) e)->f_ac.s32);
            if (*(int*) (e + 0x74) == 0)
                goto done;
            d2_SetForm(*(int*) (*(int*) (((char *) e) + 0x74) + 8), 1);
            io_AppendText(0x1ba3);
        } else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x20) {
            d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMsgbox_History", ((HE_ACTION_RECORD*) e)->f_ac.s32);
            if (*(int*) (e + 0x74) == 0)
                goto done;
            d2_SetForm(*(int*) (*(int*) (((char *) e) + 0x74) + 8), 1);
            io_AppendText(0x1ba3);
        } else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
            d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_Cutscenes", ((HE_ACTION_RECORD*) e)->f_ac.s32);
        } else if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
            d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox_Help", ((HE_ACTION_RECORD*) e)->f_ac.s32);
        } else {
            d2_CreateActionPopupSlot(e, 0, 0, "misc\\EventMessagebox", ((HE_ACTION_RECORD*) e)->f_ac.s32);
            if (*(int*) (e + 0x74) == 0)
                goto done;
            d2_SetForm(*(int*) (*(int*) (((char *) e) + 0x74) + 8), 1);
            io_AppendText(0x7d);
        }
done:
        if (*(int*) (((char *) e) + 0x74) == 0) {
            he_FreeAction((char *) e);
            return;
        }
        d2_CenterDialogWindows(*(int*) (*(int*) (((char *) e) + 0x74) + 8));
        d2_SetForm(*(int*) (*(int*) (((char *) e) + 0x74) + 8), 0);
        io_AppendText((int) str_fmt_s, *(int*) (((char *) e) + 0x7c));
        if (gm_InWorldHud != 2)
            sb_PlayVoice((int) d3snd_SystemSampleBank, "NeueMessage_s_01", 1, 0x3f, 0x7f, 0, 0);
        if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 8)
            d2_HighlightSelectedControl(*(int*) (e + 0x74));
        if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x10) {
            str = *(char**) (e + 0x7c);
            str = str + strlen(str) + 1;
            memcpy(text, str, strlen(str) + 1);
            ((HE_ACTION_RECORD*) e)->f_ec = d3snd_QueueSound(-7, 0, text, 0, 0x7d0);
        }
        *(pos14_7f4c00*) (((char *) e) + 0x44) = gm_GameTime;
        *(pos14_7f4c00*) (((char *) e) + 0x52) = gm_GameTime;


        if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
            gm_AddTime(e + 0x52, 0x18, 0, 0);
        } else {
            gm_AddTime(e + 0x52, 8, 0, 0);
            if (((HE_ACTION_RECORD*) e)->f_56.u16 < 6)
                gm_AddTime(e + 0x52, 8, 0, 0);
        }
        ((HE_ACTION_RECORD*) e)->f_70 = ((HE_ACTION_RECORD*) e)->f_70 + 1;
        return;
    case 1:
        state = -1;
        if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
            rec = cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8);
            if (rec == 0) {
                ((HE_ACTION_RECORD*) e)->f_70 = state;
                goto tail;
            }
            if (gm_CompareGameTime(&gm_GameTime, rec + 0x18) <= 0)
                goto tail;
            if (*(unsigned char*) (rec + 0x26) & 0x80) {
                if (!((((HE_ACTION_RECORD*) e)->f_f0.u8 & 2)
                      && ((HE_ACTION_RECORD*) e)->f_b0 != -1
                      && (*(unsigned char*) (rec + 0x26) & 0x10)))
                    *(int*) (rec + 4) = 1;
                goto exit_b;
            }
            if (gm_ClientModeFlags & 8) {
                cut_RemoveParticipant(((HE_ACTION_RECORD*) e)->f_b8, *(int*) (gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntityIdField));
            } else if (gm_ClientModeFlags & 4) {
                cm_RequestRemoveCutsceneParticipant(((HE_ACTION_RECORD*) e)->f_b8, *(int*) (gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntityIdField));
            }
            ((HE_ACTION_RECORD*) e)->f_70 = state;
            goto tail;
        } else if (gm_CompareGameTime(&gm_GameTime, ((char *) e) + 0x52) > 0) {
            goto exit_clear;
        }
tail:
        if (*(int*) (((char *) e) + 0x74) == 0)
            return;
        if (he_ActivePromptActorId != *(int*) (*(int*) (e + 0x74) + 8)) {
            if (!d2_UiActionModalActive)
                return;
            if (tp_d2_ActiveHudSlot != *(int*) (((char *) e) + 0x74))
                return;
        }
        if (d2_DialogButtonAction == -1) {
            if (!d2_UiActionModalActive)
                return;
            if (tp_d2_ActiveHudSlot != *(int*) (((char *) e) + 0x74))
                return;
            goto test_dl;
        }
        if (d2_DialogButtonAction != 2) {
            if (d2_DialogButtonAction == 1)
                goto body1;
test_dl:
            if (!d2_UiActionModalActive)
                goto exit_a;
body1:
            {
                unsigned char flags = ((HE_ACTION_RECORD*) e)->f_f0.u8;
                if (flags & 4) {
                    rec = cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8);
                    if (rec != 0) {
                        if (*(unsigned char*) (rec + 0x26) & 0x80) {
                            if (!((flags & 2)
                                  && ((HE_ACTION_RECORD*) e)->f_b0 != -1
                                  && (*(unsigned char*) (rec + 0x26) & 0x10)))
                                *(int*) (rec + 4) = 1;
                        } else if (gm_ClientModeFlags & 8) {
                            cut_RemoveParticipant(((HE_ACTION_RECORD*) e)->f_b8, *(int*) (gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntityIdField));
                        } else if (gm_ClientModeFlags & 4) {
                            cm_RequestRemoveCutsceneParticipant(((HE_ACTION_RECORD*) e)->f_b8, *(int*) (gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntityIdField));
                        }
                    }
                }
                if ((flags & 0x10) && ((HE_ACTION_RECORD*) e)->f_ec != 0) {
                    sb_StopVoice(*(void**) (e + 0xec), 0);
                    ((HE_ACTION_RECORD*) e)->f_ec = 0;
                }
                if (flags & 0x40) {
                    if (!(*&gm_ClientModeFlags & 4))
                        *(int*) &tb_TimerPaused = 0;
                }
            }
            if (io_LeftButtonPressed != 0) {
                io_MessageBoxClickPending = 1;
                io_ClearInputState();
            }
            d2_CloseActionPopup((char *) e);
            he_FreeAction((char *) e);
exit_a:
            d2_UiActionModalActive = 0;
            return;
        } else {
            if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 4) {
                rec = cut_FindCutsceneById(((HE_ACTION_RECORD*) e)->f_b8);
                if (!((((HE_ACTION_RECORD*) e)->f_f0.u8 & 2)
                      && ((HE_ACTION_RECORD*) e)->f_b0 != -1
                      && (*(unsigned char*) (rec + 0x26) & 0x10)))
                    *(int*) (rec + 4) = 1;
            }
            if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 2) {
                rec = (char*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_b0);
                if (rec == 0)
                    return;
                d2_EnterBuildingObjekt(rec, ((HE_ACTION_RECORD*) e)->f_b4.s32, e + 0xbc);
            }
            if ((((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x10) && ((HE_ACTION_RECORD*) e)->f_ec != 0) {
                sb_StopVoice(*(void**) (e + 0xec), 0);
                ((HE_ACTION_RECORD*) e)->f_ec = 0;
            }
            if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
                if (!(*&gm_ClientModeFlags & 4))
                    *(int*) &tb_TimerPaused = 0;
            }
            if (io_LeftButtonPressed != 0) {
                io_MessageBoxClickPending = 1;
                io_ClearInputState();
            }
            goto exit_b;
        }
exit_clear:
        if (((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x40) {
            if (!(*&gm_ClientModeFlags & 4))
                *(int*) &tb_TimerPaused = 0;
        }
exit_b:
        d2_CloseActionPopup((char *) e);
        he_FreeAction((char *) e);
        return;
    case -2:
    case -1:
        if ((((HE_ACTION_RECORD*) e)->f_f0.u8 & 0x10) && ((HE_ACTION_RECORD*) e)->f_ec != 0) {
            sb_StopVoice(*(void**) (e + 0xec), 0);
            ((HE_ACTION_RECORD*) e)->f_ec = 0;
        }
        goto exit_clear;
    default:
        return;
    }
}
