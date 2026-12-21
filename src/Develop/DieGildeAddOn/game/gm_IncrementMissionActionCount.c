/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"



#include "Develop/DieGildeAddOn/game/mission_ids.h"
/* clang-format on */
typedef struct {
	int f0;
	char pad4[0x18];
	int f1c;
} GM_ACTION_REC;
/* SIZE 0x20 */

/* ADDRESS: GOLDDETL 0x004a2940 */
/* ADDRESS: GOLDDE 0x004b44e0 */
int gm_IncrementMissionActionCount(int entity_id, int kind)
{
	GM_ACTION_REC* p;

	p = gm_FindMissionByEntityId(entity_id);
	if (p == 0) {
		return 0;
	}
	switch (kind) {
	case 0xb:
	case 0x13:
	case 0x17:
	case 0x1c:
	case 0x28:
		if (p->f0 == kind) {
			p->f1c++;
		}
		return 1;
	case gm_MISSION_HAS_THREE_FULLY_EQUIPPED_BUILDINGS:
	case 0xd:
	case 0xe:
	case 0xf:
	case 0x10:
	case 0x11:
	case 0x12:
	case 0x14:
	case 0x15:
	case 0x16:
	case 0x18:
	case 0x19:
	case 0x1a:
	case gm_MISSION_CHECK_SECONDARY_AMOUNT_THRESHOLD:
	case 0x1d:
	case 0x1e:
	case gm_MISSION_HAS_MIN_ENTITY_GOLD:
	case 0x20:
	case gm_MISSION_HAS_THREE_TYPE7_ENTITIES:
	case 0x22:
	case 0x23:
	case 0x24:
	case 0x25:
	case gm_MISSION_HAS_THREE_ENTITY_HOLDINGS:
	case gm_MISSION_HAS_ENTITY_TYPES13_AND_OPTIONAL_OWNERSHIP:
		return 0;
	}
	return 0;
}
