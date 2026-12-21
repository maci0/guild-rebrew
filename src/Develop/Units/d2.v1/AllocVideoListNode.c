/* clang-format off */
#include <stdlib.h>
#include <string.h>
/* clang-format on */

typedef struct Node Node;

/* SIZE 0x8 */
struct Node {
	Node* next;
	Node* prev;
};

/* clang-format off */
#include "client_video_list.h"
/* clang-format on */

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
