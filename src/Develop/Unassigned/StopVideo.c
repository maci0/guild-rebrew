

#include "Develop/Unassigned/video_list_node.h"
VIDEO_LIST_NODE* __cdecl FindVideoById(int);

typedef int (__stdcall* VIDEO_STOP_FN)(void*);

int __cdecl StopVideo(int videoId)
{
	VIDEO_LIST_NODE* node;
	void* obj;

	node = FindVideoById(videoId);
	if (node != 0) {
		obj = node->f_120;
		return ((VIDEO_STOP_FN) ((int*) *(int*) obj)[9])(obj) == 0;
	}
	return 0;
}
