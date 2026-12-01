#if defined(REBREW_GOLDDE)
#define GFX_ADV_FRAME_FLAGS (0x78c7f8)
#define GFX_ADV_FORM (0x656db8)
#define GFX_ADV_WINDOW_ID (0x71b834)
#define GFX_ADV_HEADER_TEXT (0x656db0)
#define GFX_ADV_AUX_TEXT (0x627d28)
#define GFX_ADV_ACCEPT_TEXT (0x1451508)
#define GFX_ADV_CANCEL_TEXT (0x145150c)
#define GFX_ADV_OFFSET_CHANNELS (0x71f790)
#define GFX_ADV_SCALE_CHANNELS (0x71f7a0)
#define GFX_ADV_GAMMA_CHANNELS (0x71f7b0)
#define GFX_ADV_CHANNEL_LABELS (0x145a214)
#define GFX_ADV_OFFSET_MASTER (0x71f79c)
#define GFX_ADV_SCALE_MASTER (0x71f7ac)
#define GFX_ADV_GAMMA_MASTER (0x71f7bc)
#define GFX_ADV_CLOSE_INPUT (0x14737e0)
#define GFX_ADV_CLOSE_KEY (0x1474850)
#define GFX_ADV_ACTION_STATE (0xfb66d4)
#define GFX_ADV_SELECTED_ACTION (0x627b78)
#define GFX_ADV_PREVIEW_TRIGGER (0x14737d0)
#define GFX_ADV_MASTER_BIAS (0x615834)
#define GFX_ADV_NORMALIZE_SCALE (0x615c00)
#else
#define GFX_ADV_FRAME_FLAGS (0x7e46ac)
#define GFX_ADV_FORM (0x6ad2b0)
#define GFX_ADV_WINDOW_ID (0x772514)
#define GFX_ADV_HEADER_TEXT (0x6ad2a8)
#define GFX_ADV_AUX_TEXT (0x67d520)
#define GFX_ADV_ACCEPT_TEXT (0x14ac5a8)
#define GFX_ADV_CANCEL_TEXT (0x14ac5ac)
#define GFX_ADV_OFFSET_CHANNELS (0x776670)
#define GFX_ADV_SCALE_CHANNELS (0x776680)
#define GFX_ADV_GAMMA_CHANNELS (0x776690)
#define GFX_ADV_CHANNEL_LABELS (0x14b52b4)
#define GFX_ADV_OFFSET_MASTER (0x77667c)
#define GFX_ADV_SCALE_MASTER (0x77668c)
#define GFX_ADV_GAMMA_MASTER (0x77669c)
#define GFX_ADV_CLOSE_INPUT (0x14ce8e0)
#define GFX_ADV_CLOSE_KEY (0x14cf950)
#define GFX_ADV_ACTION_STATE (0x100f1dc)
#define GFX_ADV_SELECTED_ACTION (0x67d370)
#define GFX_ADV_PREVIEW_TRIGGER (0x14ce8d0)
#define GFX_ADV_MASTER_BIAS (0x662914)
#define GFX_ADV_NORMALIZE_SCALE (0x662d04)
#endif

#include "Develop/Units/d2.v1/client_dialog_state.h"

