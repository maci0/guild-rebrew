#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern pos14_7f4c00 gm_GameTime;
extern char* g_entity_type_table;
extern char d3_Universes[];
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern char s_6a2e68[];
extern char s_6a2e70[];
extern char gm_EntitySlotTable[];

extern void he_FreeAction(char*);
extern int cm_SendSetHE(char, char*);
extern void cm_BeginPacketFieldDelta(char*, int);
extern int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
extern void cm_SendSetAttribute(void);
extern char* ch_CreateAction(char*, int, ...);
extern int gm_GetSeason(int*);
extern int init_EnsureObjektSceneContext(char*);
extern int init_AllocateGebaeudeSceneSlot(unsigned char*);
extern void* evt_FindScriptById(int);
extern void evt_RequestScriptExit(char*);
extern int he_CountActionActors(char*);
extern void he_RemoveActionActor(int, char*);
extern void he_AddActionActor(int, char*);
extern void gm_CountBuildingWorkers(char*);

/* SIZE 0x21c */
typedef struct {
	unsigned short entity_index; /* +0x00 */
	int entity_id;               /* +0x04 */
	char pad08[0x164];
	char* ptr_16c; /* +0x16c */
	char pad170[0xc];
	unsigned char* assigned_action; /* +0x17c */
	char pad180[4];
	char* ptr_184; /* +0x184 */
	char pad188[0x94];
} SLOT_VIEW;

/* SIZE 0x24d */
typedef struct {
	unsigned char type; /* +0x00 */
	char pad1[0x27];
	int object; /* +0x28 */
	char pad2c[0x5c];
	int field88; /* +0x88 */
} ACTION_CONTEXT_REC;

/* Shows one entity of the scene slot and queues the matching action; the
 * object type selects one of two scene-hook paths, then the shown object is
 * replaced by a4. */
