/* clang-format off */
#define BringWindowToTop BringWindowToTop_in_header
#define CoCreateInstance CoCreateInstance_in_header
#define CoInitialize CoInitialize_in_header
#define CoUninitialize CoUninitialize_in_header
#define CreateWindowExA CreateWindowExA_in_header
#define DispatchMessageA DispatchMessageA_in_header
#define GetClientRect GetClientRect_in_header
#define GetMessageA GetMessageA_in_header
#define GetSystemMetrics GetSystemMetrics_in_header
#define IsWindow IsWindow_in_header
#define LoadCursorA LoadCursorA_in_header
#define MultiByteToWideChar MultiByteToWideChar_in_header
#define PeekMessageA PeekMessageA_in_header
#define RegisterClassExA RegisterClassExA_in_header
#define SetWindowPos SetWindowPos_in_header
#define ShowCursor ShowCursor_in_header
#define ShowWindow ShowWindow_in_header
#define Sleep Sleep_in_header
#define TranslateMessage TranslateMessage_in_header
#define UpdateWindow UpdateWindow_in_header
#include <stdlib.h>
#include "Units/units_storage.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdio.h>
#include <string.h>
#include "Develop/Units/d2.v1/video_list_node.h"
#include <windows.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
/* Canonical video-list head (4B ptr: GOLD 0x6323a4, GOLDTL 0x6b6f84, GOLDDETL 0x6602a4). */
struct Node;
extern struct Node* tp_VideoListHead;
#undef BringWindowToTop
#undef CoCreateInstance
#undef CoInitialize
#undef CoUninitialize
#undef CreateWindowExA
#undef DispatchMessageA
#undef GetClientRect
#undef GetMessageA
#undef GetSystemMetrics
#undef IsWindow
#undef LoadCursorA
#undef MultiByteToWideChar
#undef PeekMessageA
#undef RegisterClassExA
#undef SetWindowPos
#undef ShowCursor
#undef ShowWindow
#undef Sleep
#undef TranslateMessage
#undef UpdateWindow
/* clang-format on */

#define VCOM_QUERY(source, iid, out)                                                                                   \
	((*(long(__stdcall**)(Com*, void*, void**))                                                                        \
		   v->interfaces.source->vt)(v->interfaces.source, (void*) (iid), (void**) &v->interfaces.out))
#define VIDEO_FAIL()                                                                                                   \
	ReleaseVideoInterfaces((char*) v);                                                                                 \
	FreeVideoListNode((struct Node*) v);                                                                               \
	return 0

typedef struct VIDEO_CONTROL VIDEO_CONTROL;

/* SIZE 0x28 */
typedef struct {
	void* fn[10];
} VIDEO_CONTROL_VTBL;

struct VIDEO_CONTROL {
	VIDEO_CONTROL_VTBL* vt;
};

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

typedef struct MOVIE_INTERFACES {
	Com* filter_graph;         /* +0x11c in the video node */
	Com* media_control;        /* +0x120 in the video node */
	Com* media_event;          /* +0x124 in the video node */
	Com* basic_video;          /* +0x128 in the video node */
	Com* basic_audio;          /* +0x12c in the video node */
	Com* video_window;         /* +0x130 in the video node */
	Com* overlay_mixer;        /* +0x134 in the video node */
	Com* direct_draw;          /* +0x138 in the video node */
	Com* direct_draw7;         /* +0x13c in the video node */
	Com* direct_draw_surface;  /* +0x140 in the video node */
	Com* direct_draw_surface7; /* +0x144 in the video node */
} MOVIE_INTERFACES;

/* SIZE 0x148 */
typedef struct {
	char f_0[8];
	int id;
	int flags;
	char name[0x104];
	void* hwnd;
	int f_118;
	MOVIE_INTERFACES interfaces;
} MovieClient;

#if !defined(REBREW_GOLD)
/* SIZE 0x10 */
typedef struct {
	int left;
	int top;
	int right;
	int bottom;
} VIDEO_RECT;

/* SIZE 0x148 */
typedef struct {
	void* next;
	void* prev;
	int id;
	int flags;
	char name[0x104];
	void* hwnd;
	int unk_118;
	MOVIE_INTERFACES interfaces;
} VideoClient;

typedef struct VIDEO_WIN_FS_GET_IFACE VIDEO_WIN_FS_GET_IFACE;

/* SIZE 0x4 */
struct VIDEO_WIN_FS_GET_IFACE {
	int(__stdcall** vt)(VIDEO_WIN_FS_GET_IFACE*, int*);
};

typedef struct VIDEO_WIN_FS_SET_IFACE VIDEO_WIN_FS_SET_IFACE;

