typedef struct Node Node;

/* SIZE 0x8 */
struct Node {
	Node* next;
	Node* prev;
};

/* clang-format off */
#include "client_video_list.h"
/* clang-format on */
void free(void* p);

/* ADDRESS: GOLDDETL 0x0041c9a0 */
/* ADDRESS: GOLDDE 0x004236b0 */
void FreeVideoListNode(Node* node)
{
	if (node == 0) {
		return;
	}
	if (node->next != 0) {
		if (node->prev != 0) {
			node->prev->next = node->next;
			node->next->prev = node->prev;
		}
		else {
			node->next->prev = 0;
		}
	}
	else if (node->prev != 0) {
		node->prev->next = 0;
		tp_VideoListHead = node->prev;
	}
	else {
		tp_VideoListHead = 0;
	}
	free(node);
}
