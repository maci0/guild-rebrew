#ifndef CLIENT_VIDEO_LIST_H
#define CLIENT_VIDEO_LIST_H

/* Inferred declaration home. The complete node and storage owner are unknown.
 * Canonical head type for all video-list users; per-file redeclarations
 * (e.g. char[]) conflict with this view. Head is one pointer (4 bytes):
 * GOLD 0x6323a4, GOLDTL 0x6b6f84, GOLDDE 0x6602a4 (DIR32 in
 * AllocVideoListNode/FreeVideoListNode), each between
 * m_TrackedSlotArray and msx_PerfCounterFreq in .data. */
struct Node;
extern struct Node* tp_VideoListHead;

#endif /* CLIENT_VIDEO_LIST_H */