int __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_UpdateViewportCenter(int);
void __cdecl d2_PositionFormWindows(int, int);
void __cdecl d2_CenterForm(int, int);
int __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CreateButtonRow(int, int, int *, int, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_SetElementValue(int, ...);
void __cdecl d2_SetValueGaugeFlags(int, int);
void __cdecl d2_SetValueGaugeLabel(int, int);
int __cdecl d2_GetControlValue(int);
void __cdecl d3_SetGammaParams(float *, float *, float *);
int __cdecl main_RunFrameLoop(void *, int);
void __cdecl io_SaveIniSettings(void);
void __cdecl d3_ApplyGraphicsOptions(void);
void __cdecl d2_DestroyForm(int);

/* ADDRESS: GOLDTL 0x005e2660 */
/* ADDRESS: GOLDDE 0x005c3bb0 */
void __cdecl d2_RunAdvancedGfxOptionsDialog(void)
{
    int i, flags, dialog, accepted, first, second, selection[2];
    int a[4], b[4], c[4];
    float x[3], y[3], z[3];
    flags = *(int *)GFX_ADV_FRAME_FLAGS & ~0x2000;
    accepted = 0;
    dialog = d2_LoadForm(0, 0, (char *)GFX_ADV_FORM);
    d2_UpdateViewportCenter(flags);
    d2_PositionFormWindows(dialog, 1);
    d2_CenterForm(dialog, 2);
    d2_SetForm(dialog, 0);
    d2_InitWindowBounds(*(int *)GFX_ADV_WINDOW_ID);
    d2_SetForm(dialog, 2);
    io_AppendText((char *)GFX_ADV_HEADER_TEXT);
    io_AppendText((char *)0x3fe0);
    io_AppendText((char *)GFX_ADV_AUX_TEXT);
    d2_SetOverlayAnimation(0, 0);
    d2_SetForm(dialog, 3);
    d2_CreateButtonRow(*(int *)GFX_ADV_WINDOW_ID, 0, selection, 2, *(int *)GFX_ADV_ACCEPT_TEXT, *(int *)GFX_ADV_CANCEL_TEXT);
    a[0] = d2_GetWindowListItem(dialog, 1, 0);
    a[1] = d2_GetWindowListItem(dialog, 1, 1);
    a[2] = d2_GetWindowListItem(dialog, 1, 2);
    a[3] = d2_GetWindowListItem(dialog, 1, 9);
    b[0] = d2_GetWindowListItem(dialog, 1, 3);
    b[1] = d2_GetWindowListItem(dialog, 1, 4);
    b[2] = d2_GetWindowListItem(dialog, 1, 5);
    b[3] = d2_GetWindowListItem(dialog, 1, 10);
    c[0] = d2_GetWindowListItem(dialog, 1, 6);
    c[1] = d2_GetWindowListItem(dialog, 1, 7);
    c[2] = d2_GetWindowListItem(dialog, 1, 8);
    c[3] = d2_GetWindowListItem(dialog, 1, 11);
    for (i = 0; i < 3; i++) {
        d2_SetElementValue(a[i], -50, 50, (int)(((float *)GFX_ADV_OFFSET_CHANNELS)[i] * 100.0f));
        d2_SetValueGaugeFlags(a[i], 0x82);
        d2_SetValueGaugeLabel(a[i], ((int *)GFX_ADV_CHANNEL_LABELS)[i]);
        d2_SetElementValue(b[i], 0, 200, (int)(((float *)GFX_ADV_SCALE_CHANNELS)[i] * 100.0f));
        d2_SetValueGaugeFlags(b[i], 0x82);
        d2_SetValueGaugeLabel(b[i], ((int *)GFX_ADV_CHANNEL_LABELS)[i]);
        d2_SetElementValue(c[i], 50, 600, (int)(((float *)GFX_ADV_GAMMA_CHANNELS)[i] * 100.0f));
        d2_SetValueGaugeFlags(c[i], 0x82);
        d2_SetValueGaugeLabel(c[i], ((int *)GFX_ADV_CHANNEL_LABELS)[i]);
    }
    d2_SetElementValue(a[3], 0, 100, (int)(*(float *)GFX_ADV_OFFSET_MASTER * 100.0f));
    d2_SetElementValue(b[3], 0, 150, (int)(*(float *)GFX_ADV_SCALE_MASTER * 100.0f));
    d2_SetElementValue(c[3], 0, 150, (int)(*(float *)GFX_ADV_GAMMA_MASTER * 100.0f));
    while (main_RunFrameLoop((void *)d2_RunAdvancedGfxOptionsDialog, flags)) {
        if (*(int *)GFX_ADV_CLOSE_INPUT || *(unsigned char *)GFX_ADV_CLOSE_KEY == 1)
            d2_DialogCloseRequested = 1;
        if (*(int *)GFX_ADV_ACTION_STATE != -1) {
            if (*(int *)GFX_ADV_SELECTED_ACTION == selection[0]) {
                accepted = 1;
                d2_DialogCloseRequested = 1;
            } else if (*(int *)GFX_ADV_SELECTED_ACTION == selection[1]) {
                d2_DialogCloseRequested = 1;
            }
        }
        if (*(int *)GFX_ADV_PREVIEW_TRIGGER) {
            for (i = 0; i < 3; i++) {
                first = d2_GetControlValue(a[i]);
                second = d2_GetControlValue(a[3]);
                x[i] = (second + *(float *)GFX_ADV_MASTER_BIAS) * (first + 50) * *(float *)GFX_ADV_NORMALIZE_SCALE - 0.5f;
                first = d2_GetControlValue(b[i]);
                second = d2_GetControlValue(b[3]);
                y[i] = second * (float)first * *(float *)GFX_ADV_NORMALIZE_SCALE;
                first = d2_GetControlValue(c[i]);
                second = d2_GetControlValue(c[3]);
                z[i] = second * (float)first * *(float *)GFX_ADV_NORMALIZE_SCALE;
            }
            d3_SetGammaParams(x, y, z);
        }
    }
    if (accepted) {
        for (i = 0; i < 3; i++) {
            ((float *)GFX_ADV_OFFSET_CHANNELS)[i] = d2_GetControlValue(a[i]) * 0.01f;
            ((float *)GFX_ADV_SCALE_CHANNELS)[i] = d2_GetControlValue(b[i]) * 0.01f;
            ((float *)GFX_ADV_GAMMA_CHANNELS)[i] = d2_GetControlValue(c[i]) * 0.01f;
        }
        *(float *)GFX_ADV_OFFSET_MASTER = d2_GetControlValue(a[3]) * 0.01f;
        *(float *)GFX_ADV_SCALE_MASTER = d2_GetControlValue(b[3]) * 0.01f;
        *(float *)GFX_ADV_GAMMA_MASTER = d2_GetControlValue(c[3]) * 0.01f;
        io_SaveIniSettings();
    }
    d3_ApplyGraphicsOptions();
    d2_DestroyForm(dialog);
}
