#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/Units/d3/d3sm_map_record.h"
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif
void __cdecl d3_SetNodePosition(char*, int*);
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#ifdef REBREW_GOLD
void __cdecl d3_UpdateObjectLighting(char*);
#endif
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/ch_motion.h"

#include "Develop/Units/d3/d3_object.h"

#ifdef REBREW_GOLD
#define fcn_00443900 fcn_00447fd0
#define d3_GetContextIndex d3_GetSceneContextIndex
#define ch_EnsureCharacterMeshes ch_EnsureCharacterMeshes
#define ch_RunAnimationScript ch_RunAnimationScript
#endif

int __cdecl d3_GetContextIndex(void*);
void __cdecl ch_EnsureCharacterMeshes(char*);
CH_ACTION_RECORD* __cdecl ch_CreateQueuedAction(char*, void (__cdecl*)(), unsigned char, int, ...);
void __cdecl evt_LogScriptError(char*, int, const char*);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>

char* __cdecl d3sm_GetObjectSuperMap(char*);
#include "Develop/Units/d3/client_scene_transform.h"
float __cdecl d3_ComputeYawToTarget(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);
char __cdecl d3sm_3D2SuperMap(char*, float*, int*, int*, float*);
void __cdecl d3_GetFloorHeight(char*, float*, int, int*, int*, float*);
extern float flt_0_0;
#include "Develop/Units/d3/d3_animation.h"

#include "Develop/Units/d3/d3_camera.h"
extern char d3_Universes[];

char __cdecl d3_SetObjectVisible(char*, char);

void __cdecl d3_SetNodePosition(char*, int*);
void __cdecl d3_SetObjectRotation(char*, float*);
void __cdecl vfs_ToSlashes(char*);
int __cdecl d3_RemoveObjectAnim(char*);





extern char str_empty[];
D3_OBJECT* __cdecl d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
void __cdecl d3_InvalidateSubTreeFlags(char*, int);
void __cdecl ch_PreloadCharacterMotions(char*, int, ...);
void __cdecl d3_PreloadLowPolyAnims(char*, int, ...);




#ifndef REBREW_SERVER
#include <stdarg.h>
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/Error/error_message.h"

#ifdef REBREW_GOLD
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#define ch_UNIVERSE_STRIDE 0x3dc
#endif


extern char* ch_ActionQueuePool;

/* ADDRESS: GOLDDE 0x00404490 */
CH_QUEUE_SLOT* __cdecl ch_GetFreeQueueEntry(void)
{
	int i;

	for (i = 0; i < 2000;) {
		if (((CH_QUEUE_SLOT*)ch_ActionQueuePool)[i++].belegt == 0) {
			break;
		}
	}
	if (i >= 2000) {
		return 0;
	}
	return &((CH_QUEUE_SLOT*)ch_ActionQueuePool)[i - 1];
}


/* ADDRESS: GOLDDE 0x004044d0 */
int __cdecl ch_RemoveQueueEntry(char* task)
{
    char* next;
    char* previous;
    char* owner;

    if (task == 0) {
        return 0;
    }
    next = *(char**) (task + 0x28);
    if (next == 0) {
        owner = *(char**) (task + 0x14);
        if (owner != 0 && task == *(char**) (owner + 0x128)) {
            *(char**) (owner + 0x128) = next;
            goto clear;
        }
    }
    previous = *(char**) (task + 0x24);
    if (previous != 0) {
        *(char**) (previous + 0x28) = next;
    }
    next = *(char**) (task + 0x28);
    if (next != 0) {
        *(char**) (next + 0x24) = previous;
    }
    if (previous == 0) {
        owner = *(char**) (task + 0x14);
        if (owner != 0) {
            *(char**) (owner + 0x128) = next;
        }
    }
clear:
    memset(task, 0, 0x194);
    return 1;
}


#include "Develop/Units/m_alloc/m_alloc.h"


