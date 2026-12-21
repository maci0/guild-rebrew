/* clang-format off */
#include "client_video_list.h"
/* clang-format on */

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
