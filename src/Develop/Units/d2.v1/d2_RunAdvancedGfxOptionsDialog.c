#if defined(REBREW_GOLDDE)
#define GFX_ADV_FORM (0x656db8)
#define GFX_ADV_HEADER_TEXT (0x656db0)
#define GFX_ADV_AUX_TEXT (0x627d28)
#define GFX_ADV_MASTER_BIAS (0x615834)
#define GFX_ADV_NORMALIZE_SCALE (0x615c00)
#else
#define GFX_ADV_FORM (0x6ad2b0)
#define GFX_ADV_HEADER_TEXT (0x6ad2a8)
#define GFX_ADV_AUX_TEXT (0x67d520)
#define GFX_ADV_MASTER_BIAS (0x662914)
#define GFX_ADV_NORMALIZE_SCALE (0x662d04)
#endif

#include "Develop/Units/d2.v1/client_dialog_state.h"

extern int main_LoopFlags;
extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int d2_CurrentElementId;
extern int io_RightButtonReleased;
extern char io_LastKeyScancode;
extern int g_14ce8d0;
extern float g_776670[3];
extern float g_77667c;
extern float g_776680[3];
extern float g_77668c;
extern float g_776690[3];
extern float g_77669c;
extern char* txt_TextEntries[];

#define GFX_ADV_OFFSET_CHANNELS g_776670
#define GFX_ADV_SCALE_CHANNELS g_776680
#define GFX_ADV_GAMMA_CHANNELS g_776690
#define GFX_ADV_OFFSET_MASTER g_77667c
#define GFX_ADV_SCALE_MASTER g_77668c
#define GFX_ADV_GAMMA_MASTER g_77669c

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
void __cdecl d2_SetValueGaugeLabel(int, char *);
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
    int i, flags, dialog, accepted, okBtn, cancelBtn, selection[4];
    int a[4], b[4], c[4];
    float x[3], y[3], z[3];
    accepted = 0;
    flags = main_LoopFlags & ~0x2000;
    dialog = d2_LoadForm(0, 0, (char *)GFX_ADV_FORM);
    d2_UpdateViewportCenter(flags);
    d2_PositionFormWindows(dialog, 1);
    d2_CenterForm(dialog, 2);
    d2_SetForm(dialog, 0);
    d2_InitWindowBounds(d2_CurrentWindowId);
    d2_SetForm(dialog, 2);
    io_AppendText((char *)GFX_ADV_HEADER_TEXT);
    io_AppendText((char *)0x3fe0);
    io_AppendText((char *)GFX_ADV_AUX_TEXT);
    d2_SetOverlayAnimation(0, 0);
    d2_SetForm(dialog, 3);
    d2_CreateButtonRow(d2_CurrentWindowId, 0, selection, 2, txt_TextEntries[0x1ca2], txt_TextEntries[0x1ca3]);
    okBtn = selection[0];
    cancelBtn = selection[1];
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
        d2_SetElementValue(a[i], -50, 50, (int)(GFX_ADV_OFFSET_CHANNELS[i] * 100.0f));
        d2_SetValueGaugeFlags(a[i], 0x82);
        d2_SetValueGaugeLabel(a[i], txt_TextEntries[0x3fe5 + i]);
        d2_SetElementValue(b[i], 0, 200, (int)(GFX_ADV_SCALE_CHANNELS[i] * 100.0f));
        d2_SetValueGaugeFlags(b[i], 0x82);
        d2_SetValueGaugeLabel(b[i], txt_TextEntries[0x3fe5 + i]);
        d2_SetElementValue(c[i], 50, 600, (int)(GFX_ADV_GAMMA_CHANNELS[i] * 100.0f));
        d2_SetValueGaugeFlags(c[i], 0x82);
        d2_SetValueGaugeLabel(c[i], txt_TextEntries[0x3fe5 + i]);
    }
    d2_SetElementValue(a[3], 0, 100, (int)(GFX_ADV_OFFSET_MASTER * 100.0f));
    d2_SetElementValue(b[3], 0, 150, (int)(GFX_ADV_SCALE_MASTER * 100.0f));
    d2_SetElementValue(c[3], 0, 150, (int)(GFX_ADV_GAMMA_MASTER * 100.0f));
    while (main_RunFrameLoop((void *)d2_RunAdvancedGfxOptionsDialog, flags)) {
        if (io_RightButtonReleased || io_LastKeyScancode == 1)
            d2_DialogCloseRequested = 1;
        if (d2_DialogButtonAction != -1) {
            if (d2_CurrentElementId == okBtn) {
                accepted = 1;
                d2_DialogCloseRequested = 1;
            } else if (d2_CurrentElementId == cancelBtn) {
                d2_DialogCloseRequested = 1;
            }
        }
        if (g_14ce8d0) {
            for (i = 0; i < 3; i++) {
                x[i] = (float)(d2_GetControlValue(a[i]) + 50) * ((float)d2_GetControlValue(a[3]) + *(float *)GFX_ADV_MASTER_BIAS) * *(float *)GFX_ADV_NORMALIZE_SCALE - 0.5f;
                y[i] = (float)d2_GetControlValue(b[i]) * (float)d2_GetControlValue(b[3]) * *(float *)GFX_ADV_NORMALIZE_SCALE;
                z[i] = (float)d2_GetControlValue(c[i]) * (float)d2_GetControlValue(c[3]) * *(float *)GFX_ADV_NORMALIZE_SCALE;
            }
            d3_SetGammaParams(x, y, z);
        }
    }
    if (accepted) {
        for (i = 0; i < 3; i++) {
            GFX_ADV_OFFSET_CHANNELS[i] = d2_GetControlValue(a[i]) * 0.01f;
            GFX_ADV_SCALE_CHANNELS[i] = d2_GetControlValue(b[i]) * 0.01f;
            GFX_ADV_GAMMA_CHANNELS[i] = d2_GetControlValue(c[i]) * 0.01f;
        }
        GFX_ADV_OFFSET_MASTER = d2_GetControlValue(a[3]) * 0.01f;
        GFX_ADV_SCALE_MASTER = d2_GetControlValue(b[3]) * 0.01f;
        GFX_ADV_GAMMA_MASTER = d2_GetControlValue(c[3]) * 0.01f;
        io_SaveIniSettings();
    }
    d3_ApplyGraphicsOptions();
    d2_DestroyForm(dialog);
}
