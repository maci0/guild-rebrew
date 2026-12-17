#include "Develop/DieGildeAddOn/game/entity_slot.h"
#pragma pack(2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack()

/* SIZE 0xa0 */
struct blob160 {
	int v[0x28];
};

/* SIZE 0x14c */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"

#include <string.h>

/* SIZE 0xf8 */
struct spawn {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int value;
	int params[6];
	struct pos14 pos;
	unsigned char flags;
	char pad37;
	int extra[8];
	struct blob160 blob;
};

extern void (*he_EventCreateHandlers[])(HE_ACTION*);
extern char he_EventDispatchHandlers[];
#include "Develop/client_types.h"

extern unsigned char* he_ActiveActions[];
extern int he_NextEventSerial;
extern int he_MaxActiveEventIndex;
extern int he_ActiveActionCount;

ENTITY_SLOT* gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDETL 0x0052c660 */
HE_ACTION* he_CreateEventFromRequest(struct spawn* t)
{
	ENTITY_SLOT* e;
	int i;
	int j;
	int k;
	HE_ACTION* u;

	e = 0;
	if (t->kind >= 0xa7 || he_EventCreateHandlers[t->kind] == 0 || ((int*) he_EventDispatchHandlers)[t->kind] == 0) {
		return 0;
	}
	if (t->owner != -1) {
		e = gm_LookupEntityRecordById(t->owner);
		if (e == 0) {
			return 0;
		}
	}
	for (i = 0; i < 1024; i++) {
		if ((he_ActionSlots)[i].kind == 0) {
			break;
		}
	}
	if (i == 1024) {
		return 0;
	}
	u = &(he_ActionSlots)[i];
	if (i > he_LastEventSlot) {
		he_LastEventSlot = i;
	}
	if (t->owner == -1) {
		u->owner = -1;
		u->house = 0xffff;
	}
	else {
		u->owner = e->entity_id.s32;
		u->house = e->entity_index.u16;
	}
	if (t->flags & 8) {
		for (j = 0; j < 256; j++) {
			if (((HE_ACTION**) he_ActiveActions)[j] == 0) {
				break;
			}
		}
		if (j == 256) {
			return 0;
		}
		((HE_ACTION**) he_ActiveActions)[j] = u;
		if (j > he_MaxActiveEventIndex) {
			he_MaxActiveEventIndex = j;
		}
	}
	u->kind = t->kind;
	u->serial = he_NextEventSerial++;
	u->unk_10 = t->value;
	for (k = 0; k < 12; k++) {
		u->request_params[k] = t->params[k];
	}
	memcpy(u->position, &t->pos, sizeof(t->pos));
	u->flags = t->flags;
	u->action_state = 0;
	u->slot = 0;
	u->data = 0;
	u->pending_command_id = -1;
	for (k = 0; k < 8; k++) {
		u->actor_entity_ids[k] = t->extra[k];
	}
	memcpy(u->request_payload, &t->blob, sizeof(t->blob));
	he_EventCreateHandlers[t->kind](u);
	he_ActiveActionCount++;
	return u;
}
