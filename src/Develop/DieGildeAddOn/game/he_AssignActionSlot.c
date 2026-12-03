#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"

extern char gm_EntitySlotTable[];
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern char* g_entity_type_table;
extern char d3_Universes[];
extern float g_696540[];
extern float g_696550[];
extern char s_6a2e68[];
extern char s_6a2e70[];
extern char s_6a2e78[];

extern void __cdecl he_AddActionActor(int, char*);
extern void __cdecl he_RemoveActionActor(int, char*);
extern void __cdecl gm_CountBuildingWorkers(char*);
extern int __cdecl he_CountActionActors(char*);
extern void __cdecl he_FreeAction(char*);
extern int __cdecl cm_SendSetHE(char, char*);
extern void __cdecl cm_BeginPacketFieldDelta(char*, int);
extern int __cdecl cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
extern void __cdecl cm_SendSetAttribute(void);
extern char* __cdecl ch_CreateAction(char*, int, ...);
extern int __cdecl gm_GetSeason(int*);
extern int __cdecl init_EnsureObjektSceneContext(char*);
extern int __cdecl init_AllocateGebaeudeSceneSlot(unsigned char*);
extern void* __cdecl evt_FindScriptById(int);
extern void __cdecl evt_RequestScriptExit(char*);
extern int __cdecl main_RunFrameLoop(void);

/* SIZE 0x188 */
typedef struct {
	unsigned short id;	/* +0x00 */
	char pad02[2];
	int handle;		/* +0x04 */
	char pad08[0x164];
	char* active;		/* +0x16c */
	char pad170[0xc];
	char* shown;		/* +0x17c */
	char pad180[4];
	char* owner;		/* +0x184 */
} ACTION_SLOT_VIEW;

/* SIZE 0x24d */
typedef struct {
	unsigned char type;	/* +0x00 */
	char pad1[0x27];
	int object;		/* +0x28 */
	char pad2c[0x5c];
	int field88;		/* +0x88 */
} ACTION_CONTEXT_REC;


/* Shows one entity of the scene slot and queues the matching action; the
 * object type selects one of two scene-hook paths, then the shown object is
 * replaced by a4. */
/* ADDRESS: GOLDTL 0x00529160 */
/* ADDRESS: GOLDDE 0x00512370 */
void __cdecl he_AssignActionSlot(unsigned char* activeRec, char* sceneObj, int index, unsigned char* newShown)
{
	unsigned char* old;
	ENTITY_RECORD_VIEW* slot;
	ACTION_CONTEXT_REC* rec;
	ACTION_CONTEXT_REC* owner;
	char* r;
	void* o;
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
	old = (unsigned char*) slot->ptr_17c;
	if (old == newShown) {
		return;
	}
	if (activeRec == 0) {
		activeRec = (unsigned char*) slot->ptr_16c;
	}
	if (sceneObj != 0) {
		rec = (ACTION_CONTEXT_REC*) ((unsigned char*) g_entity_type_table + (unsigned int) *activeRec * 0x24d);
		if (*(short*) sceneObj != 0xfd) {
			contextIdx = init_EnsureObjektSceneContext(sceneObj);
		} else {
			contextIdx = init_AllocateGebaeudeSceneSlot(activeRec);
		}
		cls = gm_GetSeason((int*) &gm_GameTime);
		tick = (*(int*) &gm_GameTimeHour) & 0xffff;
		if ((((float) (int) tick < g_696550[cls] && g_696540[cls] <= (float) (int) tick)
		     || rec->type == 4 || rec->type == 0x13 || rec->type == 0x1d)
		    && contextIdx >= 0 && (owner = (ACTION_CONTEXT_REC*) slot->ptr_184) != 0
		    && (char*) (d3_Universes + contextIdx * 0x3dc) != (char*) owner->field88) {
			r = ch_CreateAction((char*) owner, 0x33, contextIdx, *(int*) (activeRec + 1), *(int*) (sceneObj + 2));
			strcpy(r + 0x70, "sv_ChangePlayerHE");
			r = ch_CreateAction((char*) slot->ptr_184, 0x39, contextIdx);
			strcpy(r + 0x70, "sv_ChangePlayerHE");
			obj = ((ACTION_CONTEXT_REC*) slot->ptr_184)->object;
			if (obj != -1) {
				o = evt_FindScriptById(obj);
				if (o != 0) {
					evt_RequestScriptExit((char*) o);
				}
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
		case 20:
		case 21:
		case 140:
			owner = (ACTION_CONTEXT_REC*) slot->ptr_184;
			if (owner != 0) {
				obj = owner->object;
				if (obj != -1) {
					evt_RequestScriptExit((char*) evt_FindScriptById(obj));
				}
			}
			if (*(int*) (old + 0x70) < 3) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				*(int*) (old + 0x70) = -1;
			}
			break;
		case 22:
		case 136:
		case 137:
		case 141:
		case 143:
			gm_CountBuildingWorkers((char*) old);
			if (he_CountActionActors((char*) old) <= 0) {
				*(pos14_7f4c00*) (old + 0x52) = gm_GameTime;
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 40:
			if (he_CountActionActors((char*) old) <= 0) {
				cm_SendSetHE(-1, (char*) old);
			}
			break;
		case 72:
		case 73:
		case 117:
		case 161:
			he_FreeAction((char*) old);
			break;
		}
	} else if ((owner = (ACTION_CONTEXT_REC*) slot->ptr_184) != 0 && owner->object != -1) {
		obj = owner->object;
		o = evt_FindScriptById(obj);
		if (o != 0 && (strstr((char*) o, s_6a2e70) != 0 || strstr((char*) o, s_6a2e68) != 0)) {
			evt_RequestScriptExit((char*) o);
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
	} else {
		type = 0;
	}
	if ((slot->ptr_17c == 0 || newShown != 0) && type == 0) {
		return;
	}
	cm_BeginPacketFieldDelta((char*) slot, slot->entity_id);
	cm_AppendCommandSyncField(1, 1, 0x180, &type);
	cm_SendSetAttribute();
	slot->ptr_17c = newShown;
}
