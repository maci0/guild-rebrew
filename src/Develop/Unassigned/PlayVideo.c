#include "Develop/Unassigned/video_list_node.h"
struct VIDEO_CTRL_OBJ;

// SIZE 0x20
struct VIDEO_CTRL_VTBL {
	char pad0[0x1c];
	long (__stdcall* Run)(struct VIDEO_CTRL_OBJ*);
};

// SIZE 0x4
struct VIDEO_CTRL_OBJ {
	struct VIDEO_CTRL_VTBL* vtbl;
};

// SIZE 0x1c
struct VIDEO_PUMP_MSG {
	void* hwnd;
	unsigned int message;
	unsigned int wParam;
	long lParam;
	unsigned long time;
	long x;
	long y;
};

__declspec(dllimport) int __stdcall ShowWindow(void*, int);
__declspec(dllimport) int __stdcall BringWindowToTop(void*);
__declspec(dllimport) int __stdcall SetWindowPos(void*, void*, int, int, int, int, unsigned int);
__declspec(dllimport) int __stdcall UpdateWindow(void*);
__declspec(dllimport) int __stdcall PeekMessageA(struct VIDEO_PUMP_MSG*, void*, unsigned int, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall GetMessageA(struct VIDEO_PUMP_MSG*, void*, unsigned int, unsigned int);
__declspec(dllimport) int __stdcall TranslateMessage(const struct VIDEO_PUMP_MSG*);
__declspec(dllimport) long __stdcall DispatchMessageA(const struct VIDEO_PUMP_MSG*);
__declspec(dllimport) int __stdcall IsWindow(void*);
__declspec(dllimport) void __stdcall Sleep(unsigned long);

VIDEO_LIST_NODE* __cdecl FindVideoById(int);


/* Shows a video window topmost and starts playback; a modal video pumps
 * messages until its window closes. */
/* ADDRESS: GOLD 0x00423390 */
/* ADDRESS: GOLDTL 0x0041f350 */
/* ADDRESS: GOLDDE 0x0041c680 */
int __cdecl PlayVideo(int id)
{
	VIDEO_LIST_NODE* v;
	long hr;
	struct VIDEO_PUMP_MSG msg;

	v = FindVideoById(id);
	if (v != 0) {
		ShowWindow(v->f_114.vp, 5);
		BringWindowToTop(v->f_114.vp);
		SetWindowPos(v->f_114.vp, (void*) -1, 0, 0, 0, 0, 3);
		UpdateWindow(v->f_114.vp);
		hr = (*(struct VIDEO_CTRL_OBJ**) (((char *) v) + 0x120))->vtbl->Run(*(struct VIDEO_CTRL_OBJ**) (((char *) v) + 0x120));
		if (v->f_c & 0x100) {
			for (;;) {
				if (PeekMessageA(&msg, v->f_114.vp, 0, 0, 0)) {
					if (!GetMessageA(&msg, v->f_114.vp, 0, 0)) {
						break;
					}
					TranslateMessage(&msg);
					DispatchMessageA(&msg);
					if (msg.message == 2) {
						break;
					}
				} else {
					if (!IsWindow(v->f_114.vp)) {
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
