#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>
extern char str_hwnd_ungueltig_filename_s_HWND_d[37];

typedef struct Com Com;

/* SIZE 0x4 */
struct Com {
	int* vt;
};

/* SIZE 0x10 */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} MOVIE_RECT;

__declspec(dllimport) int __stdcall IsWindow(void*);
__declspec(dllimport) int __stdcall GetClientRect(void*, MOVIE_RECT*);
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int, unsigned long, const char*, int, unsigned short*, int);
__declspec(dllimport) HCURSOR __stdcall LoadCursorA(void*, const char*);
__declspec(dllimport) short __stdcall RegisterClassExA(const void*);
__declspec(dllimport) HWND __stdcall CreateWindowExA(unsigned long, const char*, const char*, unsigned long, int, int, int, int, void*, void*, void*, void*);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall ShowCursor(int);
extern __declspec(dllimport) long __stdcall CoCreateInstance(void*, void*, unsigned long, void*, void**);

extern short main_MovieWindowClassAtom;
extern int main_NextVideoId;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_empty[];

LRESULT CALLBACK VideoWindowProc(HWND, UINT, WPARAM, LPARAM);
char* AllocVideoListNode(void);
void FreeVideoListNode(char*);

/* Creates the MOVIEWNDCLASS movie window for a file, opens the DirectShow
   filter graph on it and returns the movie client id, or 0 on failure. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x41c0b0: addresses read from its body (D18) */
