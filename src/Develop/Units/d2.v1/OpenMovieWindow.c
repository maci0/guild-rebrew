/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>
/* clang-format on */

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

/* MSVC keeps the native prototypes; clang-tidy reads the SDK declarations. */
#ifndef __clang__
__declspec(dllimport) int __stdcall IsWindow(void*);
__declspec(dllimport) int __stdcall GetClientRect(void*, MOVIE_RECT*);
#endif
__declspec(dllimport) int __stdcall MultiByteToWideChar(
	unsigned int,
	unsigned long,
	const char*,
	int,
	unsigned short*,
	int
);
#ifndef __clang__
__declspec(dllimport) HCURSOR __stdcall LoadCursorA(void*, const char*);
__declspec(dllimport) short __stdcall RegisterClassExA(const void*);
__declspec(dllimport) HWND __stdcall CreateWindowExA(
	unsigned long,
	const char*,
	const char*,
	unsigned long,
	int,
	int,
	int,
	int,
	void*,
	void*,
	void*,
	void*
);
#endif
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall ShowCursor(int);
#ifndef __clang__
extern __declspec(dllimport) long __stdcall CoCreateInstance(void*, void*, unsigned long, void*, void**);
#endif

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_empty[];

LRESULT CALLBACK VideoWindowProc(HWND, UINT, WPARAM, LPARAM);
char* AllocVideoListNode(void);
void FreeVideoListNode(char*);

/* Creates the MOVIEWNDCLASS movie window for a file, opens the DirectShow
   filter graph on it and returns the movie client id, or 0 on failure. */
extern const GUID IID_IBasicVideo;
extern const GUID IID_IBasicAudio;
extern const GUID IID_IGraphBuilder;
extern const GUID IID_IVideoWindow;
extern const GUID IID_IMediaEventEx;
extern const GUID IID_IMediaControl;
extern const GUID CLSID_FilterGraph;
#define ADDR_66F900 ((int) &IID_IBasicVideo)
#define ADDR_66F920 ((int) &IID_IBasicAudio)
#define ADDR_66F230 ((int) &IID_IGraphBuilder)
#define ADDR_66F910 ((int) &IID_IVideoWindow)
#define ADDR_66F940 ((int) &IID_IMediaEventEx)
#define ADDR_66F960 ((int) &IID_IMediaControl)
#define ADDR_6707A0 ((int) &CLSID_FilterGraph)

/* SIZE 0x148 */
typedef struct {
	char f_0[8];
	int id;
	int flags;
	char name[0x104];
	void* hwnd;
	int f_118;
	Com* com[11]; /* interface pointers, 0x11c..0x144 */
} MovieClient;

#define VCOM(off) (v->com[((off) - 0x11c) / 4])
#define VCOM_QUERY(off, iid, out)                                                                                      \
	((*(long(__stdcall**)(Com*, void*, void**)) VCOM(off)->vt)(VCOM(off), (void*) (iid), (void**) &VCOM(out)))
#define VIDEO_FAIL()                                                                                                   \
	ReleaseVideoInterfaces((char*) v);                                                                                 \
	FreeVideoListNode((char*) v);                                                                                      \
	return 0