/* SIZE 0x4 */
struct VIDEO_WIN_FS_SET_IFACE {
	int(__stdcall** vt)(VIDEO_WIN_FS_SET_IFACE*, int);
};

#endif
struct VIDEO_CTRL_OBJ;

/* SIZE 0x20 */
struct VIDEO_CTRL_VTBL {
	char pad0[0x1c];
	long(__stdcall* Run)(struct VIDEO_CTRL_OBJ*);
};

/* SIZE 0x4 */
struct VIDEO_CTRL_OBJ {
	struct VIDEO_CTRL_VTBL* vtbl;
};

/* SIZE 0x1c */
struct VIDEO_PUMP_MSG {
	void* hwnd;
	unsigned int message;
	unsigned int wParam;
	long lParam;
	unsigned long time;
	long x;
	long y;
};

#if !defined(REBREW_GOLD)
typedef int(__stdcall* VIDEO_PAUSE_FN)(int*);

typedef int(__stdcall* VIDEO_STOP_FN)(void*);

typedef struct Snd Snd;

/* SIZE 0x20 */
typedef struct {
	void* m[7];
	long(__stdcall* SetVolume)(Snd* self, long vol);
} SndVtbl;

/* SIZE 0x4 */
struct Snd {
	SndVtbl* vtbl;
};

#endif
typedef struct Events Events;

/* SIZE 0x34 */
typedef struct {
	void* m[8];
	long(__stdcall*
			 GetEvent)(Events* self, long* event_code, long* event_parameter_1, long* event_parameter_2, long timeout);
	void* m9[3];
	long(__stdcall* FreeEventParams)(Events* self, long event_code, long event_parameter_1, long event_parameter_2);
} EventsVtbl;

/* SIZE 0x4 */
struct Events {
	EventsVtbl* vtbl;
};

#if !defined(REBREW_GOLD)
typedef struct VIDEO_WIN_VIS_IFACE VIDEO_WIN_VIS_IFACE;

/* SIZE 0x4 */
struct VIDEO_WIN_VIS_IFACE {
	int(__stdcall** vt)(VIDEO_WIN_VIS_IFACE*, int);
};

struct VIDEO_WIN_OBJ;

/* SIZE 0xa4 */
struct VIDEO_WIN_VTBL {
	char pad0[0x88];
	long(__stdcall* GetVideoSize)(struct VIDEO_WIN_OBJ*, long*, long*);
	char pad8c[0x9c - 0x8c];
	long(__stdcall* SetWindowPosition)(struct VIDEO_WIN_OBJ*, long, long, long, long);
	long(__stdcall* GetWindowPosition)(struct VIDEO_WIN_OBJ*, long*, long*, long*, long*);
};

/* SIZE 0x4 */
struct VIDEO_WIN_OBJ {
	struct VIDEO_WIN_VTBL* vtbl;
};

/* SIZE 0x10 */
struct VIDEO_FIT_RECT {
	long left;
	long top;
	long right;
	long bottom;
};

#endif
struct VIDEO_COM;

/* SIZE 0xc */
struct VIDEO_COM_VTBL {
	long(__stdcall* QueryInterface)(struct VIDEO_COM*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct VIDEO_COM*);
	unsigned long(__stdcall* Release)(struct VIDEO_COM*);
};

/* SIZE 0x4 */
struct VIDEO_COM {
	struct VIDEO_COM_VTBL* vtbl;
};

typedef struct Node Node;

/* SIZE 0x8 */
struct Node {
	Node* next;
	Node* prev;
};

__declspec(dllimport) long __stdcall CoInitialize(void*);
__declspec(dllimport) void __stdcall CoUninitialize(void);
void FreeVideoListNode(struct Node*);
/* MSVC keeps the native prototypes; clang-tidy reads the SDK declarations. */
__declspec(dllimport) int __stdcall IsWindow(void*);
__declspec(dllimport) int __stdcall GetClientRect(void*, MOVIE_RECT*);
__declspec(dllimport) int __stdcall MultiByteToWideChar(
	unsigned int,
	unsigned long,
	const char*,
	int,
	unsigned short*,
	int
);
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
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall ShowCursor(int);
extern __declspec(dllimport) long __stdcall CoCreateInstance(void*, void*, unsigned long, void*, void**);
LRESULT CALLBACK VideoWindowProc(HWND, UINT, WPARAM, LPARAM);
/* Creates the MOVIEWNDCLASS movie window for a file, opens the DirectShow
   filter graph on it and returns the movie client id, or 0 on failure. */
extern const GUID IID_IBasicVideo;
extern const GUID IID_IBasicAudio;
extern const GUID IID_IGraphBuilder;
extern const GUID IID_IVideoWindow;
extern const GUID IID_IMediaEventEx;
extern const GUID IID_IMediaControl;
extern const GUID CLSID_FilterGraph;

