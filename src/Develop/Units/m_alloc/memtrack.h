#ifndef MEMTRACK_H
#define MEMTRACK_H

/* m_TrackedSlotArray holds m_TrackedSlotCapacity records. Each block points
 * to its allocation group. */
#include "Develop/Units/m_alloc/group_node.h"

typedef struct {
	struct ALLOC_GROUP_NODE* pool;
	char* tag;
	void* ptr;
	int size;
} TRACKED_MEMORY_BLOCK;
/* SIZE 0x10 */

#endif
