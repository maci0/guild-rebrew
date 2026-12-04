


#include "Develop/DieGildeAddOn/game/entity_slot.h"
int __cdecl abs(int);
#pragma intrinsic(abs)
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl amt_GetEffectiveRoleLevel(unsigned short, int);

/* ADDRESS: GOLDDE 0x005b41b0 */
int __cdecl gm_CanCourtEntity(int actorId, int targetId)
{
	ENTITY_SLOT* actor;
	ENTITY_SLOT* target;

	actor = gm_LookupEntityRecordById(actorId);
	target = gm_LookupEntityRecordById(targetId);
	if (actor == 0 || target == 0) {
		return -0x400;
	}
	if (!(actor->health.u8 > 0)) {
		return -0x401;
	}
	if (!(target->health.u8 > 0)) {
		return -0x402;
	}
	if (target->f_5c != -1 && target->f_5c != actorId) {
		return -0x403;
	}
	if (actor->f_5c != -1 && actor->f_5c != targetId) {
		return -0x404;
	}
	if (actor->f_1b1.u8 > 0) {
		return -0x405;
	}
	if (target->f_1b1.u8 > 0) {
		return -0x406;
	}
	return abs(amt_GetEffectiveRoleLevel(actor->entity_index.u16, 0) - amt_GetEffectiveRoleLevel(target->entity_index.u16, 0)) < 6;
}
