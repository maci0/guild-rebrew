#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/video_list_node.h"

#include <windows.h>

typedef struct VIDEO_CONTROL VIDEO_CONTROL;

/* SIZE 0x28 */
typedef struct {
	void* fn[10];
} VIDEO_CONTROL_VTBL;

struct VIDEO_CONTROL {
	VIDEO_CONTROL_VTBL* vt;
};

VIDEO_LIST_NODE* FindVideoByWindow(void* hwnd);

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
		video = FindVideoByWindow(hwnd);
		if (video != 0) {
			CloseVideo(video->video_id);
		}
		break;
	case WM_KEYDOWN:
		if (wp == VK_SPACE || wp == VK_ESCAPE) {
			video = FindVideoByWindow(hwnd);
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