/* ADDRESS: GOLDDE 0x00404540 */
int __cdecl ch_ClearActionQueue(void* character)
{
	void* e;

	e = *(void**) ((char*) character + 0x128);
	while (e != 0) {
		if (*((char*) e + 9) == 0x2d && *(int*) ((char*) e + 0xf4) != 0) {
			m_FreeTracked((void*) *(int*) ((char*) e + 0xf4));
			*(int*) ((char*) e + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(e);
		e = *(void**) ((char*) character + 0x128);
	}
	return 1;
}

/* Original character.c placement is inferred from the ch_ subsystem. */


/* ADDRESS: GOLDDE 0x004045e0 */
char* __cdecl ch_InsertAction(char* object, char* position, int kind, ...)
{
    /* Native initializes this fallback value only for an unregistered kind. */
    int original_kind;
    CH_ACTION_RECORD* action;
    char* previous;
    int i;
    va_list arguments;

    if (position == 0) {
        return 0;
    }
    if (ch_ActionDefinitions[kind].handler == 0) {
        original_kind = kind;
        kind = 0;
    }
    action = (CH_ACTION_RECORD*) ch_GetFreeQueueEntry();
    if (action == 0) {
        ReportClientMessage("ch_InsertAction(): Could not ch_GetFreeQueueEntry()");
        return 0;
    }
    previous = *(char**) (position + 0x24);
    *(char**) (position + 0x24) = (char *) action;
    action->vorherige.p = previous;
    action->naechste.p = position;
    if (previous != 0) {
        *(char**) (previous + 0x28) = (char *) action;
    } else {
        *(char**) (*(char**) (position + 0x14) + 0x128) = (char *) action;
    }
    action->ausfuehren.s32 = ch_ActionDefinitions[kind].handler;
    action->besitzer = object;
    action->art.c = kind;
    action->zustand = 0;
    va_start(arguments, kind);
    for (i = 0; i < ch_ActionDefinitions[(unsigned char) action->art.c].param; i++) {
        ((int*) (((char *) action) + 0x30))[i] = va_arg(arguments, int);
    }
    va_end(arguments);
    if (kind == 0x33) {
        i = -1;
        if ((action->parameter == 0 && action->unbekannt_034 != i) ||
            (action->parameter != 0 && action->unbekannt_034 == i)) {
            ReportClientMessage("ch_InsertAction(): move2universe: invalid combination of ids and universeindex");
            ch_RemoveQueueEntry((char *) action);
            return 0;
        }
    } else if (kind == 0x2d) {
        int x;
        int y;
        int universe;

        if ((x = action->parameter) < 0 || x > 256 ||
            (y = action->unbekannt_034) < 0 || y > 256 ||
            (universe = action->unbekannt_038) < 0 || universe > 64 ||
            d3_Universes[universe * ch_UNIVERSE_STRIDE + 0x3d5] != 0) {
            ch_RemoveQueueEntry((char *) action);
            return 0;
        }
        if (*(int*) (*(char**) (object + 0x88) + 0xb0) != 0 &&
            (x > *(int*) (d3_Universes + universe * ch_UNIVERSE_STRIDE + 0xb4) ||
             y > *(int*) (d3_Universes + universe * ch_UNIVERSE_STRIDE + 0xb4))) {
            ch_RemoveQueueEntry(position);
            return 0;
        }
    } else if (kind == 0) {
        action->parameter = original_kind;
    }
    action->merkmale.c = 0;
    ch_ValidateActionLinks(object, action);
    return (char *) action;
}

#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/d3/client_scene_loader.h"

/* Drops an object onto the ground of its map cell; returns the cell type. */
/* ADDRESS: GOLDDE 0x004047b0 */
int __cdecl ch_PlaceOnGround(void* object, int force)
{
	char* obj;
	char* map;
	char* node;
	int cell;
	int result;
	int row;
	int col;
	float height;
	float pos[4];

	obj = object;
	map = d3sm_GetObjectSuperMap(obj);
	node = *(char**) (obj + 0x34);
	result = 0;
	if (map != 0) {
		*(int*) &pos[0] = *(int*) (node + 0x4c);
		*(int*) &pos[1] = *(int*) (node + 0x50);
		*(int*) &pos[2] = *(int*) (node + 0x54);
		if (d3sm_3D2SuperMap(map, pos, &col, &row, &height)) {
			cell = *(int*) (((D3SM_MAP_RECORD*) map)->f_24.p + (((D3SM_MAP_RECORD*) map)->f_20 * row + col) * 0x1c);
			if (force != 0 || (cell != 0 && cell != 0xd)) {
				if (*(int*) (*(char**) (obj + 0x88) + 0xac) != 0) {
					d3_GetFloorHeight(*(char**) (*(char**) (obj + 0x88) + 0xac), pos, 1, &col, &row, &height);
				}
				if (d3_GetContextIndex(*(void**) (obj + 0x88)) == 0) {
					pos[1] = height + 3.0f;
				} else {
					pos[1] = height;
				}
				d3_SetNodePosition(node, (int*) pos);
			}
			result = cell;
		} else {
			result = 0;
		}
	}
	return result;
}


/* ADDRESS: GOLDDE 0x004048c0 */
int __cdecl ch_ExecuteAction(char* e)
{
	CH_ACTION* t;
	char* s;

	if (*(CH_ACTION**) (e + 0x128) == 0) {
		return 0;
	}
	t = *(CH_ACTION**) (e + 0x128);
	if (t != 0 && t->besitzer != 0 && t->ausfuehren != 0) {
		t->ausfuehren(t);
		t->zustand++;
		if (t->abschluss != 0) {
			s = *(char**) (e + 0x70);
			if (s != 0 && *(int*) (e + 0x80) == 0 &&
			    (int) e[0x85] != *(unsigned char*) (s + 0x6c) &&
			    *(int*) s >= (int) t->stufe) {
				t->abschluss(t);
				e[0x85] = *(*(char**) (e + 0x70) + 0x6c);
			}
		}
	}
	return 1;
}


int __cdecl ch_QueueStandUpAnimation(char* p, char* s);


/* ADDRESS: GOLDDE 0x00405350 */
int __cdecl ch_CancelActionQueue(char* e)
{
	CH_ACTION* t;

	if (e == 0) {
		return 0;
	}
	t = *(CH_ACTION**) (e + 0x128);
	if (t == 0) {
		return 0;
	}
	t->unbekannt_190 = 1;
	while (t->naechste != 0) {
		ch_RemoveQueueEntry((char*) t->naechste);
	}
	if ((*(unsigned char*) (e + 0x8c) & 0x10) != 0) {
		ch_QueueStandUpAnimation(e, "sitzend/aufstehen");
	}
	return 1;
}


#undef ch_UNIVERSE_STRIDE
#endif

