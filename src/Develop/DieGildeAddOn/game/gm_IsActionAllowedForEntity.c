/* Checks that an entity action is allowed: matches the action's class masks
 * against the entity type table and filters the action's entity-id selector. */

#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char* lpGebaeudePROT;
extern char* gm_CityEntity;
extern unsigned int gm_ActionClassMaskHi;
extern unsigned int gm_ActionClassMaskLo;
#if defined(REBREW_GOLD)
#define g_action_class_lo (*(unsigned int*) 0x5eed80)
#define g_action_class_hi (*(unsigned int*) 0x5eed84)
#elif defined(REBREW_GOLDDE)
#define g_action_class_lo gm_ActionClassMaskLo
#define g_action_class_hi gm_ActionClassMaskHi
#else
#define g_action_class_lo (*(unsigned int*) 0x666030)
#define g_action_class_hi (*(unsigned int*) 0x666034)
#endif

/* ADDRESS: GOLDTL 0x005cfd00 */
/* ADDRESS: GOLDDE 0x005b1720 */
int __cdecl gm_IsActionAllowedForEntity(unsigned short* self, int* action, unsigned char* entity)
{
	BUILDING_PROTOTYPE* row;
	int lo;
	int hi;
	int other;
	int match;
	int allow;
	int unlisted;
	int i;
	unsigned short ent_id;

	if (action == 0) {
		return 1;
	}
	if (entity == 0) {
		return 0;
	}
	if (self == 0) {
		return 0;
	}
	if (action[2] == 0 && action[4] == 0) {
		return 1;
	}
	row = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[entity[0]];
	lo = 0;
	hi = 0;
	if (row->category > 0x1f) {
		hi = 1 << (row->category - 0x20);
	} else {
		lo = 1 << row->category;
	}
	if ((g_action_class_lo & lo) || (g_action_class_hi & hi)) {
		if (action[3] & 0x40000000) {
			return 0;
		}
	}
	match = 0;
	allow = 0;
	unlisted = 1;
	other = action[3];
	if ((other & 0x80000000) && (entity[0x5a] & 1)) {
		return 0;
	}
	if ((action[2] == 0 && other == 0) || (lo & action[2]) != 0 || (hi & other) != 0) {
		match = 1;
	}
	if (action[4] == 0) {
		allow = 1;
	} else {
		/* case 0 is unreachable here; the reference dispatch table still
		 * carries its entry, so the compiler's peeled test is reproduced. */
		switch (action[4]) {
		case 0:
			allow = 1;
			break;
		case 1:
			allow = (*(unsigned short*) (entity + 0x27) == 0xffff);
			break;
		case 2:
			allow = (*(unsigned short*) (entity + 0x27) != 0xffff);
			break;
		case 3:
			allow = (*(unsigned short*) (entity + 0x27) == *self
			    || *(unsigned short*) (entity + 0x27) == 0xffff);
			break;
		case 4:
			allow = (*(unsigned short*) (entity + 0x27) == *self);
			break;
		case 5:
			allow = (*(unsigned short*) (entity + 0x27) != *self);
			break;
		case 6:
			allow = (*(unsigned short*) (entity + 0x27) != *self
			    && *(unsigned short*) (entity + 0x27) != 0xffff);
			break;
		case 7:
			allow = (*(unsigned short*) (entity + 0x27) != *self
			    && *(unsigned short*) (entity + 0x27) != *(unsigned short*) gm_CityEntity
			    && *(unsigned short*) (entity + 0x27) != 0xffff);
			break;
		}
	}
	if ((action[5] & 1) && *(unsigned short*) (entity + 0x27) != 0xffff) {
		ent_id = *(unsigned short*) (entity + 0x27);
		for (i = 0; i < 4; i++) {
			if (ent_id == *(unsigned short*) ((char*) action + 0x1c + i * 2)) {
				if (*(unsigned short*) ((char*) action + 0x1c + i * 2) != 0xffff) {
					unlisted = 0;
					break;
				}
			}
		}
	}
	return (match && allow && unlisted) ? 1 : 0;
}
