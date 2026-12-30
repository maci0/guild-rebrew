#ifndef SCENE_EVENT_ENTRY_H
#define SCENE_EVENT_ENTRY_H

/* The event-name table is defined in d3_event.c. */
typedef struct SCENE_EVENT_ENTRY {
	char name[0x20];
	int value;
} SCENE_EVENT_ENTRY;
/* SIZE 0x24 */

extern SCENE_EVENT_ENTRY d3_SceneEvents[8];

#endif
