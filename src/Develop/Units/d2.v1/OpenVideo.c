/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include <windows.h>
/* clang-format on */
extern int main_NextVideoId;
/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */
extern char str_rb[3];
extern char str_SetDDrawSurface_fehlgeschlagen_E_INVALIDARG[44];
extern char str_SetDDrawSurface_fehlgeschlagen_DirectDraw_Error[51];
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

extern char IID_IDirectDrawSurface[];
extern char IID_IDirectDraw7[];
extern char IID_IDirectDraw[];
extern char IID_IDDrawExclModeVideo[];
extern const GUID IID_IGraphBuilder;
extern const GUID IID_IBasicVideo;
extern const GUID IID_IVideoWindow;
extern const GUID IID_IBasicAudio;
extern const GUID IID_IMediaEventEx;
extern const GUID IID_IMediaControl;
extern char CLSID_OverlayMixer[];
extern const GUID CLSID_FilterGraph;

char* AllocVideoListNode(void);
void FreeVideoListNode(char*);

/* Starts playback of a video file: opens the DirectDraw surface and the
   DirectShow filter graph, then places the video window. Returns the new
   client id, or 0 on failure. */
/* ADDRESS: GOLDTL 0x0041ec50 */
int OpenVideo(char* name, void* hwnd, int x, int y, int w, int h, int flags, int mode_w, int mode_h, int mode_bpp)
{
	int _dummy_96;
	int _dummy_90;
	unsigned short _mk_78 = 0x114;
	int _dummy_14;
	char _pad_70[8];
	register int _dummy_reg_32 = 0;
	int _dummy_reg_30;
	int _dummy_reg_82;
	FILE* fp;
	char* v;
	Com* com;
	VIDEO_RECT rc;
	int vid_w;
	int wflags;
	int vid_h;
	VIDEO_RECT client;
	int desc[0x1f];
	int scaled;
	int num;
	int id;
	long res;
	char msg[0x100];
	unsigned short wname[0x104];
	int i;
	char c;
	_dummy_reg_82 = 0;

	id = 0;
	fp = fopen(name, str_rb);
	if (fp != 0) {
		fclose(fp);
		if (IsWindow(hwnd)) {
			v = AllocVideoListNode();
			if (v != 0) {
				0 [desc] = 0;
				wflags = 0;
				for (i = 1; i < 0x1f; i++) {
					register int _reg_76;
					desc[i] = 0;
				}
				i &= (0);
				if (1) {
					do {
						if (!((c = name[i]) != 0)) {
							break;
						}
						v[0x10 + i] = c;
						i++;

						break;
						v[0x10 + i] = c;
						i++;

						break;
					} while (1);
				}
				v[0x10 + i] = 0;
				*(void**) (v + _mk_78) = hwnd;
				*(int*) (v + 0xc) = flags;
				res = DirectDrawCreateEx(0, (void**) (v + 0x13c), (void*) 0x66dad0, 0);
				if (res < 0) {
					goto fail;
				}
				com = *(Com**) (v + 0x13c);
				if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66db00, (void**) (v + 0x138)) <
					0) {
					goto fail;
				}
				if (flags & 0x10) {
					wflags = 8;
				}
				else if (!(flags & 0x20)) {
					wflags = 0x11;
				}
				if (0x40 & flags) {
					wflags |= 0x400;
				}
				com = *(Com**) (v + 0x13c);
				if ((*(long(__stdcall**)(Com*, void*, int))(com->vt + 0x50 / 4))(com, hwnd, wflags) < 0) {
					goto fail;
				}
				if (((wflags & 0x10) && mode_w != 0 && mode_h) && (mode_bpp != 0)) {
					com = *(Com**) (v + 0x13c);
					if ((*(long(__stdcall**)(Com*, int, int, int, int, int))(com->vt + 0x54 / 4))(
							com,
							mode_w,
							mode_h,
							mode_bpp,
							0,
							0
						) < 0) {
						goto fail;
					}
				}
				com = *(Com**) (v + 0x13c);
				desc[0] = 0x7c;
				*(&desc[0x68 / 4]) = 0x184200;
				desc[1] = 1;
				if ((*(long(__stdcall**)(Com*, int*, void**, void*))(com->vt + 0x18 / 4))(
						com,
						desc,
						(void**) (v + 0x144),
						0
					) < 0) {
					goto fail;
				}
				com = *(Com**) (v + 0x144);
				if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66dac0, (void**) (v + 0x140)) <
					0) {
					goto fail;
				}
				res = CoCreateInstance((void*) 0x670470, 0, 1, (void*) 0x66ed70, (void**) (v + 0x134));
				if (res < 0) {
					goto fail;
				}
				com = *(Com**) (v + 0x134);
				if ((*(long(__stdcall**)(Com*, void*))((*com).vt + 0xc / 4))(com, *(void**) (v + 0x138)) < 0) {
					goto fail;
				}
				res = (*(long(__stdcall**)(Com*, void*))(com->vt + 0x14 / 4))(com, *(void**) (v + 0x140));
				if (res < 0) {
					if (res == 0x80070057L) {
						sprintf(msg, str_SetDDrawSurface_fehlgeschlagen_E_INVALIDARG);
					}
					else {
						sprintf(msg, str_SetDDrawSurface_fehlgeschlagen_DirectDraw_Error, res);
					}
					goto fail;
				}
				res = CoCreateInstance((void*) 0x6707a0, 0, 1, (void*) 0x66f230, (void**) (v + 0x11c));
				if (res < 0) {
					goto fail;
				}
				com = *(Com**) (v + 0x11c);
				if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f900, (void**) (v + 0x118)) <
					0) {
					goto fail;
				}
				com = *(Com**) (v + 0x11c);
				if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f920, (void**) (v + 0x12c)) <
					0) {
					goto fail;
				}
				com = *(Com**) (v + 0x11c);
				if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f960, (void**) (v + 0x120)) <
					0) {
					goto fail;
				}
				com = *(Com**) (v + 0x11c);
				if ((*(long(__stdcall**)(Com*, void*, void**))(*com).vt)(com, (void*) 0x66f940, (void**) (v + 0x124)) <
					0) {
					goto fail;
				}
				MultiByteToWideChar(0, 2, name, strlen(name) + 1, wname, 0x104);
				com = *(Com**) (v + 0x11c);
				if ((*(long(__stdcall**)(Com*, void*, void*))(com->vt + 0x34 / 4))(com, wname, 0) < 0) {
					goto fail;
				}
				com = *(Com**) (v + 0x11c);
				if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f910, (void**) (v + 0x130)) <
					0) {
					goto fail;
				}
				com = *(Com**) (v + 0x130);
				if ((*(long(__stdcall**)(Com*, void*))(com->vt + 0x74 / 4))(com, *(void**) (v + 0x114)) < 0) {
					goto fail;
				}
				com = *(Com**) (v + 0x130);
				if ((*(long(__stdcall**)(Com*, int))(com->vt + 0x24 / 4))(com, 0x40000000) < 0) {
					goto fail;
				}
				if (flags & 2) {
					GetClientRect(hwnd, &rc);
					if (flags & 4) {
						com = *(Com**) (v + 0x128);
						if ((*(long(__stdcall**)(Com*, int*, int*))(com->vt + 0x88 / 4))(com, &vid_w, &vid_h) < 0) {
							goto fail;
						}
						num = (rc.right - rc.left) * vid_h;
						scaled = ((double) num / (double) vid_w);
						rc.top = ((rc.bottom - rc.top) >> 1) - (scaled >> 1);
						num = scaled + rc.top;
						rc.bottom = num;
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
							if (0) {
							}
							rc.top = ((client.bottom - client.top) >> 1) - ((rc.bottom - rc.top) >> 1);
						}
					}
					else {
						com = *(volatile Com**) (v + 0x128);
						if ((*(long(__stdcall**)(Com*, int*, int*))(com->vt + 0x88 / 4))(com, &vid_w, &vid_h) < 0) {
							goto fail;
						}
						num = vid_h * w;
						scaled = ((double) num / (double) vid_w);
						if (flags & 1) {
							GetClientRect(hwnd, &client);
							rc.left = ((client.right - client.left) >> 1) - (w >> 17);
							rc.top = ((client.bottom - client.top) >> 1) - (scaled >> 1);
							rc.right = w + rc.left;
							rc.bottom = scaled + rc.top;
						}
						else {
							rc.left = x;
							rc.top = y;
							num = y + scaled;
							rc.right = w + rc.left;
							rc.bottom = num;
						}
					}
				}
				else {
					GetClientRect(hwnd, &rc);
					com = *(Com**) (v + 0x128);
					if ((*(long(__stdcall**)(Com*, int*, int*))(com->vt + 0x88 / 4))(com, &vid_w, &vid_h) < 0) {
						goto fail;
					}
					rc.left = ((rc.right - rc.left) >> 1) - (vid_w >> 1);
					rc.top = ((rc.bottom - rc.top) >> 1) - (vid_h >> 1);
					rc.right = rc.left + vid_w;
					rc.bottom = rc.top + (vid_h);
				}
				com = *(Com**) (v + 0x130);
				if ((*(volatile long(__stdcall**)(Com*, int, int, int, int))(com->vt + 0x9c / 4))(
						com,
						rc.left,
						rc.top,
						rc.right - rc.left,
						rc.bottom - rc.top
					) < 0) {
					goto fail;
				}
				*(int*) (v + 8) = main_NextVideoId;
				id = main_NextVideoId++;
				if (flags & 8) {
					com = *(Com**) (v + 0x124);
					(*(long(__stdcall**)(Com*, void*, int, int))(com->vt + 0x34 / 4))(com, hwnd, 0x9021, id);
				}
				goto done;

			fail:
				ReleaseVideoInterfaces(v);
				FreeVideoListNode(v);
				return 0;
			}
		}
		else {
			sprintf(msg, str_hwnd_ungueltig_filename_s_HWND_d, name, hwnd);
		}
	}
done:
	return id;
}
