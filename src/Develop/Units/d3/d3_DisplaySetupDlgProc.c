/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <windows.h>
#include "Develop/Units/d3/display_adapter_info.h"
extern DISPLAY_ADAPTER_INFO* d3_DisplayAdapterTable;
/* clang-format on */
extern char str_i_x_i_x_i_s[18];
extern char str_s_s_i_i_i_i[20];
extern char d3_DisplaySetupAdapterCombo[];
extern int d3_DisplaySetupLastAdapter;
extern unsigned char d3_WindowedModeFlag;
typedef struct {
	int a;
	int b;
	int c;
} T41b1c0;

typedef struct {
	unsigned long d1;
	unsigned short d2;
	unsigned short d3;
	unsigned char d4[8];
} Guid;

T41b1c0* d3_GetFormatName(int a1);
int d3_GetFormatBpp(int a1, int a2);
char* d3_FormatGuid(Guid* g, char* out);
char* d3_FormatDisplayMode(int* v, char* buf);
int sprintf(char* buf, const char* fmt, ...);

/* Dialog procedure for the spionage message box: WM_INITDIALOG fills the
 * entries of the 0x508-stride table, WM_COMMAND rebuilds the selected row,
 * WM_CLOSE saves the chosen columns. Native extent 0x41adc0..0x41b1b4. */
extern HWND d3_DisplaySetupModeCombo;
extern unsigned int d3_DisplayAdapterCount;
extern char str_d8_vesa[8];
/* ADDRESS: GOLDTL 0x0041adc0 */
/* ADDRESS: GOLDDETL 0x00418b00 */
int CALLBACK d3_DisplaySetupDlgProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	unsigned int i;
	char buf[0x104];
	char text[0x200];
	int r;
	int h;
	int v;
	char* row;

	switch (msg) {
	case 0x111:
		switch (wparam & 0xffff) {
		case 0x66:
			h = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x147, 0, 0);
			if (h == d3_DisplaySetupLastAdapter) {
				return 1;
			}
			d3_DisplaySetupLastAdapter = h;
			SendMessageA(d3_DisplaySetupModeCombo, 0x14b, 0, 0);
			h = h * 0x508;
			for (i = 0; i < *(unsigned int*) (*(char**) &d3_DisplayAdapterTable + h + 0x500); i++) {
				v = d3_GetFormatBpp(
					*(int*) (*(char**) &d3_DisplayAdapterTable + h + i * 0x10 + 0xc),
					(int) d3_GetFormatName(*(int*) (*(char**) &d3_DisplayAdapterTable + h + i * 0x10 + 0xc))
				);
				sprintf(
					text,
					str_i_x_i_x_i_s,
					*(int*) (*(char**) &d3_DisplayAdapterTable + h + i * 0x10),
					*(int*) (*(char**) &d3_DisplayAdapterTable + h + i * 0x10 + 4),
					v
				);
				v = (int) SendMessageA(d3_DisplaySetupModeCombo, 0x143, 0, (LPARAM) text);
				SendMessageA(
					d3_DisplaySetupModeCombo,
					0x151,
					v,
					*(int*) (*(char**) &d3_DisplayAdapterTable + h + 0x504) + i * 0x10
				);
			}
			SendMessageA(d3_DisplaySetupModeCombo, 0x14e, 0, 0);
			return 1;
		case 1:
			PostMessageA(hwnd, 0x10, 0, 0);
			return 1;
		}
	/* default sits here in the reference: it is emitted as the shared
	 * return-0 block between the wparam dispatch and the 0x66 body. */
	default:
		return 0;
	case 0x110:
		*(HWND*) d3_DisplaySetupAdapterCombo = GetDlgItem(hwnd, 0x66);
		d3_DisplaySetupModeCombo = GetDlgItem(hwnd, 0x67);
		SetWindowTextA(hwnd, *(char**) ((char*) txt_TextEntries + 0xe1fc));
		SetDlgItemTextA(hwnd, 0x68, *(char**) ((char*) txt_TextEntries + 0xe200));
		SetDlgItemTextA(hwnd, 0x69, *(char**) ((char*) txt_TextEntries + 0xe208));
		while (ShowCursor(1) < 1) {
		}
		SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x14b, 0, 0);
		for (i = 0; i < d3_DisplayAdapterCount; i++) {
			row = (*(char**) &d3_DisplayAdapterTable + i * 0x508);
			v = *(unsigned short*) (row + 0x400);
			sprintf(
				text,
				str_s_s_i_i_i_i,
				row + 0x200,
				row,
				*(unsigned short*) (row + 0x406),
				*(unsigned short*) (row + 0x404),
				*(unsigned short*) (row + 0x402),
				v
			);
			v = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x143, 0, (LPARAM) text);
			r = (int) (*(char**) &d3_DisplayAdapterTable + i * 0x508 + 0x418);
			SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x151, v, (LPARAM) r);
		}
		SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x14e, 0, 0);
		if (d3_WindowedModeFlag != 0) {
			EnableWindow(d3_DisplaySetupModeCombo, 0);
			if (d3_DisplayAdapterCount <= 1) {
				PostMessageA(hwnd, 0x10, 0, 0);
			}
		}
		BringWindowToTop(hwnd);
		return 1;
	case 0x10:
		h = io_OpenRegistryKey(str_d8_vesa, 2);
		if (h != 0) {
			if ((r = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x147, 0, 0)) >= 0 &&
				(r = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x150, r, 0)) != 0 &&
				(r = (int) d3_FormatGuid((Guid*) r, buf)) != 0) {
				io_WriteRegistryString(h, (int) "d8_Guid", (char*) r);
			}
			if ((r = (int) SendMessageA(d3_DisplaySetupModeCombo, 0x147, 0, 0)) >= 0 &&
				(r = (int) SendMessageA(d3_DisplaySetupModeCombo, 0x150, r, 0)) != 0 &&
				(r = (int) d3_FormatDisplayMode((int*) r, buf)) != 0) {
				io_WriteRegistryString(h, (int) "d8_Mode", (char*) r);
			}
			io_CloseRegistryKey(h);
		}
		while (ShowCursor(0) > 0) {
		}
		EndDialog(hwnd, 0);
		return 1;
	}
}
