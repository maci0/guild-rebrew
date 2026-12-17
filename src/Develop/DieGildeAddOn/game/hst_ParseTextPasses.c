#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_gui.h"
int hst_ParseText_Fake_2nd_Pass(int, int);

/* ADDRESS: GOLDTL 0x004b2dd0 */
/* ADDRESS: GOLDDETL 0x004a10f0 */
int hst_ParseTextPasses(int output_text, int cursor, int parse_commandline)
{
	if (hst_ParseText_Fake_1st_Pass((char*) output_text, cursor + 1) == 0) {
		return 0;
	}
	cursor += 2;
	if (hst_ParseText_Fake_2nd_Pass(output_text, cursor) == 0) {
		return 0;
	}
	if (parse_commandline != 0) {
		hst_ParseCommandline_2nd_Pass(cursor);
	}
	return 1;
}
#if defined(REBREW_GOLD)
#include <string.h>

int hst_ReadNextChronicleEntry(int, char*, int);
int d2_CreateScrollPerga(void);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddWindowScrollButtons(int, int, int, int, int);
void d2_UpdateScrollPerga(void);
int main_RunFrameLoop(int, unsigned int);
void d2_DestroyScrollPerga(void);

/* Corresponding TL routine is d2_ShowHistoryScrollDialog. */
/* ADDRESS: GOLD 0x004b36d0 */
void d2_ShowHistoryScrollDialog(int arg)
{
	int h;
	int w;
	int* volatile q;
	char name[0x100], text[0x1fb8];
	volatile char* p;
	volatile int sz;

	p = name;
	sz = sizeof(name);
	memset((void*) p, 0, sz);
	p = text;
	sz = sizeof(text);
	memset((void*) p, 0, sz);
	if (hst_ReadNextChronicleEntry((int) name, text, arg) == 1) {
		h = d2_CreateScrollPerga();
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(h, 1);
		w = d2_CurrentWindowId;
		d2_SetForm(h, 2);
		io_AppendText((char*) 0x10b0);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
		q = (int*) (0xf8f384 + w * 0x3c4);
		*q = 0x18;
		d2_SetForm(h, 1);
		io_AppendText((char*) 0x601f5c, text);
		d2_SetForm(h, 3);
		io_AppendText((char*) 0x601f50, name);
		d2_DialogButtonAction = -1;
		do {
			d2_UpdateScrollPerga();
			if (d2_DialogButtonAction == 0) {
				p = text;
				sz = sizeof(text);
				memset((void*) p, 0, sz);
				p = name;
				sz = sizeof(name);
				memset((void*) p, 0, sz);
				if (hst_ReadNextChronicleEntry((int) name, text, arg) != 1) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetForm(h, 2);
					io_AppendText((char*) 0x10b0);
					d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
					*q = 0x18;
					d2_SetForm(h, 1);
					io_AppendText((char*) 0x601f5c, text);
					{
						extern char* d2_CurrentWindow;
						*(int*) (d2_CurrentWindow + 0x248) = 0;
						*(unsigned char*) (d2_CurrentWindow + 0x260) = 2;
					}
					d2_SetForm(h, 3);
					io_AppendText((char*) 0x601f50, name);
				}
			}
		} while (main_RunFrameLoop((int) d2_ShowHistoryScrollDialog, 0x66087) != 0);
		d2_DestroyScrollPerga();
	}
}
#endif
