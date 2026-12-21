/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
void cm_RequestChangeFloat(int, int, float);

/* ADDRESS: GOLDDETL 0x0055e1c0 */
/* ADDRESS: GOLDDE 0x0056fbc0 */
void gm_IncreaseEntityStat(ENTITY_SLOT* entity, int steps)
{
	float f;
	float x;
	float s;
	float t;
	int n;

	if (entity != 0) {
		f = (steps & 0xffff);
		if (f <= entity->rotation.f32) {
			cm_RequestChangeFloat(entity->entity_id.s32, 0x1c, entity->pos_z.f32 - entity->scale.f32);
		}
		else {
			x = entity->pos_z.f32;
			s = entity->pos_y;
			for (n = (f - entity->rotation.f32); n > 0; n--) {
				t = s / x;
				x = x - s + t;
			}
			cm_RequestChangeFloat(entity->entity_id.s32, 0x1c, x - entity->scale.f32);
		}
	}
}