#if !defined(REBREW_GOLD)
extern char CLSID_OverlayMixer[];
extern char IID_IDDrawExclModeVideo[];
extern char IID_IDirectDraw7[];
extern char IID_IDirectDrawSurface[];
extern char IID_IDirectDraw[];
extern long __stdcall DirectDrawCreateEx(void*, void**, void*, void*);
#endif
__declspec(dllimport) int __stdcall ShowWindow(void*, int);
__declspec(dllimport) int __stdcall BringWindowToTop(void*);
__declspec(dllimport) int __stdcall SetWindowPos(void*, void*, int, int, int, int, unsigned int);
__declspec(dllimport) int __stdcall UpdateWindow(void*);
__declspec(dllimport) int __stdcall PeekMessageA(
	struct VIDEO_PUMP_MSG*,
	void*,
	unsigned int,
	unsigned int,
	unsigned int
);
__declspec(dllimport) int __stdcall GetMessageA(struct VIDEO_PUMP_MSG*, void*, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall TranslateMessage(const struct VIDEO_PUMP_MSG*);
__declspec(dllimport) long __stdcall DispatchMessageA(const struct VIDEO_PUMP_MSG*);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
Node* AllocVideoListNode(void);
char* FindVideoByWindow(void* hwnd);

struct Node* tp_VideoListHead = 0;
MOVIE_STORAGE movie_Storage;

/* ADDRESS: GOLDTL 0x0041e530 */
/* ADDRESS: GOLD 0x00422c90 */
/* ADDRESS: GOLDDETL 0x0041bf80 */
/* ADDRESS: GOLDDE 0x00422c90 */
LRESULT CALLBACK VideoWindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
	VIDEO_LIST_NODE* video;
	int id;
	VIDEO_CONTROL* ctrl;
	long p1;
	long p2;

	switch (msg) {
	case WM_DESTROY:
		video = (VIDEO_LIST_NODE*) FindVideoByWindow(hwnd);
		if (video != 0) {
			CloseVideo(video->video_id);
		}
		break;
	case WM_KEYDOWN:
		if (wp == VK_SPACE || wp == VK_ESCAPE) {
			video = (VIDEO_LIST_NODE*) FindVideoByWindow(hwnd);
			if (video != 0) {
				ctrl = *(VIDEO_CONTROL**) (((char*) video) + 0x120);
				((void(__stdcall*)(VIDEO_CONTROL*)) ctrl->vt->fn[9])(ctrl);
				CloseVideo(video->video_id);
				DestroyWindow(hwnd);
				return 0;
			}
		}
		break;
	case 0x9021:
		id = lp;
		if (PollVideoEvents(id, &p1, &p2) == 1) {
			CloseVideo(id);
			DestroyWindow(hwnd);
			return 0;
		}
		break;
	default:
		return DefWindowProcA(hwnd, msg, wp, lp);
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0041e600 */
void main_InitVideoWindowNoop(void)
{
}

/* ADDRESS: GOLDTL 0x0041e610 */
void main_LeaveMovieStateUnchanged(void)
{
}

#endif
/* ADDRESS: GOLD 0x00422d60 */
/* ADDRESS: GOLDDE 0x00422d60 */
/* ADDRESS: GOLDTL 0x0041e620 */
/* ADDRESS: GOLDDETL 0x0041c050 */
int main_InitComMovieState(void)
{
	CoInitialize(0);
	movie_Storage.main_NextVideoId = 0x29a;
	movie_Storage.main_MovieWindowClassAtom = 0;
	return 1;
}

/* ADDRESS: GOLDTL 0x0041e650 */
/* ADDRESS: GOLDDETL 0x0041c080 */
/* ADDRESS: GOLDDE 0x00422d90 */
void ShutdownVideo(void)
{
	char* node;

	node = *(char**) &tp_VideoListHead;
	if (node != 0) {
		do {
			ReleaseVideoInterfaces(node);
			node = *(char**) &tp_VideoListHead;
			FreeVideoListNode((struct Node*) node);
			node = *(char**) &tp_VideoListHead;
		} while (node != 0);
	}
	CoUninitialize();
}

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
			if (movie_Storage.main_MovieWindowClassAtom == 0) {
				memset((char*) &wc + 4, 0, 0x2c);
				wc.cbSize = 0x30;
				wc.hbrBackground = 0;
				wc.hCursor = LoadCursorA((void*) 0, (const char*) 0x7f00);
				wc.lpfnWndProc = VideoWindowProc;
				wc.lpszClassName = "MOVIEWNDCLASS";
				wc.hInstance = (HINSTANCE) inst;
				movie_Storage.main_MovieWindowClassAtom = RegisterClassExA(&wc);
			}
			if (flags & 0x80) {
				hwnd = CreateWindowExA(
					8,
					"MOVIEWNDCLASS",
					"",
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
					"",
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
				if (CoCreateInstance(
						(void*) ((int) &CLSID_FilterGraph),
						0,
						1,
						(void*) ((int) &IID_IGraphBuilder),
						(void**) &v->interfaces.filter_graph
					) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IBasicVideo), basic_video) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IBasicAudio), basic_audio) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IMediaControl), media_control) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IMediaEventEx), media_event) < 0) {
					VIDEO_FAIL();
				}
				MultiByteToWideChar(0, 2, name, strlen(name) + 1, wname, 0x104);
				if ((*(long(__stdcall**)(Com*, void*, void*))(v->interfaces.filter_graph->vt + 0x34 / 4))(
						v->interfaces.filter_graph,
						wname,
						0
					) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IVideoWindow), video_window) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, void*))(v->interfaces.video_window->vt + 0x74 / 4))(
						v->interfaces.video_window,
						v->hwnd
					) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, int))(v->interfaces.video_window->vt + 0x24 / 4))(
						v->interfaces.video_window,
						0x40000000
					) < 0) {
					VIDEO_FAIL();
				}
				if (flags & 2) {
					GetClientRect(hwnd, (void*) &rc);
					if (flags & 4) {
						if ((*(long(__stdcall**)(Com*, int*, int*))(v->interfaces.basic_video->vt + 0x88 / 4))(
								v->interfaces.basic_video,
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
						if ((*(long(__stdcall**)(Com*, int*, int*))(v->interfaces.basic_video->vt + 0x88 / 4))(
								v->interfaces.basic_video,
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
					if ((*(long(__stdcall**)(Com*, int*, int*))(v->interfaces.basic_video->vt + 0x88 / 4))(
							v->interfaces.basic_video,
							&vw,
							&vh
						) < 0) {
						VIDEO_FAIL();
					}
					rc.left = ((rc.right - rc.left) >> 1) - (vw >> 1);
					rc.top = ((rc.bottom - rc.top) >> 1) - (vh >> 1);
					rc.right = rc.left + vw;
					rc.bottom = rc.top + vh;
				}
				if ((*(long(__stdcall**)(Com*, int, int, int, int))(v->interfaces.video_window->vt + 0x9c / 4))(
						v->interfaces.video_window,
						rc.left,
						rc.top,
						rc.right - rc.left,
						rc.bottom - rc.top
					) < 0) {
					VIDEO_FAIL();
				}
				v->id = movie_Storage.main_NextVideoId;
				result = movie_Storage.main_NextVideoId++;
				if (flags & 8) {
					(*(long(__stdcall**)(Com*, void*, int, int))(v->interfaces.media_event->vt + 0x34 / 4))(
						v->interfaces.media_event,
						hwnd,
						0x9021,
						result
					);
				}
				(*(long(__stdcall**)(Com*, int))(v->interfaces.video_window->vt + 0x94 / 4))(
					v->interfaces.video_window,
					-1
				);
				(*(long(__stdcall**)(Com*, int))(v->interfaces.video_window->vt + 0x44 / 4))(
					v->interfaces.video_window,
					0
				);
			}
		}
		else {
			sprintf(msg, "hwnd ung\xfcltig !\nfilename: %s\nHWND:%d", name, hwnd);
		}
	}
	return result;
}

#if !defined(REBREW_GOLD)
/* Starts playback of a video file: opens the DirectDraw surface and the
   DirectShow filter graph, then places the video window. Returns the new
   client id, or 0 on failure. */
/* ADDRESS: GOLDTL 0x0041ec50 */
int OpenVideo(char* name, void* hwnd, int x, int y, int w, int h, int flags, int mode_w, int mode_h, int mode_bpp)
{
	FILE* fp;
	VideoClient* v;
	VIDEO_RECT rc;
	int vid_w;
	int vid_h;
	VIDEO_RECT client;
	int scaled;
	int id;
	long res;
	char msg[0x100];
	unsigned short wname[0x104];

	id = 0;
	fp = fopen(name, "rb");
	if (fp != 0) {
		fclose(fp);
		if (IsWindow(hwnd)) {
			v = (VideoClient*) AllocVideoListNode();
			if (v != 0) {
				int wflags = 0;
				int desc[0x1f] = {0};

				strcpy(v->name, name);
				v->hwnd = hwnd;
				v->flags = flags;
				if (DirectDrawCreateEx(0, (void**) &v->interfaces.direct_draw7, (void*) IID_IDirectDraw7, 0) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(direct_draw7, ((int) IID_IDirectDraw), direct_draw) < 0) {
					VIDEO_FAIL();
				}
				if (flags & 0x10) {
					wflags = 8;
				}
				else if (flags & 0x20) {
					wflags = 0x11;
				}
				if (flags & 0x40) {
					wflags |= 0x400;
				}
				if ((*(long(__stdcall**)(Com*, void*, int))(v->interfaces.direct_draw7->vt + 0x50 / 4))(
						v->interfaces.direct_draw7,
						hwnd,
						wflags
					) < 0) {
					VIDEO_FAIL();
				}
				if ((wflags & 0x10) && mode_w != 0 && mode_h != 0 && mode_bpp != 0) {
					if ((*(long(__stdcall**)(Com*, int, int, int, int, int))(v->interfaces.direct_draw7->vt + 0x54 / 4))(
							v->interfaces.direct_draw7,
							mode_w,
							mode_h,
							mode_bpp,
							0,
							0
						) < 0) {
						VIDEO_FAIL();
					}
				}
				desc[0] = 0x7c;
				desc[1] = 1;
				desc[0x68 / 4] = 0x184200;
				if ((*(long(__stdcall**)(Com*, int*, void**, void*))(v->interfaces.direct_draw7->vt + 0x18 / 4))(
						v->interfaces.direct_draw7,
						desc,
						(void**) &v->interfaces.direct_draw_surface7,
						0
					) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(direct_draw_surface7, ((int) IID_IDirectDrawSurface), direct_draw_surface) < 0) {
					VIDEO_FAIL();
				}
				if (CoCreateInstance(
						(void*) CLSID_OverlayMixer,
						0,
						1,
						(void*) IID_IDDrawExclModeVideo,
						(void**) &v->interfaces.overlay_mixer
					) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, void*))(v->interfaces.overlay_mixer->vt + 0xc / 4))(
						v->interfaces.overlay_mixer,
						v->interfaces.direct_draw
					) < 0) {
					VIDEO_FAIL();
				}
				res = (*(long(__stdcall**)(Com*, void*))(v->interfaces.overlay_mixer->vt + 0x14 / 4))(
					v->interfaces.overlay_mixer,
					v->interfaces.direct_draw_surface
				);
				if (res < 0) {
					if (res == 0x80070057L) {
						sprintf(msg, "SetDDrawSurface fehlgeschlagen\nE_INVALIDARG");
					}
					else {
						sprintf(msg, "SetDDrawSurface fehlgeschlagen\nDirectDraw-Error:%i", res);
					}
					VIDEO_FAIL();
				}
				if (CoCreateInstance(
						(void*) ((int) &CLSID_FilterGraph),
						0,
						1,
						(void*) ((int) &IID_IGraphBuilder),
						(void**) &v->interfaces.filter_graph
					) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IBasicVideo), basic_video) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IBasicAudio), basic_audio) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IMediaControl), media_control) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IMediaEventEx), media_event) < 0) {
					VIDEO_FAIL();
				}
				MultiByteToWideChar(0, 2, name, strlen(name) + 1, wname, 0x104);
				if ((*(long(__stdcall**)(Com*, void*, void*))(v->interfaces.filter_graph->vt + 0x34 / 4))(
						v->interfaces.filter_graph,
						wname,
						0
					) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(filter_graph, ((int) &IID_IVideoWindow), video_window) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, void*))(v->interfaces.video_window->vt + 0x74 / 4))(
						v->interfaces.video_window,
						v->hwnd
					) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, int))(v->interfaces.video_window->vt + 0x24 / 4))(
						v->interfaces.video_window,
						0x40000000
					) < 0) {
					VIDEO_FAIL();
				}
				if (flags & 2) {
					GetClientRect(hwnd, (MOVIE_RECT*) &rc);
					if (flags & 4) {
						if ((*(long(__stdcall**)(Com*, int*, int*))(v->interfaces.basic_video->vt + 0x88 / 4))(
								v->interfaces.basic_video,
								&vid_w,
								&vid_h
							) < 0) {
							VIDEO_FAIL();
						}
						scaled = (double) ((rc.right - rc.left) * vid_h) / (double) vid_w;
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
							GetClientRect(hwnd, (MOVIE_RECT*) &client);
							rc.left = ((client.right - client.left) >> 1) - ((rc.right - rc.left) >> 1);
							rc.top = ((client.bottom - client.top) >> 1) - ((rc.bottom - rc.top) >> 1);
						}
					}
					else {
						if ((*(long(__stdcall**)(Com*, int*, int*))(v->interfaces.basic_video->vt + 0x88 / 4))(
								v->interfaces.basic_video,
								&vid_w,
								&vid_h
							) < 0) {
							VIDEO_FAIL();
						}
						h = (double) (vid_h * w) / (double) vid_w;
						if (flags & 1) {
							GetClientRect(hwnd, (MOVIE_RECT*) &client);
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
					GetClientRect(hwnd, (MOVIE_RECT*) &rc);
					if ((*(long(__stdcall**)(Com*, int*, int*))(v->interfaces.basic_video->vt + 0x88 / 4))(
							v->interfaces.basic_video,
							&vid_w,
							&vid_h
						) < 0) {
						VIDEO_FAIL();
					}
					rc.left = ((rc.right - rc.left) >> 1) - (vid_w >> 1);
					rc.top = ((rc.bottom - rc.top) >> 1) - (vid_h >> 1);
					rc.right = rc.left + vid_w;
					rc.bottom = rc.top + vid_h;
				}
				if ((*(long(__stdcall**)(Com*, int, int, int, int))(v->interfaces.video_window->vt + 0x9c / 4))(
						v->interfaces.video_window,
						rc.left,
						rc.top,
						rc.right - rc.left,
						rc.bottom - rc.top
					) < 0) {
					VIDEO_FAIL();
				}
				v->id = movie_Storage.main_NextVideoId;
				id = movie_Storage.main_NextVideoId++;
				if (flags & 8) {
					(*(long(__stdcall**)(Com*, void*, int, int))(v->interfaces.media_event->vt + 0x34 / 4))(
						v->interfaces.media_event,
						hwnd,
						0x9021,
						id
					);
				}
			}
		}
		else {
			sprintf(msg, "hwnd ung\xfcltig !\nfilename: %s\nHWND:%d", name, hwnd);
		}
	}
	return id;
}

