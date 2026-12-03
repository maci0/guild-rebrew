#include "Develop/DieGildeAddOn/game/spiel.h"
extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int d2_DialogCloseRequested;
int __cdecl hst_ParseText_Fake_2nd_Pass(int, int);
int __cdecl hst_ParseCommandline_2nd_Pass(int);


/* ADDRESS: GOLDTL 0x004b2dd0 */
/* ADDRESS: GOLDDE 0x004a10f0 */
int __cdecl hst_ParseTextPasses(int a, int b, int c)
{
	if (hst_ParseText_Fake_1st_Pass(a, b + 1) == 0)
		return 0;
	b += 2;
	if (hst_ParseText_Fake_2nd_Pass(a, b) == 0)
		return 0;
	if (c != 0)
		hst_ParseCommandline_2nd_Pass(b);
	return 1;
}
#if defined(REBREW_GOLD)
#include <string.h>

int __cdecl hst_ReadNextChronicleEntry(int, char*, int);
int __cdecl d2_CreateScrollPerga(void);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_AddWindowScrollButtons(int, int, int, int, int);
void __cdecl d2_UpdateScrollPerga(void);
int __cdecl main_RunFrameLoop(int, unsigned int);
void __cdecl d2_DestroyScrollPerga(void);

/* Corresponding TL routine is d2_ShowHistoryScrollDialog. */
/* ADDRESS: GOLD 0x004b36d0 */
void __cdecl d2_ShowHistoryScrollDialog(int arg)
{
    char text[0x1fb8], name[0x100];
    int h, w;

    memset(name, 0, sizeof(name));
    memset(text, 0, sizeof(text));
    if (hst_ReadNextChronicleEntry((int)name, text, arg) != 1) return;
    h = d2_CreateScrollPerga();
    d2_SetOverlayAnimation(0, 0);
    d2_SetForm(h, 1);
    w = d2_CurrentWindowId;
    d2_SetForm(h, 2);
    io_AppendText((char*)0x10b0);
    d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
    *(int*)(0xf8f384+w*0x3c4) = 0x18;
    d2_SetForm(h, 1);
    io_AppendText((char*)0x601f5c, text);
    d2_SetForm(h, 3);
    io_AppendText((char*)0x601f50, name);
    d2_DialogButtonAction = -1;
    do {
        d2_UpdateScrollPerga();
        if (d2_DialogButtonAction == 0) {
            memset(text, 0, sizeof(text));
            memset(name, 0, sizeof(name));
            if (hst_ReadNextChronicleEntry((int)name, text, arg) != 1) d2_DialogCloseRequested = 1;
            else {
                d2_SetForm(h, 2);
                io_AppendText((char*)0x10b0);
                d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
                *(int*)(0xf8f384+w*0x3c4) = 0x18;
                d2_SetForm(h, 1);
                io_AppendText((char*)0x601f5c, text);
                *(int*)(*(int*)0x6ed980+0x248) = 0;
                *(unsigned char*)(*(int*)0x6ed980+0x260) = 2;
                d2_SetForm(h, 3);
                io_AppendText((char*)0x601f50, name);
            }
        }
    } while (main_RunFrameLoop((int)d2_ShowHistoryScrollDialog, 0x66087) != 0);
    d2_DestroyScrollPerga();
}
#endif
