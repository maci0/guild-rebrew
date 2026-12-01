#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"

extern int d2_CurrentWindowId;
extern char g_774966;

void __cdecl ls_CaptureSavePreview(void);
void __cdecl d2_EnterMenuScreen(void);
int __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_UpdateViewportCenter(int);
void __cdecl d2_PositionFormWindows(int, int);
void __cdecl d2_CenterForm(int, int);
int __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_ResetUiInputAndBounds(void);
int __cdecl d2_AddMenuOptionButton(int, int, int);
int __cdecl d2_SetElementEnabled(int, int);
void __cdecl d2_PauseTutorialUpdates(void);
int __cdecl d2_CreateRadioGroup(int, ...);
void __cdecl msx_SetAmbientVolume(void *);
void __cdecl snd_StopMarketAmbient(void);
int __cdecl main_RunFrameLoop(void *, int);
void __cdecl d2_UpdateRadioGroup(int);
void __cdecl d2_SetFormVisibility(int, int);
int __cdecl d2_ShowLoadGameMenu(void);
int __cdecl d2_RunSaveGameDialog(void *);
void __cdecl io_FormatTextBuffer(char *, int, ...);
int __cdecl cm_SendQuitGameCommand(void);
int __cdecl cm_GetCommandStatus(int);
void __cdecl cm_StepCommandQueue(void);
void __cdecl main_ExitToFrameHandler(int);
void __cdecl d2_ShowGameOptions(void);
void __cdecl d2_ShowGraphicsOptions(void);
void __cdecl d2_ShowSoundOptions(void);
void __cdecl d2_RestoreHudAfterPause(void);
void __cdecl d2_ClearRadioGroup(int);
void __cdecl d2_DestroyForm(int);
void __cdecl snd_PlayMarketAmbient(void);
void __cdecl d2_ResumeTutorialUpdates(void);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5c5800: addresses read from its body (D18) */
#define ADDR_7EA3C0 0x7924e0
#define ADDR_6AD384 0x656e8c
#define ADDR_7747B0 0x71d8d0
#define ADDR_6B7FC0 0x6612e0
#define ADDR_772D10 0x71c030
#define ADDR_774654 0x71d770
#define ADDR_67D370 0x627b78
#define ADDR_774958 0x71da78
#define ADDR_774954 0x71da74
#define ADDR_7766A1 0x71f7c1
#else
#define ADDR_7EA3C0 0x7ea3c0
#define ADDR_6AD384 0x6ad384
#define ADDR_7747B0 0x7747b0
#define ADDR_6B7FC0 0x6b7fc0
#define ADDR_772D10 0x772d10
#define ADDR_774654 0x774654
#define ADDR_67D370 0x67d370
#define ADDR_774958 0x774958
#define ADDR_774954 0x774954
#define ADDR_7766A1 0x7766a1
#endif
/* ADDRESS: GOLDTL 0x005e43f0 */
/* ADDRESS: GOLDDE 0x005c5800 */
void __cdecl d2_RunPauseOptionsMenu(void)
{
    char message[0x200], preview[0x9600];
    int dialog, a, b, c, d, e, f, g, group, current, handle;
    int saved;

    ls_CaptureSavePreview();
    memcpy(preview, (void *)ADDR_7EA3C0, 0x9600);
    d2_EnterMenuScreen();
    dialog = d2_LoadForm(0, 0, (char *)ADDR_6AD384);
    d2_UpdateViewportCenter(0x24087);
    d2_PositionFormWindows(dialog, 1);
    d2_CenterForm(dialog, 2);
    d2_SetForm(dialog, 0);
    d2_InitWindowBounds(d2_CurrentWindowId);
    d2_ResetUiInputAndBounds();
    d2_SetForm(0, 0);
    a = d2_AddMenuOptionButton(0, *(int *)0x14ac490, d2_CurrentWindowId);
    b = d2_AddMenuOptionButton(1, *(int *)0x14ac494, d2_CurrentWindowId);
    if (*(unsigned char *)ADDR_7747B0 & 4) {
        d2_SetElementEnabled(a, 0);
        if (!(*(unsigned char *)ADDR_7747B0 & 0x10)) d2_SetElementEnabled(b, 0);
    }
    if (*(signed char *)ADDR_7747B0 & 0x80) {
        d2_PauseTutorialUpdates();
        d2_SetElementEnabled(a, 0);
        d2_SetElementEnabled(b, 0);
    }
    g_774966 = 1;
    c = d2_AddMenuOptionButton(2, *(int *)0x14ac498, d2_CurrentWindowId);
    d = d2_AddMenuOptionButton(3, *(int *)0x14ac49c, d2_CurrentWindowId);
    e = d2_AddMenuOptionButton(4, *(int *)0x14ac4a0, d2_CurrentWindowId);
    f = d2_AddMenuOptionButton(5, *(int *)0x14ac4a4, d2_CurrentWindowId);
    if (!(*(unsigned char *)ADDR_7747B0 & 4)) *(int *)ADDR_6B7FC0 = 1;
    g = d2_AddMenuOptionButton(7, *(int *)0x14ac4a8, d2_CurrentWindowId);
    group = d2_CreateRadioGroup(7, a, b, c, d, e, f, g);
    msx_SetAmbientVolume(0);
    saved = *(unsigned char *)ADDR_772D10;
    *(unsigned char *)ADDR_772D10 = 0;
    snd_StopMarketAmbient();
    while (main_RunFrameLoop((void *)d2_RunPauseOptionsMenu, 0x24087)) {
        d2_UpdateRadioGroup(group);
        if (*(int *)0x14ce8e0 || *(unsigned char *)0x14cf950 == 1) *(int *)ADDR_774654 = 1;
        if (*(int *)0x14ce8d8) {
            current = *(int *)ADDR_67D370;
            if (current != -1) {
                if (current == a) {
                    d2_SetFormVisibility(dialog, 0);
                    if (d2_ShowLoadGameMenu()) {
                        *(int *)ADDR_774958 = 1;
                        *(int *)ADDR_774954 = 1;
                        main_ExitToFrameHandler(0x5438c0);
                    } else d2_SetFormVisibility(dialog, 1);
                } else if (current == b) {
                    d2_SetFormVisibility(dialog, 0);
                    if (!(*(unsigned char *)ADDR_7747B0 & 4)) d2_RunSaveGameDialog(preview);
                    else d2_ShowNetworkLoadGame(preview);
                    d2_SetFormVisibility(dialog, 1);
                } else if (current == f) {
                    d2_SetFormVisibility(dialog, 0);
                    io_FormatTextBuffer(message, 0x1ca4);
                    if (d2_ConfirmTextIdMessageBox(message, 1)) {
                        handle = cm_SendQuitGameCommand();
                        while (handle != -1) {
                            if (cm_GetCommandStatus(handle)) {
                                break;
                            }
                            cm_StepCommandQueue();
                        }
                        *(int *)ADDR_774954 = 1;
                        main_ExitToFrameHandler(0x5438c0);
                    } else d2_SetFormVisibility(dialog, 1);
                } else if (current == c) {
                    d2_SetFormVisibility(dialog, 0); d2_ShowGameOptions(); d2_SetFormVisibility(dialog, 1);
                } else if (current == d) {
                    d2_SetFormVisibility(dialog, 0); d2_ShowGraphicsOptions(); d2_SetFormVisibility(dialog, 1);
                } else if (current == e) {
                    d2_SetFormVisibility(dialog, 0); d2_ShowSoundOptions(); d2_SetFormVisibility(dialog, 1);
                } else if (current == g) *(int *)ADDR_774654 = 1;
            }
        }
    }
    d2_RestoreHudAfterPause();
    if (!(*(unsigned char *)ADDR_7747B0 & 4)) *(int *)ADDR_6B7FC0 = 0;
    g_774966 = 0;
    d2_ClearRadioGroup(group);
    d2_DestroyForm(dialog);
    msx_SetAmbientVolume((void *)(unsigned int)*(unsigned char *)ADDR_7766A1);
    *(unsigned char *)ADDR_772D10 = saved;
    snd_PlayMarketAmbient();
    if ((*(signed char *)ADDR_7747B0 & 0x80) && !*(int *)ADDR_774954) d2_ResumeTutorialUpdates();
}