/* ADDRESS: GOLD 0x005242a0 */
void he_AssignActionSlot(BUILDING_RECORD* activeRec, char* sceneObj, int index, unsigned char* newShown)
{
	unsigned char* old;
	SLOT_VIEW* slot;
	ACTION_CONTEXT_REC* rec;
	int contextIdx;
	int cls;
	int obj;
	char* script;
	unsigned int tick;
	unsigned char type;

	type = 0;
	if (index >= 0x300) {
		return;
	}
	slot = &((SLOT_VIEW*) gm_EntitySlotTable)[index];
	old = slot->assigned_action;
	if (old == newShown) {
		return;
	}
	if (activeRec == 0) {
		activeRec = (BUILDING_RECORD*) slot->ptr_16c;
	}
	if (sceneObj != 0) {
		rec = (ACTION_CONTEXT_REC*) ((unsigned char*) g_entity_type_table + (unsigned int) activeRec->type.u8 * 0x24d);
		if (*(short*) sceneObj != 0xfd) {
			contextIdx = init_EnsureObjektSceneContext(sceneObj);
		}
		else {
			contextIdx = init_AllocateGebaeudeSceneSlot((unsigned char*) activeRec);
		}
		cls = gm_GetSeason((int*) &gm_GameTime);
		tick = (*(int*) &gm_GameTimeHour) & 0xffff;
		if ((((float) (int) tick < gm_BuildingCloseHours[cls] && gm_BuildingOpenHours[cls] <= (float) (int) tick) ||
			 rec->type == 4 || rec->type == 0x13 || rec->type == 0x1d) &&
			contextIdx >= 0 && slot->ptr_184 != 0 &&
			(int) (d3_Universes + contextIdx * 0x3e0) != ((ACTION_CONTEXT_REC*) slot->ptr_184)->field88) {
			rec = (ACTION_CONTEXT_REC*)
				ch_CreateAction(slot->ptr_184, 0x33, contextIdx, activeRec->entity_id.s32, *(int*) (sceneObj + 2));
			strcpy((char*) rec + 0x70, "sv_ChangePlayerHE");
			rec = (ACTION_CONTEXT_REC*) ch_CreateAction(slot->ptr_184, 0x39, contextIdx);
			strcpy((char*) rec + 0x70, "sv_ChangePlayerHE");
			obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
			if (obj != -1) {
				script = evt_FindScriptById(obj);
				if (script != 0) {
					evt_RequestScriptExit(script);
				}
			}
		}
	}
	if (old != 0) {
		he_RemoveActionActor(slot->entity_index, (char*) old);
		/* NOLINTBEGIN(bugprone-branch-clone): the native code has these arms in this order. */
		switch (*old) {
		case 3:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 4:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 8:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 9:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 40:
			if (slot->ptr_184 != 0) {
				obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
				if (obj != -1) {
					evt_RequestScriptExit(evt_FindScriptById(obj));
				}
			}
			if (*(int*) (old + 0x70) < 3) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				*(int*) (old + 0x70) = -1;
			}
			break;
		case 20:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 21:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 140:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 72:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 73:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 117:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 161:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 22:
			he_FreeAction((char*) old);
			break;
		case 136:
			he_FreeAction((char*) old);
			break;
		case 137:
			he_FreeAction((char*) old);
			break;
		case 141:
			he_FreeAction((char*) old);
			break;
		case 143:
			he_FreeAction((char*) old);
			break;
		}
		/* NOLINTEND(bugprone-branch-clone) */
	}
	else if (slot->ptr_184 != 0 && ((ACTION_CONTEXT_REC*) slot->ptr_184)->object != -1) {
		obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
		script = evt_FindScriptById(obj);
		if (script != 0 && (strstr(script, s_6a2e70) != 0 || strstr(script, s_6a2e68) != 0)) {
			evt_RequestScriptExit(script);
		}
	}
	if (newShown != 0) {
		he_AddActionActor(slot->entity_index, (char*) newShown);
		switch (*newShown) {
		case 3:
		case 4:
		case 8:
		case 9:
		case 20:
		case 21:
		case 140:
			gm_CountBuildingWorkers((char*) newShown);
			break;
		}
		type = *newShown;
	}
	else {
		type = 0;
	}
	if (slot->assigned_action == 0 || newShown != 0) {
		if (type == 0) {
			return;
		}
	}
	cm_BeginPacketFieldDelta((char*) slot, slot->entity_id);
	cm_AppendCommandSyncField(1, 1, 0x180, &type);
	cm_SendSetAttribute();
	slot->assigned_action = newShown;
}
#else
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern pos14_7f4c00 gm_GameTime;
extern char* g_entity_type_table;
extern char d3_Universes[];
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern char s_6a2e68[];
extern char s_6a2e70[];

extern void he_FreeAction(char*);
extern int cm_SendSetHE(char, char*);
extern void cm_BeginPacketFieldDelta(char*, int);
extern int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
extern void cm_SendSetAttribute(void);
extern char* ch_CreateAction(char*, int, ...);
extern int gm_GetSeason(int*);
extern int init_EnsureObjektSceneContext(char*);
extern int init_AllocateGebaeudeSceneSlot(unsigned char*);
extern void* evt_FindScriptById(int);
extern void evt_RequestScriptExit(char*);

/* SIZE 0x188 */
typedef struct {
	unsigned short id; /* +0x00 */
	char pad02[2];
	int handle; /* +0x04 */
	char pad08[0x164];
	char* active; /* +0x16c */
	char pad170[0xc];
	char* shown; /* +0x17c */
	char pad180[4];
	char* owner; /* +0x184 */
} ACTION_SLOT_VIEW;

/* SIZE 0x24d */
typedef struct {
	unsigned char type; /* +0x00 */
	char pad1[0x27];
	int object; /* +0x28 */
	char pad2c[0x5c];
	int field88; /* +0x88 */
} ACTION_CONTEXT_REC;

/* Shows one entity of the scene slot and queues the matching action; the
 * object type selects one of two scene-hook paths, then the shown object is
 * replaced by a4. */
