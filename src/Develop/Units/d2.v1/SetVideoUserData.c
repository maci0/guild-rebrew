#include "Develop/Units/d2.v1/video_list_node.h"
VIDEO_LIST_NODE* FindVideoById(int);

int SetVideoUserData(int id, int data)
{
	VIDEO_LIST_NODE* node;

	node = FindVideoById(id);
	if (node != 0) {
		node->user_data = data;
		return 1;
	}
	return 0;
}
