/* clang-format off */
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int, ...);
void* ahm_GetWorkshopOwner(unsigned char*);

#pragma pack(push, 2)
typedef struct {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	pos14_7f4c00 pos;
	unsigned char flag;
	char pad37[0xf8 - 0x37];
} AHM_ACTION_0X98_MSG;
#pragma pack(pop)

void cm_SendCopyEntityData(AHM_ACTION_0X98_MSG*);

/* ADDRESS: GOLDTL 0x005473a0 */
/* ADDRESS: GOLDDETL 0x0052d990 */
/* ADDRESS: GOLDDE 0x0053f370 */
void he_EnsureAhmAction0x98(void)
{
	AHM_ACTION_0X98_MSG msg;
	char* slot;
	BUILDING_RECORD* h;

	h = gm_StartFilteredEntitySearch(1, 5, 0x1e);
	if (h == 0) {
		return;
	}
	do {
		if (he_StartHandlungSearch(2, 0, 0x98, 3, h->entity_id.s32) == 0 &&
			(slot = ahm_GetWorkshopOwner((unsigned char*) h)) != 0) {
			memset(&msg, 0, sizeof(msg));
			msg.type = 0x98;
			msg.seed = *(int*) (slot + 4);
			msg.id = h->entity_id.s32;
			msg.flag = 2;
			msg.pos = *&gm_GameTime;
			cm_SendCopyEntityData(&msg);
		}
		h = gm_FindNextFilteredEntity();
	} while (h != 0);
}