/* ADDRESS: GOLDTL 0x00529160 */
/* ADDRESS: GOLDDETL 0x00512370 */
/* ADDRESS: GOLDDE 0x00524260 */
void he_AssignActionSlot(BUILDING_RECORD* activeRec, char* sceneObj, int index, unsigned char* newShown)
{
	ENTITY_RECORD_VIEW* slot;
	unsigned char* old;
	ACTION_CONTEXT_REC* rec;
	int contextIdx;
	int cls;
	int obj;
	unsigned int tick;
	unsigned char type;

	type = 0;
	if (index >= 0x300) {
		return;
	}
	slot = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[index];
	old = slot->assigned_action;
	if (old == newShown) {
		return;
	}
	if (activeRec == 0) {
		activeRec = slot->ptr_16c;
	}
	if (sceneObj != 0) {
		rec = (ACTION_CONTEXT_REC*) ((unsigned char*) g_entity_type_table + (unsigned int) activeRec->type.u8 * 0x24d);
		if (*(short*) sceneObj != 0xfd) {
			contextIdx = init_EnsureObjektSceneContext(sceneObj);
		}
		else {
			contextIdx = init_AllocateGebaeudeSceneSlot((unsigned char*) activeRec);
		}
		cls = gm_GetSeason((int*) &gm_GameTime);
		tick = (*(int*) &gm_GameTimeHour) & 0xffff;
		if ((((float) (int) tick < gm_BuildingCloseHours[cls] && gm_BuildingOpenHours[cls] <= (float) (int) tick) ||
			 rec->type == 4 || rec->type == 0x13 || rec->type == 0x1d) &&
			contextIdx >= 0 && slot->ptr_184 != 0 &&
			*(int*) (d3_Universes + contextIdx * 0x3dc) != ((ACTION_CONTEXT_REC*) slot->ptr_184)->field88) {
			rec = (ACTION_CONTEXT_REC*)
				ch_CreateAction(slot->ptr_184, 0x33, contextIdx, activeRec->entity_id.s32, *(int*) (sceneObj + 2));
			strcpy((char*) rec + 0x70, "sv_ChangePlayerHE");
			rec = (ACTION_CONTEXT_REC*) ch_CreateAction(slot->ptr_184, 0x39, contextIdx);
			strcpy((char*) rec + 0x70, "sv_ChangePlayerHE");
			obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
			if (obj != -1) {
				old = evt_FindScriptById(obj);
				if (old != 0) {
					evt_RequestScriptExit(old);
				}
				old = slot->assigned_action;
			}
		}
	}
	if (old != 0) {
		he_RemoveActionActor(slot->entity_index, (char*) old);
		switch (*old) {
		case 3:
		case 4:
		case 8:
		case 9:
			gm_CountBuildingWorkers((char*) old);
			break;
		case 40:
			if (slot->ptr_184 != 0) {
				obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
				if (obj != -1) {
					evt_RequestScriptExit(evt_FindScriptById(obj));
				}
			}
			if (*(int*) (old + 0x70) < 3) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				*(int*) (old + 0x70) = -1;
			}
			break;
		case 20:
		case 21:
		case 140:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 72:
		case 73:
		case 117:
		case 161:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 22:
		case 136:
		case 137:
		case 141:
		case 143:
			he_FreeAction((char*) old);
			break;
		}
	}
	else if (slot->ptr_184 != 0 && ((ACTION_CONTEXT_REC*) slot->ptr_184)->object != -1) {
		obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
		old = evt_FindScriptById(obj);
		if (old != 0 && (strstr((char*) old, s_6a2e70) != 0 || strstr((char*) old, s_6a2e68) != 0)) {
			evt_RequestScriptExit(old);
		}
	}
	if (newShown != 0) {
		he_AddActionActor(slot->entity_index, (char*) newShown);
		switch (*newShown) {
		case 3:
		case 4:
		case 8:
		case 9:
		case 20:
		case 21:
		case 140:
			gm_CountBuildingWorkers((char*) newShown);
			break;
		}
		type = *newShown;
	}
	else {
		type = 0;
	}
	if (slot->assigned_action == 0 || newShown != 0) {
		if (type == 0) {
			return;
		}
	}
	cm_BeginPacketFieldDelta((char*) slot, slot->entity_id);
	cm_AppendCommandSyncField(1, 1, 0x180, &type);
	cm_SendSetAttribute();
	slot->assigned_action = newShown;
}
#endif
