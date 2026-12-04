


#include "Develop/DieGildeAddOn/game/entity_slot.h"
unsigned short __cdecl gm_RandomMod(int);
#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLDDE 0x0053fd20 */
void __cdecl ch_PlayRandomGesture(ENTITY_SLOT* o)
{
	switch (gm_RandomMod(4)) {
	case 0:
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
		break;
	case 1:
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/herranwinken", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
		break;
	case 2:
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/kinn_kratzen", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
		break;
	case 3:
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/durch_haar_fahr", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/herranwinken", 1);
		cm_RequestPlayAnimation(o->entity_id.s32, "gestik/haende_reiben", 1);
		break;
	}
}
