/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"



#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

void cm_RequestChangeBits(int, int, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00545400 */
/* ADDRESS: GOLDDE 0x00556dc0 */
void he_StartReparatur(char* action)
{
	OBJECT_INSTANCE* subentity;

	subentity = 0;
	*(pos14_7f4c00*) (action + 0xc0) = *(pos14_7f4c00*) (action + 0x44);
	gm_AddTime(
		(pos14_7f4c00*) (action + 0xc0),
		0,
		((HE_ACTION_RECORD*) action)->f_b8 * ((HE_ACTION_RECORD*) action)->f_b0,
		0
	);
	*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) (action + 0x44);
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 0, 1);
	gm_ResolveEntityById(0, (void**) (&subentity), 0, ((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (subentity != 0) {
		if ((subentity->f_13.u8 & 0x20) != 0) {
			he_FreeAction(action);
			return;
		}
		cm_RequestChangeBits(subentity->entity_id.s32, 0x13, 1, 0x20, 0);
	}
	*(pos14_7f4c00*) (action + 0x60) = gm_GameTime;
	((HE_ACTION_RECORD*) action)->f_b4.s32 = subentity->f_12.u8 + ((HE_ACTION_RECORD*) action)->f_b0 < 100
												 ? subentity->f_12.u8 + ((HE_ACTION_RECORD*) action)->f_b0
												 : 100;
}