#define ADDR_66F900 0x61cc70
#define ADDR_66F920 0x61cc90
#else
#define ADDR_66F900 0x66f900
#define ADDR_66F920 0x66f920
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x41c0b0: paired native operands (D18) */
#define ADDR_66F230 0x61cc60
#define ADDR_66F910 0x61cc80
#define ADDR_66F940 0x61cca0
#define ADDR_66F960 0x61ccb0
#define ADDR_6707A0 0x61ccc0
#else
#define ADDR_66F230 0x66f230
#define ADDR_66F910 0x66f910
#define ADDR_66F940 0x66f940
#define ADDR_66F960 0x66f960
#define ADDR_6707A0 0x6707a0
#endif
/* ADDRESS: GOLDTL 0x0041e680 */
/* ADDRESS: GOLDDE 0x0041c0b0 */
int OpenMovieWindow(char* name, void* hwnd, void* inst, int x, int y, int w, int h, int flags)
{
	int result;
	WNDCLASSEXA wc;
	FILE* fp;
	char* v;
	Com* filter;
	Com* graph;
	Com* window;
	Com* event;
	MOVIE_RECT rc;
	MOVIE_RECT client;
	int scaled;
	long res;
	int vw;
	int vh;
	Com** pgraph;
	Com** pbasic;
	Com** pwindow;
	Com** pevent;
	unsigned short wname[0x104];
	char msg[0x100];

	result = 0;
	fp = fopen(name, (char*) str_rb);
	if (fp != (FILE*) 0) {
		fclose(fp);
		if (hwnd == (void*) 0) {
			if (main_MovieWindowClassAtom == 0) {
				memset((char*) &wc + 4, 0, 0x2c);
				wc.cbSize = 0x30;

				wc.hbrBackground = 0;

				wc.hCursor = LoadCursorA((void*) 0, (const char*) 0x7f00);

				wc.lpfnWndProc = VideoWindowProc;

				wc.lpszClassName = "MOVIEWNDCLASS";

				wc.hInstance = (HINSTANCE) inst;

				main_MovieWindowClassAtom = RegisterClassExA(&wc);
			}
			if (flags & 0x80) {
				hwnd = CreateWindowExA(
					8,
					"MOVIEWNDCLASS",
					str_empty,
					0x86000000,
					0,
					0,
					GetSystemMetrics(0),
					GetSystemMetrics(1),
					0,
					0,
					inst,
					0
				);
				ShowCursor(0);
			}
			else {
				hwnd = CreateWindowExA(
					8,
					"MOVIEWNDCLASS",
					str_empty,
					0xcf0000,
					0x80000000,
					0x80000000,
					0x80000000,
					0x80000000,
					0,
					0,
					inst,
					0
				);
			}
			flags |= 0x100;
		}
		if (IsWindow(hwnd)) {
			v = AllocVideoListNode();
			if (v != (char*) 0) {
				{
					char* src;
					int offset;
					char c;
					offset = (v + 0x10) - name;
					src = name;
					do {
						c = *src;
						src[offset] = c;
						src++;
					} while (c);
				}
				pgraph = (Com**) (v + 0x11c);
				*(void**) (v + 0x114) = hwnd;
				*(int*) (v + 0xc) = flags;
				res = CoCreateInstance((void*) ADDR_6707A0, 0, 1, (void*) ADDR_66F230, (void**) pgraph);
				if (res < 0) {
					goto fail;
				}
				pbasic = (Com**) (v + 0x128);
				filter = *pgraph;
				if ((*(long(__stdcall**)(Com*, void*, void**)
					) filter->vt)(filter, (void*) ADDR_66F900, (void**) pbasic) < 0) {
					goto fail;
				}
				filter = *pgraph;
				if ((*(long(__stdcall**)(Com*, void*, void**)
					) filter->vt)(filter, (void*) ADDR_66F920, (void**) (v + 0x12c)) < 0) {
					goto fail;
				}
				filter = *pgraph;
				if ((*(long(__stdcall**)(Com*, void*, void**)
					) filter->vt)(filter, (void*) ADDR_66F960, (void**) (v + 0x120)) < 0) {
					goto fail;
				}
				filter = *pgraph;
				pevent = (Com**) (v + 0x124);
				if ((*(long(__stdcall**)(Com*, void*, void**)
					) filter->vt)(filter, (void*) ADDR_66F940, (void**) pevent) < 0) {
					goto fail;
				}
				MultiByteToWideChar(0, 2, name, (int) strlen(name) + 1, wname, 0x104);
				filter = *(Com**) (v + 0x11c);
				if ((*(long(__stdcall**)(Com*, void*, void*))(filter->vt + 0x34 / 4))(filter, wname, 0) < 0) {
					goto fail;
				}
				graph = *pgraph;
				pwindow = (Com**) (v + 0x130);
				if ((*(long(__stdcall**)(Com*, void*, void**)
					) graph->vt)(graph, (void*) ADDR_66F910, (void**) pwindow) < 0) {
					goto fail;
				}
				if ((*(long(__stdcall**)(Com*, void*))((*pwindow)->vt + 0x74 / 4))(*pwindow, *(void**) (v + 0x114)) <
					0) {
					goto fail;
				}
				if ((*(long(__stdcall**)(Com*, int))((*pwindow)->vt + 0x24 / 4))(*pwindow, 0x40000000) < 0) {
					goto fail;
				}
				if (flags & 2) {
					GetClientRect(hwnd, &rc);
					if (flags & 4) {
						filter = *pbasic;
						if ((*(long(__stdcall**)(Com*, int*, int*))(filter->vt + 0x88 / 4))(filter, &vw, &vh) < 0) {
							goto fail;
						}
						scaled = ((double) ((rc.right - rc.left) * vh) / (double) vw);
						rc.top = (rc.bottom - rc.top >> 1) - (scaled >> 1);
						rc.bottom = scaled + rc.top;
					}
				}
				else if (w != 0 && h != 0) {
					if (!(flags & 4)) {
						rc.left = x;
						rc.top = y;
						rc.right = x + w;
						rc.bottom = y + h;
						if (flags & 1) {
							GetClientRect(hwnd, &client);
							rc.left = (client.right - client.left >> 1) - (rc.right - rc.left >> 1);
							rc.top = (client.bottom - client.top >> 1) - (rc.bottom - rc.top >> 1);
						}
					}
					else {
						filter = *pbasic;
						if ((*(long(__stdcall**)(Com*, int*, int*))(filter->vt + 0x88 / 4))(filter, &vw, &vh) < 0) {
							goto fail;
						}
						scaled = ((double) (w * vh) / (double) vw);
						if (flags & 1) {
							GetClientRect(hwnd, &client);
							rc.left = (client.right - client.left >> 1) - (w >> 1);
							rc.top = (client.bottom - client.top >> 1) - (scaled >> 1);
							rc.right = w + rc.left;
							rc.bottom = scaled + rc.top;
						}
						else {
							rc.left = x;
							rc.top = y;
							rc.right = x + w;
							rc.bottom = y + scaled;
						}
					}
				}
				else {
					GetClientRect(hwnd, &rc);
					filter = *pbasic;
					if ((*(long(__stdcall**)(Com*, int*, int*))(filter->vt + 0x88 / 4))(filter, &vw, &vh) < 0) {
						goto fail;
					}
					rc.left = (rc.right - rc.left >> 1) - (vw >> 1);
					rc.top = (rc.bottom - rc.top >> 1) - (vh >> 1);
					rc.right = rc.left + vw;
					rc.bottom = rc.top + vh;
				}
				window = *(Com**) (v + 0x130);
				if ((*(long(__stdcall**)(Com*, int, int, int, int))(window->vt + 0x9c / 4))(
						window,
						rc.left,
						rc.top,
						rc.right - rc.left,
						rc.bottom - rc.top
					) < 0) {
					goto fail;
				}
				*(int*) (v + 8) = main_NextVideoId;
				result = main_NextVideoId++;
				if (flags & 8) {
					event = *pevent;
					(*(long(__stdcall**)(Com*, void*, int, int))(event->vt + 0x34 / 4))(event, hwnd, 0x9021, result);
				}
				(*(long(__stdcall**)(Com*, int))(window->vt + 0x94 / 4))(window, -1);
				(*(long(__stdcall**)(Com*, int))(window->vt + 0x44 / 4))(window, 0);
				return result;
			}
		}
		else {
			sprintf(msg, str_hwnd_ungueltig_filename_s_HWND_d, name, hwnd);
		}
	}
	return result;

fail:
	ReleaseVideoInterfaces(v);
	FreeVideoListNode(v);
	return 0;
}
