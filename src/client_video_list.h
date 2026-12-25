#ifndef CLIENT_VIDEO_LIST_H
#define CLIENT_VIDEO_LIST_H

/* Canonical video-list head (4B ptr: GOLD 0x6323a4, GOLDTL 0x6b6f84,
 * GOLDDETL 0x6602a4, between m_TrackedSlotArray and msx_PerfCounterFreq).
 * Full 0x148B node layout is VIDEO_LIST_NODE in Develop/Units/d2.v1/video_list_node.h
 * (+0 next, +4 prev, +8 id, +0x114 hwnd, +0x118 user_data, +0x120 control).
 * Kept as struct Node* so Alloc/FreeVideoListNode private Node views stay compatible. */
struct Node;
extern struct Node* tp_VideoListHead;

#endif /* CLIENT_VIDEO_LIST_H */
