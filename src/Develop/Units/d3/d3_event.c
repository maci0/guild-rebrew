#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/scene_event_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

#include <string.h>

/* --- d3_event.c --- */

/* One slot of the event table of an object or a scene; a table has 7. SIZE 0x84 */
typedef struct Event {
	int id;
	char name[0x80];
} Event;

typedef int (*D3_EVENT_HANDLER_FN)(char*, int, char*);

int d3_GetEventNoneHandler(void);

/* ADDRESS: GOLD 0x005fb800 */
/* ADDRESS: GOLDTL 0x0067a470 */
/* ADDRESS: GOLDDETL 0x00625050 */
/* ADDRESS: GOLDDE 0x005fb800 */
SCENE_EVENT_ENTRY d3_SceneEvents[8] = {
	{"NONE", 0},
	{"TEST", 1},
	{"ZOOM_IN_OBJECT", 2},
	{"ZOOM_OUT_OBJECT", 3},
	{"TEST", 1},
	{"SCENE_ENTER", 4},
	{"SCENE_EXIT", 5},
	{"SCENE_SUPERVISOR", 6},
};

/* ADDRESS: GOLD 0x005fb920 */
/* ADDRESS: GOLDTL 0x0067a590 */
/* ADDRESS: GOLDDETL 0x00625170 */
/* ADDRESS: GOLDDE 0x005fb920 */
int d3e_EventHandlerResolver = (int) d3_GetEventNoneHandler;

void vfs_WriteInt(int, int);
void vfs_WriteCString(int, char*);
#ifdef REBREW_GOLD
int vfs_ReadDword(void* stream, void* dst);
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
/* forward decl removed: vfs_ReadCString from vfs.h */

/* LINK folds this with the other functions that only return 1, except in GOLDTL. */
#if !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0043b4e0 */
int d3_HandleEventNone(void)
{
	return 1;
}
#else
int d3_HandleEventNone(void);
#endif

/* ADDRESS: GOLD 0x0043e6b0 */
/* ADDRESS: GOLDTL 0x0043b4f0 */
/* ADDRESS: GOLDDETL 0x004342a0 */
/* ADDRESS: GOLDDE 0x0043e6b0 */
int d3_GetEventNoneHandler(void)
{
	return (int) d3_HandleEventNone;
}

