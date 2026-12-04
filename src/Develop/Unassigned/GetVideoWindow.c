

#include "Develop/Unassigned/video_list_node.h"
VIDEO_LIST_NODE* __cdecl FindVideoById(int);

int __cdecl GetVideoWindow(int id)
{
	VIDEO_LIST_NODE* p;

	p = FindVideoById(id);
	if (p != 0) {
		return (int) p->f_114;
	}
	return 0;
}
