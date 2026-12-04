#include <windows.h>
extern char str_i_x_i_x_i_s[18];
extern char str_s_s_i_i_i_i[20];
extern char d3_DisplaySetupAdapterCombo[];
extern int g_6777a8;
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

int __cdecl io_OpenRegistryKey(const char* sub, int mode);
T41b1c0* __cdecl d3_GetFormatName(int a1);
int __cdecl d3_GetFormatBpp(int a1, int a2);
char* __cdecl d3_FormatGuid(Guid* g, char* out);
char* __cdecl d3_FormatDisplayMode(int* v, char* buf);
void __cdecl io_WriteRegistryString(int a1, int a2, char* a3);
void __cdecl io_CloseRegistryKey(int a);
int __cdecl sprintf(char* buf, char* fmt, ...);

/* Dialog procedure for the spionage message box: WM_INITDIALOG fills the
 * entries of the 0x508-stride table, WM_COMMAND rebuilds the selected row,
 * WM_CLOSE saves the chosen columns. Native extent 0x41adc0..0x41b1b4. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x418b00: addresses read from its body (D18) */
#define ADDR_6B5DD4 0x6a5000
#define ADDR_6B5DE8 0x6a5100
#define ADDR_677804 0x6a006a
#else
#define ADDR_6B5DD4 0x6b5dd4
#define ADDR_6B5DE8 0x6b5de8
#define ADDR_677804 0x677804
#endif
/* ADDRESS: GOLDTL 0x0041adc0 */
/* ADDRESS: GOLDDE 0x00418b00 */
int __stdcall d3_DisplaySetupDlgProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	unsigned int i;
	char buf[0x100];
	char text[0x200];
	int r;
	int h;
	int v;
	char* row;
	char* rows;

	switch (msg) {
	case 0x111:
		switch (wparam & 0xffff) {
		case 0x66:
			r = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x147, 0, 0);
			if (r == g_6777a8) {
				return 1;
			}
			g_6777a8 = r;
			SendMessageA(*(HWND*) ADDR_6B5DD4, 0x14b, 0, 0);
			rows = (*(char**) 0x6b5dd0 + r * 0x508);
			for (i = 0; i < *(unsigned int*) (rows + 0x500); i++) {
				row = (char*) (*(int*) (rows + 0x504) + i * 0x10);
				v = d3_GetFormatBpp(*(int*) (row + 0xc), (int) d3_GetFormatName(*(int*) (row + 0xc)));
				sprintf(text, str_i_x_i_x_i_s, *(int*) row, *(int*) (row + 4), v);
				v = (int) SendMessageA(*(HWND*) ADDR_6B5DD4, 0x143, 0, (LPARAM) text);
				SendMessageA(*(HWND*) ADDR_6B5DD4, 0x151, v,
				    *(int*) (rows + 0x504) + i * 0x10);
			}
			SendMessageA(*(HWND*) ADDR_6B5DD4, 0x14e, 0, 0);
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
		*(HWND*) ADDR_6B5DD4 = GetDlgItem(hwnd, 0x67);
		SetWindowTextA(hwnd, *(char**) 0x14b351c);
		SetDlgItemTextA(hwnd, 0x68, *(char**) 0x14b3520);
		SetDlgItemTextA(hwnd, 0x69, *(char**) 0x14b3528);
		while (ShowCursor(1) < 1) {
		}
		SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x14b, 0, 0);
		for (i = 0; i < *(unsigned int*) ADDR_6B5DE8; i++) {
			row = (*(char**) 0x6b5dd0 + i * 0x508);
			sprintf(text, str_s_s_i_i_i_i, row + 0x200, row,
			    *(unsigned short*) (row + 0x406), *(unsigned short*) (row + 0x404),
			    *(unsigned short*) (row + 0x402), *(unsigned short*) (row + 0x400));
			v = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x143, 0, (LPARAM) text);
			SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x151, v, (LPARAM) (*(char**) 0x6b5dd0 + i * 0x508 + 0x418));
		}
		SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x14e, 0, 0);
		if (d3_WindowedModeFlag != 0) {
			EnableWindow(*(HWND*) ADDR_6B5DD4, 0);
			if (*(unsigned int*) ADDR_6B5DE8 <= 1) {
				PostMessageA(hwnd, 0x10, 0, 0);
			}
		}
		BringWindowToTop(hwnd);
		return 1;
	case 0x10:
		h = io_OpenRegistryKey((char*) ADDR_677804, 2);
		if (h != 0) {
			r = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x147, 0, 0);
			if (r >= 0) {
				r = (int) SendMessageA(*(HWND*) d3_DisplaySetupAdapterCombo, 0x150, r, 0);
				if (r != 0) {
					r = (int) d3_FormatGuid((Guid*) r, buf);
					if (r != 0) {
						io_WriteRegistryString(h, 0x6777fc, (char*) r);
					}
				}
			}
			r = (int) SendMessageA(*(HWND*) ADDR_6B5DD4, 0x147, 0, 0);
			if (r >= 0) {
				r = (int) SendMessageA(*(HWND*) ADDR_6B5DD4, 0x150, r, 0);
				if (r != 0) {
					r = (int) d3_FormatDisplayMode((int*) r, buf);
					if (r != 0) {
						io_WriteRegistryString(h, 0x6777f4, (char*) r);
					}
				}
			}
			io_CloseRegistryKey(h);
		}
		while (ShowCursor(0) > 0) {
		}
		EndDialog(hwnd, 0);
		return 1;
	}
}