int IsVideoWindowed(int videoId)
{
	char* p;
	VIDEO_WIN_FS_GET_IFACE* o;

	p = FindVideoById(videoId);
	if (p != 0) {
		o = *(VIDEO_WIN_FS_GET_IFACE**) (p + 0x130);
		if (o->vt[0x8c / 4](o, &videoId) >= 0 && videoId == 0) {
			return 1;
		}
	}
	return 0;
}

int SetVideoFullscreen(int videoId, int enabled)
{
	char* p;
	VIDEO_WIN_FS_SET_IFACE* o;
	int r;

	p = FindVideoById(videoId);
	if (p != 0) {
		o = *(VIDEO_WIN_FS_SET_IFACE**) (p + 0x130);
		r = o->vt[0x90 / 4](o, enabled ? -1 : 0);
		if (r == 0 || r == 1) {
			return 1;
		}
	}
	return 0;
}

int GetVideoWindow(int id)
{
	VIDEO_LIST_NODE* videoNode;

	videoNode = (VIDEO_LIST_NODE*) FindVideoById(id);
	if (videoNode != 0) {
		return (int) videoNode->window_handle;
	}
	return 0;
}

#endif
/* Shows a video window topmost and starts playback; a modal video pumps
 * messages until its window closes. */
/* ADDRESS: GOLD 0x00423390 */
/* ADDRESS: GOLDTL 0x0041f350 */
/* ADDRESS: GOLDDETL 0x0041c680 */
/* ADDRESS: GOLDDE 0x00423390 */
int PlayVideo(int id)
{
	VIDEO_LIST_NODE* v;
	long hr;
	struct VIDEO_PUMP_MSG msg;

	v = (VIDEO_LIST_NODE*) FindVideoById(id);
	if (v != 0) {
		ShowWindow(v->window_handle, 5);
		BringWindowToTop(v->window_handle);
		SetWindowPos(v->window_handle, (void*) -1, 0, 0, 0, 0, 3);
		UpdateWindow(v->window_handle);
		hr = (*(struct VIDEO_CTRL_OBJ**) (((char*) v) + 0x120))
				 ->vtbl->Run(*(struct VIDEO_CTRL_OBJ**) (((char*) v) + 0x120));
		if (v->video_flags & 0x100) {
			for (;;) {
				if (PeekMessageA(&msg, v->window_handle, 0, 0, 0)) {
					if (!GetMessageA(&msg, v->window_handle, 0, 0)) {
						break;
					}
					TranslateMessage(&msg);
					DispatchMessageA(&msg);
					if (msg.message == 2) {
						break;
					}
				}
				else {
					if (!IsWindow(v->window_handle)) {
						break;
					}
					Sleep(100);
				}
			}
			return 1;
		}
		return hr >= 0;
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0041f460 */
int PauseVideo(int* videoId)
{
	int* video;
	int* iface;

	video = (int*) FindVideoById((int) videoId);
	if (video != 0) {
		iface = (int*) video[0x120 / 4];
		return (*(VIDEO_PAUSE_FN*) (*iface + 0x20))(iface) >= 0;
	}
	return 0;
}

int StopVideo(int videoId)
{
	VIDEO_LIST_NODE* node;
	void* obj;

	node = (VIDEO_LIST_NODE*) FindVideoById(videoId);
	if (node != 0) {
		obj = node->media_control;
		return ((VIDEO_STOP_FN) ((int*) *(int*) obj)[9])(obj) == 0;
	}
	return 0;
}

int SetVideoVolume(int id, float vol)
{
	char* o;
	Snd* s;

	o = FindVideoById(id);
	if (o != 0 && vol >= 0.0f && vol <= 1.0f) {
		s = *(Snd**) (o + 0x12c);
		if (s->vtbl->SetVolume(s, (vol * -10000.0f)) >= 0) {
			return 1;
		}
	}
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x0041c790 */
/* ADDRESS: GOLDDE 0x004234a0 */
long PollVideoEvents(int id, long* event_parameter_1, long* event_parameter_2)
{
	char* video;
	long event_code;
	Events* ev;

	video = FindVideoById(id);
	event_code = 0;
	if (video != 0) {
		ev = *(Events**) (video + 0x124);
		while (ev->vtbl->GetEvent(ev, &event_code, event_parameter_1, event_parameter_2, 0) >= 0) {
			ev = *(Events**) (video + 0x124);
			ev->vtbl->FreeEventParams(ev, event_code, *event_parameter_1, *event_parameter_2);
			if (event_code == 1 || event_code == 0xe) {
				break;
			}
			ev = *(Events**) (video + 0x124);
		}
	}
	return event_code;
}

#if !defined(REBREW_GOLD)
int SetVideoUserData(int id, int data)
{
	VIDEO_LIST_NODE* node;

	node = (VIDEO_LIST_NODE*) FindVideoById(id);
	if (node != 0) {
		node->user_data = data;
		return 1;
	}
	return 0;
}

#endif
/* ADDRESS: GOLDTL 0x0041f5f0 */
/* ADDRESS: GOLDDETL 0x0041c820 */
/* ADDRESS: GOLDDE 0x00423530 */
int CloseVideo(int id)
{
	char* node;

	node = FindVideoById(id);
	if (node != 0) {
		ReleaseVideoInterfaces(node);
		FreeVideoListNode((struct Node*) node);
		return 1;
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0041f620 */
void main_FinalizeVideoCloseNoop(void)
{
}

int SetVideoVisible(int videoId, int visible)
{
	char* video;
	VIDEO_WIN_VIS_IFACE* iface;

	video = FindVideoById(videoId);
	if (video != 0) {
		iface = *(VIDEO_WIN_VIS_IFACE**) (video + 0x130);
		return iface->vt[0x4c / 4](iface, visible ? -1 : 0) >= 0;
	}
	return 0;
}

/* Fits a video into its window: stretched to the window width keeping the
 * aspect ratio, or centred at its own size. */
/* ADDRESS: GOLDTL 0x0041f670 */
int FitVideoToWindow(int id)
{
	char* v;
	long hr;
	long x;
	long y;
	long w;
	long h;
	long scaled_video_height;
	struct VIDEO_WIN_OBJ* win;
	struct VIDEO_FIT_RECT rc;

	v = FindVideoById(id);
	if (v != 0) {
		if (*(int*) (v + 0xc) & 2) {
			GetClientRect(*(void**) (v + 0x114), (MOVIE_RECT*) &rc);
			if (*(int*) (v + 0xc) & 4) {
				hr = (*(struct VIDEO_WIN_OBJ**) (v + 0x128))
						 ->vtbl->GetVideoSize(*(struct VIDEO_WIN_OBJ**) (v + 0x128), &x, &w);
				if (hr < 0) {
					return 0;
				}
				w = (rc.right - rc.left) * w;
				scaled_video_height = ((float) w / x);
				rc.top = ((rc.bottom - rc.top) >> 1) - (scaled_video_height >> 1);
				rc.bottom = scaled_video_height + rc.top;
			}
			hr = (*(struct VIDEO_WIN_OBJ**) (v + 0x130))
					 ->vtbl->SetWindowPosition(
						 *(struct VIDEO_WIN_OBJ**) (v + 0x130),
						 rc.left,
						 rc.top,
						 rc.right - rc.left,
						 rc.bottom - rc.top
					 );
			return hr < 0;
		}
		if (*(int*) (v + 0xc) & 1) {
			hr = (*(struct VIDEO_WIN_OBJ**) (v + 0x130))
					 ->vtbl->GetWindowPosition(*(struct VIDEO_WIN_OBJ**) (v + 0x130), &x, &y, &w, &h);
			if (hr < 0) {
				return 0;
			}
			GetClientRect(*(void**) (v + 0x114), (MOVIE_RECT*) &rc);
			win = *(struct VIDEO_WIN_OBJ**) (v + 0x130);
			x = ((rc.right - rc.left) >> 1) - (w >> 1);
			y = ((rc.bottom - rc.top) >> 1) - (h >> 1);
			hr = win->vtbl->SetWindowPosition(win, x, y, w, h);
			return hr >= 0;
		}
	}
	return 0;
}

#endif
/* Releases a video's DirectShow interfaces. */
/* ADDRESS: GOLDTL 0x0041f7f0 */
/* ADDRESS: GOLDDETL 0x0041c850 */
/* ADDRESS: GOLDDE 0x00423560 */
void ReleaseVideoInterfaces(char* video)
{
	if (*(struct VIDEO_COM**) (video + 0x140) != 0) {
		(*(struct VIDEO_COM**) (video + 0x140))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x140));
		*(struct VIDEO_COM**) (video + 0x140) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x144) != 0) {
		(*(struct VIDEO_COM**) (video + 0x144))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x144));
		*(struct VIDEO_COM**) (video + 0x144) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x13c) != 0) {
		(*(struct VIDEO_COM**) (video + 0x13c))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x13c));
		*(struct VIDEO_COM**) (video + 0x13c) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x138) != 0) {
		(*(struct VIDEO_COM**) (video + 0x138))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x138));
		*(struct VIDEO_COM**) (video + 0x138) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x134) != 0) {
		(*(struct VIDEO_COM**) (video + 0x134))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x134));
		*(struct VIDEO_COM**) (video + 0x134) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x128) != 0) {
		(*(struct VIDEO_COM**) (video + 0x128))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x128));
		*(struct VIDEO_COM**) (video + 0x128) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x12c) != 0) {
		(*(struct VIDEO_COM**) (video + 0x12c))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x12c));
		*(struct VIDEO_COM**) (video + 0x12c) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x130) != 0) {
		(*(struct VIDEO_COM**) (video + 0x130))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x130));
		*(struct VIDEO_COM**) (video + 0x130) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x120) != 0) {
		(*(struct VIDEO_COM**) (video + 0x120))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x120));
		*(struct VIDEO_COM**) (video + 0x120) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x124) != 0) {
		(*(struct VIDEO_COM**) (video + 0x124))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x124));
		*(struct VIDEO_COM**) (video + 0x124) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x11c) != 0) {
		(*(struct VIDEO_COM**) (video + 0x11c))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x11c));
		*(struct VIDEO_COM**) (video + 0x11c) = 0;
	}
}

