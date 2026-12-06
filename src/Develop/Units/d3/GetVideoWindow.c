

#include "Develop/Units/d2.v1/video_list_node.h"
VIDEO_LIST_NODE* FindVideoById(int);

int GetVideoWindow(int id)
{
	VIDEO_LIST_NODE* p;

	p = FindVideoById(id);
	if (p != 0) {
		return (int) p->f_114;
	}
	return 0;
}
