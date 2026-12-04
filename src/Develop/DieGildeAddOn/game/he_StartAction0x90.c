


#include <string.h>

// SIZE 0xf8
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int who;
	int other;
	int value;
	char pad64[0x94];
};

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"







extern pos14_7f4c00 gm_GameTime;


char* __cdecl he_StartHandlungSearch(int, ...);
char* __cdecl he_fn_Handlung(void);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl cm_SendCopyEntityData(struct msg*);
void __cdecl gm_ModifyHealth(int, int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDE 0x00560560 */
void __cdecl he_StartAction0x90(char* u)
{
	struct msg m;
	char* o;

	((HE_ACTION_RECORD*) u)->f_70 = 0;
	if (u[0x78] & 4) {
		return;
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	for (o = he_StartHandlungSearch(2, 0, 0x90, 3, ((HE_ACTION_RECORD*) u)->f_10); o != 0; o = he_fn_Handlung()) {
		if (o != u) {
			((HE_ACTION_RECORD*) u)->f_84 = cm_SendSetHE(-1, u);
			return;
		}
	}
	memset(&m, 0, sizeof(m));
	m.owner = ((HE_ACTION_RECORD*) u)->owner;
	m.target = ((HE_ACTION_RECORD*) u)->f_ac.s32;
	m.when = gm_GameTime;
	m.kind = 0x91;
	m.code = 0xa;
	m.who = ((HE_ACTION_RECORD*) u)->serial;
	m.other = -1;
	m.value = ((HE_ACTION_RECORD*) u)->f_b0;
	cm_SendCopyEntityData(&m);
	((HE_ACTION_RECORD*) u)->f_b8 = 0;
	if (((HE_ACTION_RECORD*) u)->f_b4.s32 > 2) {
		((HE_ACTION_RECORD*) u)->f_b4.s32 = 2;
	}
	if (((HE_ACTION_RECORD*) u)->f_b0 > 2) {
		((HE_ACTION_RECORD*) u)->f_b0 = 2;
	}
	gm_ModifyHealth(((ENTITY_RECORD*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house].entity_id, -((((HE_ACTION_RECORD*) u)->f_b4.s32 + 2) * (((HE_ACTION_RECORD*) u)->f_b0 + 2)));
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
	cm_SendSetHE(0, u);
}
