#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include <string.h>

// SIZE 0x40
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	int id[16];
} Ids;

// SIZE 0x48
typedef struct {
	int who;
	Ids ids;
	int pad;
} Msg;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl cm_RequestRemoveCutsceneParticipant(int, int);
int __cdecl cm_GetCommandStatus(int);
void __cdecl cm_StepCommandQueue(void);
void __cdecl cm_SendLogAction(char*);
int __cdecl cm_RequestCutsceneReady(Msg*);
void __cdecl cm_SendTraceEnd(char*);


/* ADDRESS: GOLD 0x004e4b50 */
/* ADDRESS: GOLDTL 0x004e64e0 */
/* ADDRESS: GOLDDE 0x004d2d30 */
int __cdecl cut_CutsceneReady(int* c)
{
	Msg m;
	ENTITY_SLOT* o;
	int i;
	int h;

	memset(&m, 0, sizeof(m));
	if ((*((unsigned char*) c + 0x26) & 0x80) == 0) {
		h = -1;
		for (i = 0; i < *((unsigned char*) c + 0x30); i++) {
			if (c[13 + i] != -1) {
				o = gm_LookupEntityRecordById(c[13 + i]);
				if (o == 0 || (o->cutscene_id != -1 && o->cutscene_id != c[0] && (o->entity_state.c == 6 || o->entity_state.c == 7)))
					h = cm_RequestRemoveCutsceneParticipant(c[0], c[13 + i]);
			}
		}
		if (h != -1) {
			do {
				if (cm_GetCommandStatus(h) != 0)
					break;
				cm_StepCommandQueue();
			} while (1);
		}
	} else {
		for (i = 0; i < *((unsigned char*) c + 0x30); i++) {
			if (c[13 + i] != -1) {
				o = gm_LookupEntityRecordById(c[13 + i]);
				if (o != 0 && o->cutscene_id != -1 && o->cutscene_id != c[0] && (o->entity_state.c == 6 || o->entity_state.c == 7))
					return 0;
			}
		}
	}
	if (cut_CheckMaster(c) == 0)
		return -1;
	m.who = c[0];
	m.ids = *(Ids*) (c + 13);
	cm_SendLogAction("cut_CutsceneReady");
	h = cm_RequestCutsceneReady(&m);
	cm_SendTraceEnd("cut_CutsceneReady");
	while (cm_GetCommandStatus(h) == 0)
		cm_StepCommandQueue();
	return cm_GetCommandStatus(h) != 2;
}
