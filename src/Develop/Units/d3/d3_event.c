#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view.h"
#include "Develop/Units/d3/scene_event_entry.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

#include <string.h>

/* --- d3_event.c --- */

/* One slot of the event table of an object or a scene; a table has 7. SIZE 0x84 */
typedef struct D3_EVENT_SLOT {
	int id;
	char name[0x80];
} D3_EVENT_SLOT;

#ifdef REBREW_GOLD
typedef D3_OBJECT_VIEW_GOLD D3_EVENT_OBJECT;
#else
typedef D3_OBJECT_VIEW_TL D3_EVENT_OBJECT;
#endif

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

void bio_wr_int(int, int);
void bio_wr_string(int, char*);
#ifdef REBREW_GOLD
#define vfs_ReadDwordTL bio_rd_int
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#endif

/* LINK folds this with the other functions that only return 1, except in GOLDTL. */
/* ADDRESS: GOLDTL 0x0043b4e0 */
int d3_HandleEventNone(void)
{
	return 1;
}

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
	for (off = 0; off < sizeof(d3_SceneEvents); off += sizeof(SCENE_EVENT_ENTRY), i++) {
		if (eventId == ((SCENE_EVENT_ENTRY*) ((char*) d3_SceneEvents + off))->value) {
			return d3_SceneEvents[i].name;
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
	D3_EVENT_SLOT* e;
	int i;

	if (o == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable == 0) {
				*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable =
					m_alloc(7 * sizeof(D3_EVENT_SLOT), "d3e:RegisterEvent(eventtable)");
			}
			(*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable)[idx].name[0x7f] = 0;
			strncpy((*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable)[idx].name, name, 0x7f);
			(*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable)[idx].id = id;
			return 1;
		}
		if (*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable != 0) {
			e = &(*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable)[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable)[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_free_debug(*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable);
					*(D3_EVENT_SLOT**) &((D3_EVENT_OBJECT*) o)->eventTable = 0;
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
	D3_EVENT_SLOT* e;
	int i;

	if (scene == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(D3_EVENT_SLOT**) (scene + 0x3c8) == 0) {
				*(D3_EVENT_SLOT**) (scene + 0x3c8) =
					m_alloc(7 * sizeof(D3_EVENT_SLOT), "d3e:RegisterSceneEvent(eventtable)");
			}
			(*(D3_EVENT_SLOT**) (scene + 0x3c8))[idx].name[0x7f] = 0;
			strncpy((*(D3_EVENT_SLOT**) (scene + 0x3c8))[idx].name, name, 0x7f);
			(*(D3_EVENT_SLOT**) (scene + 0x3c8))[idx].id = id;
			return 1;
		}
		if (*(D3_EVENT_SLOT**) (scene + 0x3c8) != 0) {
			e = &(*(D3_EVENT_SLOT**) (scene + 0x3c8))[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(D3_EVENT_SLOT**) (scene + 0x3c8))[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_free_debug(*(D3_EVENT_SLOT**) (scene + 0x3c8));
					*(D3_EVENT_SLOT**) (scene + 0x3c8) = 0;
				}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004344f0 */
/* ADDRESS: GOLDDE 0x0043e900 */
void d3_WriteEventTable(int w, D3_EVENT_SLOT* ev)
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
		bio_wr_int(w, n);
		for (i = 0; i < 7; i++) {
			if (ev[i].id != 0) {
				bio_wr_string(w, d3_FindEventName(i));
				bio_wr_string(w, ev[i].name);
			}
		}
	}
	else {
		bio_wr_int(w, 0);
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

	vfs_ReadDwordTL(r, &n);
	for (i = 0; i < n; i++) {
		bio_rd_string(r, name);
		id = d3_FindSceneEventId(name);
		bio_rd_string(r, val);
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

	vfs_ReadDwordTL(r, &n);
	for (i = 0; i < n; i++) {
		bio_rd_string(r, name);
		id = d3_FindSceneEventId(name);
		bio_rd_string(r, val);
		d3e_RegisterSceneEvent(
			((char*) d3_ActiveScene),
			id,
			(*(D3_EVENT_HANDLER_FN*) &d3e_EventHandlerResolver)(((char*) d3_ActiveScene), id, val),
			val
		);
	}
}
