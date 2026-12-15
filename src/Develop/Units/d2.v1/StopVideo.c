#include "Develop/Units/d2.v1/video_list_node.h"
VIDEO_LIST_NODE* FindVideoById(int);

typedef int(__stdcall* VIDEO_STOP_FN)(void*);

int StopVideo(int videoId)
{
	VIDEO_LIST_NODE* node;
	void* obj;

	node = FindVideoById(videoId);
	if (node != 0) {
		obj = node->media_control;
		return ((VIDEO_STOP_FN) ((int*) *(int*) obj)[9])(obj) == 0;
	}
	return 0;
}
