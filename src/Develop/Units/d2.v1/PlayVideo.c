#include "Develop/Units/d2.v1/video_list_node.h"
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
__declspec(dllimport) int __stdcall IsWindow(void*);
__declspec(dllimport) void __stdcall Sleep(unsigned long);

VIDEO_LIST_NODE* FindVideoById(int);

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

	v = FindVideoById(id);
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
