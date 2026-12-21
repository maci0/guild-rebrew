/* clang-format off */
#include "game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"

#include "Develop/DieGildeAddOn/game/object_instance.h"

#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
#endif
/* clang-format on */
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);

/* ADDRESS: GOLDTL 0x004a4fb0 */
/* ADDRESS: GOLDDETL 0x004939b0 */
/* ADDRESS: GOLD 0x004a5540 */
/* ADDRESS: GOLDDE 0x004a5540 */
unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building)
{
	unsigned int result;
	unsigned char* rec;
	unsigned char* bld;
	OBJECT_INSTANCE* parentItem;
	unsigned short* compSlot;
	unsigned short* reqSlot;
	OBJECT_INSTANCE* match;
	OBJECT_PROTOTYPE* obj;
	int container;
	int usedCount;
	int hasParent;
	int idx;

	container = *(int*) (building + 0x5d);
	rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	parentItem = 0;
	idx = 0;
	if (idx >= (int) ((BUILDING_PROTOTYPE*) rec)->component_count) {
		goto exhausted;
	}
	reqSlot = (unsigned short*) (rec + 0xa5);
	compSlot = (unsigned short*) (rec + 0x23);
	bld = building;
	do {
		obj = &((OBJECT_PROTOTYPE*) lpObjektePROT)[*compSlot & 0x7fff];
		if (obj->kind != '!') {
			if (obj->kind != 2 && obj->kind != 6) {
			label:
				if (!gm_QueryEntities(container, 1, 0, *compSlot & 0x7fff)) {
					if (!*(unsigned short*) ((char*) reqSlot - 2) ||
						gm_QueryEntities(container, 1, 0, *(unsigned short*) ((char*) reqSlot - 2))) {
						if (!*reqSlot || gm_QueryEntities(container, 1, 0, *reqSlot)) {
							*outItem = *(unsigned short*) (rec + 0x23 + idx * 2) & 0x7fff;
							if (parentItem != 0) {
								*outContainer = parentItem->entity_id.u32;
								result = 1;
								goto done;
							}
							*outContainer = 0xffffffff;
							result = 1;
							goto done;
						}
					}
				}
			}
			else {
				hasParent = 0;
				usedCount = 0;
				parentItem = 0;
				match = gm_QueryEntities(*(int*) (bld + 0x5d), 1, 4, 2);
				while (match != 0) {
					if (match->type.u16 != 0xfd) {
						usedCount += 1;
					}
					if (match->type.u16 == (*compSlot & 0x7fff)) {
						container = match->children;
						hasParent = 1;
						parentItem = match;
						break;
					}
					match = gm_NextEntityQueryMatch();
				}
				if (usedCount < (int) ((BUILDING_PROTOTYPE*) rec)->count_021 && !hasParent) {
					match = gm_QueryEntities(*(int*) (building + 0x5d), 1, 4, 6);
					do {
						if (!match) {
							break;
						}
						if (match->type.u16 == (*compSlot & 0x7fff)) {
							container = match->children;
							hasParent = 1;
							parentItem = match;
							break;
						}
						match = gm_NextEntityQueryMatch();
					} while (1);
					if (usedCount < (int) ((BUILDING_PROTOTYPE*) rec)->count_021 && !hasParent) {
						goto label;
					}
				}
			}
			bld = building;
		}
		idx += 1;
		compSlot += 1;
		reqSlot += 2;
	} while (idx < (int) ((BUILDING_PROTOTYPE*) rec)->component_count);
exhausted:
	return 0;
done:
	return result;
}