/* ADDRESS: GOLD 0x0043e6c0 */
/* ADDRESS: GOLDTL 0x0043b500 */
/* ADDRESS: GOLDDETL 0x004342b0 */
/* ADDRESS: GOLDDE 0x0043e6c0 */
int d3_FindSceneEventId(const char* name)
{
	unsigned int i;

	for (i = 0; i < 8; i++) {
		if (strcmpi(name, d3_SceneEvents[i].name) == 0) {
			return d3_SceneEvents[i].value;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0043e710 */
/* ADDRESS: GOLDTL 0x0043b550 */
/* ADDRESS: GOLDDETL 0x00434300 */
/* ADDRESS: GOLDDE 0x0043e710 */
char* d3_FindEventName(int eventId)
{
	int i;
	unsigned off;

	i = 0;
	for (off = 0; off < 0x120; off += 0x24, i++) {
		if (eventId == *(int*) ((char*) d3_SceneEvents + 0x20 + off)) {
			return (char*) d3_SceneEvents + i * 0x24;
		}
	}
	return "NONE";
}

/* ADDRESS: GOLD 0x0043e740 */
/* ADDRESS: GOLDTL 0x0043b580 */
/* ADDRESS: GOLDDETL 0x00434330 */
/* ADDRESS: GOLDDE 0x0043e740 */
char d3_SetObjectEvent(char* o, int idx, int id, char* name)
{
	Event* e;
	int i;

	if (o == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(Event**) (o + 0x1d4) == 0) {
				*(Event**) (o + 0x1d4) = m_alloc(0x39c, "d3e:RegisterEvent(eventtable)");
			}
			(*(Event**) (o + 0x1d4))[idx].name[0x7f] = 0;
			strncpy((*(Event**) (o + 0x1d4))[idx].name, name, 0x7f);
			(*(Event**) (o + 0x1d4))[idx].id = id;
			return 1;
		}
		if (*(Event**) (o + 0x1d4) != 0) {
			e = &(*(Event**) (o + 0x1d4))[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(Event**) (o + 0x1d4))[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_FreeTracked(*(Event**) (o + 0x1d4));
					*(Event**) (o + 0x1d4) = 0;
				}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x0043e820 */
/* ADDRESS: GOLDTL 0x0043b660 */
/* ADDRESS: GOLDDETL 0x00434410 */
/* ADDRESS: GOLDDE 0x0043e820 */
char d3e_RegisterSceneEvent(char* scene, int idx, int id, char* name)
{
	Event* e;
	int i;

	if (scene == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(Event**) (scene + 0x3c8) == 0) {
				*(Event**) (scene + 0x3c8) = m_alloc(0x39c, "d3e:RegisterSceneEvent(eventtable)");
			}
			(*(Event**) (scene + 0x3c8))[idx].name[0x7f] = 0;
			strncpy((*(Event**) (scene + 0x3c8))[idx].name, name, 0x7f);
			(*(Event**) (scene + 0x3c8))[idx].id = id;
			return 1;
		}
		if (*(Event**) (scene + 0x3c8) != 0) {
			e = &(*(Event**) (scene + 0x3c8))[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(Event**) (scene + 0x3c8))[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_FreeTracked(*(Event**) (scene + 0x3c8));
					*(Event**) (scene + 0x3c8) = 0;
				}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004344f0 */
/* ADDRESS: GOLDDE 0x0043e900 */
void d3_WriteEventTable(int w, Event* ev)
{
	int n;
	int i;

	if (ev != 0) {
		n = 0;
		for (i = 0; i < 7; i++) {
			if (ev[i].id != 0) {
				n++;
			}
		}
		vfs_WriteInt(w, n);
		for (i = 0; i < 7; i++) {
			if (ev[i].id != 0) {
				vfs_WriteCString(w, d3_FindEventName(i));
				vfs_WriteCString(w, ev[i].name);
			}
		}
	}
	else {
		vfs_WriteInt(w, 0);
	}
}

/* ADDRESS: GOLD 0x0043e970 */
/* ADDRESS: GOLDTL 0x0043b7b0 */
/* ADDRESS: GOLDDETL 0x00434560 */
/* ADDRESS: GOLDDE 0x0043e970 */
void d3_ReadObjectEvents(void* r, char* o)
{
	int n;
	char val[0x100];
	char name[0x100];
	int i;
	int id;

#ifdef REBREW_GOLD
	vfs_ReadDword(r, &n);
#else
	vfs_ReadDwordTL(r, &n);
#endif
	for (i = 0; i < n; i++) {
		vfs_ReadCString(r, name);
		id = d3_FindSceneEventId(name);
		vfs_ReadCString(r, val);
		if (o != 0) {
			d3_SetObjectEvent(o, id, (*(D3_EVENT_HANDLER_FN*) &d3e_EventHandlerResolver)(o, id, val), val);
		}
	}
}

/* ADDRESS: GOLD 0x0043ea10 */
/* ADDRESS: GOLDTL 0x0043b850 */
/* ADDRESS: GOLDDETL 0x00434600 */
/* ADDRESS: GOLDDE 0x0043ea10 */
void d3e_ReadSceneEvents(void* r)
{
	int n;
	char val[0x100];
	char name[0x100];
	int i;
	int id;

#ifdef REBREW_GOLD
	vfs_ReadDword(r, &n);
#else
	vfs_ReadDwordTL(r, &n);
#endif
	for (i = 0; i < n; i++) {
		vfs_ReadCString(r, name);
		id = d3_FindSceneEventId(name);
		vfs_ReadCString(r, val);
		d3e_RegisterSceneEvent(
			((char*) d3_ActiveScene),
			id,
			(*(D3_EVENT_HANDLER_FN*) &d3e_EventHandlerResolver)(((char*) d3_ActiveScene), id, val),
			val
		);
	}
}