/* ADDRESS: GOLDTL 0x0041e680 */
/* ADDRESS: GOLD 0x00422dc0 */
/* ADDRESS: GOLDDE 0x00422dc0 */
/* ADDRESS: GOLDDETL 0x0041c0b0 */
int OpenMovieWindow(char* name, void* hwnd, void* inst, int x, int y, int w, int h, int flags)
{
	FILE* fp;
	MovieClient* v;
	MOVIE_RECT rc;
	int vw;
	int vh;
	MOVIE_RECT client;
	int scaled;
	int result;
	WNDCLASSEXA wc;
	char msg[0x100];
	unsigned short wname[0x105];

	result = 0;
	fp = fopen(name, "rb");
	if (fp != 0) {
		fclose(fp);
		if (hwnd == 0) {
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
			v = (MovieClient*) AllocVideoListNode();
			if (v != 0) {
				strcpy(v->name, name);
				v->hwnd = hwnd;
				v->flags = flags;
				if (CoCreateInstance((void*) ADDR_6707A0, 0, 1, (void*) ADDR_66F230, (void**) &VCOM(0x11c)) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ADDR_66F900, 0x128) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ADDR_66F920, 0x12c) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ADDR_66F960, 0x120) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ADDR_66F940, 0x124) < 0) {
					VIDEO_FAIL();
				}
				MultiByteToWideChar(0, 2, name, strlen(name) + 1, wname, 0x104);
				if ((*(long(__stdcall**)(Com*, void*, void*))(VCOM(0x11c)->vt + 0x34 / 4))(VCOM(0x11c), wname, 0) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ADDR_66F910, 0x130) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, void*))(VCOM(0x130)->vt + 0x74 / 4))(VCOM(0x130), v->hwnd) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, int))(VCOM(0x130)->vt + 0x24 / 4))(VCOM(0x130), 0x40000000) < 0) {
					VIDEO_FAIL();
				}
				if (flags & 2) {
					GetClientRect(hwnd, (void*) &rc);
					if (flags & 4) {
						if ((*(long(__stdcall**)(Com*, int*, int*))(VCOM(0x128)->vt + 0x88 / 4))(
								VCOM(0x128),
								&vw,
								&vh
							) < 0) {
							VIDEO_FAIL();
						}
						scaled = (double) ((rc.right - rc.left) * vh) / (double) vw;
						rc.top = ((rc.bottom - rc.top) >> 1) - (scaled >> 1);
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
							GetClientRect(hwnd, (void*) &client);
							rc.left = ((client.right - client.left) >> 1) - ((rc.right - rc.left) >> 1);
							rc.top = ((client.bottom - client.top) >> 1) - ((rc.bottom - rc.top) >> 1);
						}
					}
					else {
						if ((*(long(__stdcall**)(Com*, int*, int*))(VCOM(0x128)->vt + 0x88 / 4))(
								VCOM(0x128),
								&vw,
								&vh
							) < 0) {
							VIDEO_FAIL();
						}
						h = (double) (w * vh) / (double) vw;
						if (flags & 1) {
							GetClientRect(hwnd, (void*) &client);
							rc.left = ((client.right - client.left) >> 1) - (w >> 1);
							rc.top = ((client.bottom - client.top) >> 1) - (h >> 1);
							rc.right = rc.left + w;
							rc.bottom = rc.top + h;
						}
						else {
							rc.left = x;
							rc.top = y;
							rc.right = x + w;
							rc.bottom = y + h;
						}
					}
				}
				else {
					GetClientRect(hwnd, (void*) &rc);
					if ((*(long(__stdcall**)(Com*, int*, int*))(VCOM(0x128)->vt + 0x88 / 4))(VCOM(0x128), &vw, &vh) <
						0) {
						VIDEO_FAIL();
					}
					rc.left = ((rc.right - rc.left) >> 1) - (vw >> 1);
					rc.top = ((rc.bottom - rc.top) >> 1) - (vh >> 1);
					rc.right = rc.left + vw;
					rc.bottom = rc.top + vh;
				}
				if ((*(long(__stdcall**)(Com*, int, int, int, int))(VCOM(0x130)->vt + 0x9c / 4))(
						VCOM(0x130),
						rc.left,
						rc.top,
						rc.right - rc.left,
						rc.bottom - rc.top
					) < 0) {
					VIDEO_FAIL();
				}
				v->id = main_NextVideoId;
				result = main_NextVideoId++;
				if (flags & 8) {
					(*(long(__stdcall**)(Com*, void*, int, int))(VCOM(0x124)->vt + 0x34 / 4))(
						VCOM(0x124),
						hwnd,
						0x9021,
						result
					);
				}
				(*(long(__stdcall**)(Com*, int))(VCOM(0x130)->vt + 0x94 / 4))(VCOM(0x130), -1);
				(*(long(__stdcall**)(Com*, int))(VCOM(0x130)->vt + 0x44 / 4))(VCOM(0x130), 0);
			}
		}
		else {
			sprintf(msg, "hwnd ung\xfcltig !\nfilename: %s\nHWND:%d", name, hwnd);
		}
	}
	return result;
}
