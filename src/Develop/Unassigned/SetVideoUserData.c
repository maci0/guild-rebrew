

#include "Develop/Unassigned/video_list_node.h"
VIDEO_LIST_NODE* __cdecl FindVideoById(int);

int __cdecl SetVideoUserData(int id, int data)
{
	VIDEO_LIST_NODE* node;

	node = FindVideoById(id);
	if (node != 0) {
		node->f_118 = data;
		return 1;
	}
	return 0;
}
