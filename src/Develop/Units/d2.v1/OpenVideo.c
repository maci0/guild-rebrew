/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <windows.h>
/* clang-format on */
extern int main_NextVideoId;
/* clang-format off */
#include <stdio.h>
#include <string.h>
extern char CLSID_FilterGraph[];
extern char IID_IBasicAudio[];
extern char IID_IBasicVideo[];
extern char IID_IGraphBuilder[];
extern char IID_IMediaControl[];
extern char IID_IMediaEventEx[];
extern char IID_IVideoWindow[];
extern char CLSID_OverlayMixer[];
extern char IID_IDDrawExclModeVideo[];
extern char IID_IDirectDraw7[];
extern char IID_IDirectDrawSurface[];
extern char IID_IDirectDraw[];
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
} VIDEO_RECT;

__declspec(dllimport) int __stdcall IsWindow(void*);
__declspec(dllimport) int __stdcall GetClientRect(void*, VIDEO_RECT*);
__declspec(dllimport) int __stdcall MultiByteToWideChar(
	unsigned int,
	unsigned long,
	const char*,
	int,
	unsigned short*,
	int
);
extern long __stdcall DirectDrawCreateEx(void*, void**, void*, void*);
extern __declspec(dllimport) long __stdcall CoCreateInstance(void*, void*, unsigned long, void*, void**);

char* AllocVideoListNode(void);
void FreeVideoListNode(char*);

/* SIZE 0x148 */
typedef struct {
	void* next;
	void* prev;
	int id;
	int flags;
	char name[0x104];
	void* hwnd;
	int unk_118;
	Com* com[11]; /* interface pointers, 0x11c..0x144 */
} VideoClient;

/* Interface pointer stored at a byte offset of the video node. */
#define VCOM(off) (v->com[((off) - 0x11c) / 4])
#define VCOM_QUERY(off, iid, out)                                                                                      \
	((*(long(__stdcall**)(Com*, void*, void**)) VCOM(off)->vt)(VCOM(off), (void*) (iid), (void**) &VCOM(out)))
#define VIDEO_FAIL()                                                                                                   \
	ReleaseVideoInterfaces((char*) v);                                                                                 \
	FreeVideoListNode((char*) v);                                                                                      \
	return 0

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
				if (DirectDrawCreateEx(0, (void**) &VCOM(0x13c), (void*) IID_IDirectDraw7, 0) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x13c, ((int) IID_IDirectDraw), 0x138) < 0) {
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
				if ((*(long(__stdcall**)(Com*, void*, int))(VCOM(0x13c)->vt + 0x50 / 4))(VCOM(0x13c), hwnd, wflags) <
					0) {
					VIDEO_FAIL();
				}
				if ((wflags & 0x10) && mode_w != 0 && mode_h != 0 && mode_bpp != 0) {
					if ((*(long(__stdcall**)(Com*, int, int, int, int, int))(VCOM(0x13c)->vt + 0x54 / 4))(
							VCOM(0x13c),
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
				if ((*(long(__stdcall**)(Com*, int*, void**, void*))(VCOM(0x13c)->vt + 0x18 / 4))(
						VCOM(0x13c),
						desc,
						(void**) &VCOM(0x144),
						0
					) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x144, ((int) IID_IDirectDrawSurface), 0x140) < 0) {
					VIDEO_FAIL();
				}
				if (CoCreateInstance(
						(void*) CLSID_OverlayMixer,
						0,
						1,
						(void*) IID_IDDrawExclModeVideo,
						(void**) &VCOM(0x134)
					) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, void*))(VCOM(0x134)->vt + 0xc / 4))(VCOM(0x134), VCOM(0x138)) < 0) {
					VIDEO_FAIL();
				}
				res = (*(long(__stdcall**)(Com*, void*))(VCOM(0x134)->vt + 0x14 / 4))(VCOM(0x134), VCOM(0x140));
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
						(void**) &VCOM(0x11c)
					) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ((int) &IID_IBasicVideo), 0x128) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ((int) &IID_IBasicAudio), 0x12c) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ((int) &IID_IMediaControl), 0x120) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ((int) &IID_IMediaEventEx), 0x124) < 0) {
					VIDEO_FAIL();
				}
				MultiByteToWideChar(0, 2, name, strlen(name) + 1, wname, 0x104);
				if ((*(long(__stdcall**)(Com*, void*, void*))(VCOM(0x11c)->vt + 0x34 / 4))(VCOM(0x11c), wname, 0) < 0) {
					VIDEO_FAIL();
				}
				if (VCOM_QUERY(0x11c, ((int) &IID_IVideoWindow), 0x130) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, void*))(VCOM(0x130)->vt + 0x74 / 4))(VCOM(0x130), v->hwnd) < 0) {
					VIDEO_FAIL();
				}
				if ((*(long(__stdcall**)(Com*, int))(VCOM(0x130)->vt + 0x24 / 4))(VCOM(0x130), 0x40000000) < 0) {
					VIDEO_FAIL();
				}
				if (flags & 2) {
					GetClientRect(hwnd, &rc);
					if (flags & 4) {
						if ((*(long(__stdcall**)(Com*, int*, int*))(VCOM(0x128)->vt + 0x88 / 4))(
								VCOM(0x128),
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
							GetClientRect(hwnd, &client);
							rc.left = ((client.right - client.left) >> 1) - ((rc.right - rc.left) >> 1);
							rc.top = ((client.bottom - client.top) >> 1) - ((rc.bottom - rc.top) >> 1);
						}
					}
					else {
						if ((*(long(__stdcall**)(Com*, int*, int*))(VCOM(0x128)->vt + 0x88 / 4))(
								VCOM(0x128),
								&vid_w,
								&vid_h
							) < 0) {
							VIDEO_FAIL();
						}
						h = (double) (vid_h * w) / (double) vid_w;
						if (flags & 1) {
							GetClientRect(hwnd, &client);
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
					GetClientRect(hwnd, &rc);
					if ((*(long(__stdcall**)(Com*, int*, int*))(VCOM(0x128)->vt + 0x88 / 4))(
							VCOM(0x128),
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
				id = main_NextVideoId++;
				if (flags & 8) {
					(*(long(__stdcall**)(Com*, void*, int, int))(VCOM(0x124)->vt + 0x34 / 4))(
						VCOM(0x124),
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