/* ADDRESS: GOLDDETL 0x0041c950 */
/* ADDRESS: GOLDDE 0x00423660 */
Node* AllocVideoListNode(void)
{
	Node* node;
	Node* cursor;

	node = malloc(0x148);
	if (node != 0) {
		memset(node, 0, 0x148);
		if (tp_VideoListHead != 0) {
			cursor = tp_VideoListHead;
			while (cursor->prev != 0) {
				cursor = cursor->prev;
			}
			cursor->prev = node;
			node->next = cursor;
		}
		else {
			tp_VideoListHead = node;
		}
	}
	return node;
}

/* ADDRESS: GOLDDETL 0x0041c9a0 */
/* ADDRESS: GOLDDE 0x004236b0 */
void FreeVideoListNode(Node* node)
{
	if (node == 0) {
		return;
	}
	if (node->next != 0) {
		if (node->prev != 0) {
			node->prev->next = node->next;
			node->next->prev = node->prev;
		}
		else {
			node->next->prev = 0;
		}
	}
	else if (node->prev != 0) {
		node->prev->next = 0;
		tp_VideoListHead = node->prev;
	}
	else {
		tp_VideoListHead = 0;
	}
	free(node);
}

/* ADDRESS: GOLDTL 0x0041f9b0 */
/* ADDRESS: GOLDDETL 0x0041ca10 */
/* ADDRESS: GOLDDE 0x00423720 */
char* FindVideoById(int id)
{
	char* node;
	char* result;

	node = (char*) tp_VideoListHead;
	result = 0;
	if (node != 0) {
		do {
			if (*(int*) (node + 8) == id) {
				break;
			}
			node = *(char**) (node + 4);
		} while (node != 0);
		result = node;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x0041f9d0 */
/* ADDRESS: GOLDDETL 0x0041ca30 */
/* ADDRESS: GOLDDE 0x00423740 */
char* FindVideoByWindow(void* hwnd)
{
	char* node;
	char* result;

	node = (char*) tp_VideoListHead;
	result = 0;
	if (node != 0) {
		do {
			if (*(void**) (node + 0x114) == hwnd) {
				break;
			}
			node = *(char**) (node + 4);
		} while (node != 0);
		result = node;
	}
	return result;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0041fa00 */
int __stdcall exit_handler(int a, int b, int c)
{
	return 1;
}

#endif
