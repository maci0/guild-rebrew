#include "Develop/DieGildeAddOn/game/entity_slot.h"
void cm_BeginPacketFieldDelta(char* base, int entity_id);
void cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, char* src);
void cm_RequestChangeFloat(int id, int kind, float value);
void cm_RequestChangeAttribute(void);

extern int gm_QueuedCommandCount;

/* ADDRESS: GOLD 0x004fc6f0 */
/* ADDRESS: GOLDTL 0x004fee50 */
/* ADDRESS: GOLDDETL 0x004ea8d0 */
/* ADDRESS: GOLDDE 0x004fc6f0 */
void gm_SetEntityAge(char* o, int v)
{
	float f;
	float x;
	float s;
	float t;
	int n;

	if (o != 0) {
		f = (v & 0xffff);
		if (f <= ((ENTITY_SLOT*) o)->rotation.f32) {
			cm_RequestChangeFloat(
				((ENTITY_SLOT*) o)->entity_id.s32,
				0x1c,
				((ENTITY_SLOT*) o)->pos_z.f32 - ((ENTITY_SLOT*) o)->scale.f32
			);
		}
		else {
			x = ((ENTITY_SLOT*) o)->pos_z.f32;
			s = ((ENTITY_SLOT*) o)->pos_y;
			for (n = (f - ((ENTITY_SLOT*) o)->rotation.f32); n > 0; n--) {
				t = s / x;
				x = x - s + t;
			}
			cm_RequestChangeFloat(((ENTITY_SLOT*) o)->entity_id.s32, 0x1c, x - ((ENTITY_SLOT*) o)->scale.f32);
		}
		cm_BeginPacketFieldDelta(o, ((ENTITY_SLOT*) o)->entity_id.s32);
		cm_AppendPacketFieldDelta(2, 1, 10, (char*) &v);
		cm_RequestChangeAttribute();
		gm_QueuedCommandCount++;
	}
}
