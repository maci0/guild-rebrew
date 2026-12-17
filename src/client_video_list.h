#ifndef CLIENT_VIDEO_LIST_H
#define CLIENT_VIDEO_LIST_H

/* Canonical head declaration for all video-list users; per-file
 * redeclarations (e.g. char[]) conflict with this view. Head is one
 * pointer (4 bytes): GOLD 0x6323a4, GOLDTL 0x6b6f84, GOLDDETL 0x6602a4
 * (DIR32 in AllocVideoListNode/FreeVideoListNode), each between
 * m_TrackedSlotArray and msx_PerfCounterFreq in .data.
 *
 * The complete node layout is evidenced across callers and is defined
 * as VIDEO_LIST_NODE (0x148 bytes) in
 * Develop/Units/d2.v1/video_list_node.h: next at +0 and prev at +4 in
 * Alloc/FreeVideoListNode (the private struct Node views there, and in
 * ShutdownVideo, agree on those offsets); id at +8 in FindVideoById and
 * CloseVideo(video->video_id) in VideoWindowProc; hwnd at +0x114 in
 * FindVideoByWindow, PlayVideo and GetVideoWindow; user data at +0x118
 * in SetVideoUserData; control object at +0x120 in PlayVideo, StopVideo
 * and VideoWindowProc. The head stays struct Node* here: retyping it to
 * VIDEO_LIST_NODE* would make Alloc/FreeVideoListNode assign between
 * incompatible pointer types (their private Node views are out of this
 * header's scope), so member access belongs in TUs that include
 * video_list_node.h. */
struct Node;
extern struct Node* tp_VideoListHead;

#endif /* CLIENT_VIDEO_LIST_H */
