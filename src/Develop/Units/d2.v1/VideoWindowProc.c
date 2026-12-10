#include "Develop/Units/d2.v1/video_list_node.h"
#include "Develop/Units/d2.v1/d2_gui.h"
__declspec(dllimport) long __stdcall DefWindowProcA(void* hwnd, unsigned int msg, unsigned int wp, long lp);
__declspec(dllimport) int __stdcall DestroyWindow(void* hwnd);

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
/* ADDRESS: GOLDDE 0x0041bf80 */
long __stdcall VideoWindowProc(void* hwnd, unsigned int msg, unsigned int wp, long lp)
{
	VIDEO_LIST_NODE* video;
	int id;
	VIDEO_CONTROL* ctrl;
	long p1;
	long p2;

	switch (msg) {
	case 2:
		video = FindVideoByWindow(hwnd);
		if (video != 0) {
			CloseVideo(video->f_8);
		}
		break;
	case 0x100:
		if (wp == 0x20 || wp == 0x1b) {
			video = FindVideoByWindow(hwnd);
			if (video != 0) {
				ctrl = *(VIDEO_CONTROL**) (((char *) video) + 0x120);
				((void(__stdcall*)(VIDEO_CONTROL*)) ctrl->vt->fn[9])(ctrl);
				CloseVideo(video->f_8);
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
