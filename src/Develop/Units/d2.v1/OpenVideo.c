#include "Develop/Units/d2.v1/d2_gui.h"
extern int main_NextVideoId;
#include <stdio.h>
#include <string.h>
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
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int, unsigned long, const char*, int, unsigned short*, int);
extern long __stdcall DirectDrawCreateEx(void*, void**, void*, void*);
extern __declspec(dllimport) long __stdcall CoCreateInstance(void*, void*, unsigned long, void*, void**);

char* AllocVideoListNode(void);
void FreeVideoListNode(char*);

/* Starts playback of a video file: opens the DirectDraw surface and the
   DirectShow filter graph, then places the video window. Returns the new
   client id, or 0 on failure. */
/* ADDRESS: GOLDTL 0x0041ec50 */
int OpenVideo(char* name, void* hwnd, int x, int y, int w, int h, int flags, int mode_w, int mode_h, int mode_bpp)
{
	FILE* fp;
	char* v;
	Com* com;
	VIDEO_RECT rc;
	int wflags;
	int vid_w;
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

	id = 0;
	fp = fopen(name, str_rb);
	if (fp == 0) {
		return id;
	}
	fclose(fp);
	if (IsWindow(hwnd)) {
		v = AllocVideoListNode();
		if (v == 0) {
			return id;
		}
		wflags = 0;
		desc[0] = 0;
		for (i = 1; i < 0x1f; i++) {
			desc[i] = 0;
		}
		i = 0;
		while ((c = name[i]) != 0) {
			v[0x10 + i] = c;
			i++;
		}
		v[0x10 + i] = 0;
		*(void**) (v + 0x114) = hwnd;
		*(int*) (v + 0xc) = flags;
		res = DirectDrawCreateEx(0, (void**) (v + 0x13c), (void*) 0x66dad0, 0);
		if (res < 0) {
			goto fail;
		}
		com = *(Com**) (v + 0x13c);
		if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66db00, (void**) (v + 0x138)) < 0) {
			goto fail;
		}
		if (flags & 0x10) {
			wflags = 8;
		}
		else {
			if (flags & 0x20) {
				wflags = 0x11;
			}
		}
		if (flags & 0x40) {
			wflags |= 0x400;
		}
		com = *(Com**) (v + 0x13c);
		if ((*(long(__stdcall**)(Com*, void*, int))(com->vt + 0x50 / 4))(com, hwnd, wflags) < 0) {
			goto fail;
		}
		if ((wflags & 0x10) && mode_w != 0 && mode_h != 0 && mode_bpp != 0) {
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
		desc[1] = 1;
		*(&desc[0x68 / 4]) = 0x184200;
		if ((*(long(__stdcall**)(Com*, int*, void**, void*))(com->vt + 0x18 / 4))(com, desc, (void**) (v + 0x144), 0) <
			0) {
			goto fail;
		}
		com = *(Com**) (v + 0x144);
		if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66dac0, (void**) (v + 0x140)) < 0) {
			goto fail;
		}
		res = CoCreateInstance((void*) 0x670470, 0, 1, (void*) 0x66ed70, (void**) (v + 0x134));
		if (res < 0) {
			goto fail;
		}
		com = *(Com**) (v + 0x134);
		if ((*(long(__stdcall**)(Com*, void*))(com->vt + 0xc / 4))(com, *(void**) (v + 0x138)) < 0) {
			goto fail;
		}
		res = (*(long(__stdcall**)(Com*, void*))(com->vt + 0x14 / 4))(com, *(void**) (v + 0x140));
		if (res <= -1) {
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
		if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f900, (void**) (v + 0x128)) < 0) {
			goto fail;
		}
		com = *(Com**) (v + 0x11c);
		if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f920, (void**) (v + 0x12c)) < 0) {
			goto fail;
		}
		com = *(Com**) (v + 0x11c);
		if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f960, (void**) (v + 0x120)) < 0) {
			goto fail;
		}
		com = *(Com**) (v + 0x11c);
		if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f940, (void**) (v + 0x124)) < 0) {
			goto fail;
		}
		MultiByteToWideChar(0, 2, name, (int) strlen(name) + 1, wname, 0x104);
		com = *(Com**) (v + 0x11c);
		if ((*(long(__stdcall**)(Com*, void*, void*))(com->vt + 0x34 / 4))(com, wname, 0) < 0) {
			goto fail;
		}
		com = *(Com**) (v + 0x11c);
		if ((*(long(__stdcall**)(Com*, void*, void**)) com->vt)(com, (void*) 0x66f910, (void**) (v + 0x130)) < 0) {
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
				com = *(Com**) (v + 0x128);
				if ((*(long(__stdcall**)(Com*, int*, int*))(com->vt + 0x88 / 4))(com, &vid_w, &vid_h) < 0) {
					goto fail;
				}
				num = w * vid_h;
				scaled = ((double) num / (double) vid_w);
				if (flags & 1) {
					GetClientRect(hwnd, &client);
					rc.left = ((client.right - client.left) >> 1) - (w >> 1);
					rc.top = ((client.bottom - client.top) >> 1) - (scaled >> 1);
					rc.right = w + rc.left;
					rc.bottom = scaled + rc.top;
				}
				else {
					rc.left = x;
					rc.top = y;
					rc.right = w + rc.left;
					rc.bottom = y + scaled;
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
			rc.right = rc.left + vid_w;
			rc.top = ((rc.bottom - rc.top) >> 1) - (vid_h >> 1);
			rc.bottom = rc.top + vid_h;
		}
		com = *(Com**) (v + 0x130);
		if ((*(long(__stdcall**)(Com*, int, int, int, int))(com->vt + 0x9c / 4))(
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
		return id;

	fail:
		ReleaseVideoInterfaces(v);
		FreeVideoListNode(v);
		return 0;
	}
	else {
		sprintf(msg, str_hwnd_ungueltig_filename_s_HWND_d, name, hwnd);
	}
	return id;
}
