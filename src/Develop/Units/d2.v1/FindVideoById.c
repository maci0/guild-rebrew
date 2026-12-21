/* clang-format off */
#include "client_video_list.h"
/* clang-format on */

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
