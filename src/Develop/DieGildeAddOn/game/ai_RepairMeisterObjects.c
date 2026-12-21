#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <string.h>
#pragma pack(push, 1)
typedef struct {
	int x00;
	unsigned short x04;
	int x06;
	int x0a;
} SIM_CLOCK_489920;
#pragma pack(pop)

int gm_CanEvaluateMaster(char* e);
int gm_RandomMod(unsigned short n);
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, int filter_kind, ...);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
void gm_AddTime(SIM_CLOCK_489920* clock, int arg2, int arg3, int arg4);
void cm_SendCopyEntityData(int msg);

/* ADDRESS: GOLD 0x0048a370 */
/* ADDRESS: GOLDTL 0x00489920 */
/* ADDRESS: GOLDDETL 0x004787f0 */
/* ADDRESS: GOLDDE 0x0048a380 */
void ai_RepairMeisterObjects(ENTITY_SLOT* e)
{
	BUILDING_RECORD* o;
	OBJECT_INSTANCE* q;

	if (gm_CanEvaluateMaster((char*) e) == 0) {
		return;
	}
	if ((e->f_1b4.u8 & 1) == 0) {
		return;
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	q = gm_QueryEntities(o->object_list_head.s32, 3, 6, 4, 0x1d, 3, o->slot_index.u16);
	if (q == 0) {
		return;
	}
	do {
		if ((unsigned char) q->f_12.c < (gm_RandomMod(0x20) & 0xffff) + 0x28) {
			char s[0xf8];
			memset(s, 0, sizeof(s));
			o = (BUILDING_RECORD*) e->home_building.p;
			s[4] = 0x10;
			((HE_MESSAGE_HEADER*) s)->f_8.s32 = *(int*) (o->slot_index.u16 * 0x21c + ((int) &gm_GameTime + 0xa4));
			((HE_MESSAGE_HEADER*) s)->f_c.s32 = o->entity_id.s32;

			s[0x36] = 1;
			*(pos14_7f4c00*) (s + 0x28) = gm_GameTime;
			gm_AddTime((SIM_CLOCK_489920*) (s + 0x28), 0, 0, 10);
			*(int*) (s + 0x58) = q->entity_id.s32;
			*(int*) (s + 0x64) = 5;
			*(int*) (s + 0x84) = 0;
			*(int*) (s + 0x5c) = 100 - q->f_12.u8;
			cm_SendCopyEntityData((int) s);
		}
		q = gm_NextEntityQueryMatch();
	} while (q != 0);
}
