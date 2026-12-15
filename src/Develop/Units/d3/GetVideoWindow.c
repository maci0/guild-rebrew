#include "Develop/Units/d2.v1/video_list_node.h"
VIDEO_LIST_NODE* FindVideoById(int);

int GetVideoWindow(int id)
{
	VIDEO_LIST_NODE* videoNode;

	videoNode = FindVideoById(id);
	if (videoNode != 0) {
		return (int) videoNode->f_114;
	}
	return 0;
}
