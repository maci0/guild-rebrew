/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x004f3e60 */
/* ADDRESS: GOLDDETL 0x004dff20 */
/* ADDRESS: GOLDDE 0x004f1d50 */
int gv_CanHireGraveyardWorker(unsigned char* building, int* count)
{
	BUILDING_PROTOTYPE* proto;
	int cap;
	int workerCount;
	int entryPtr;

	proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
	if (proto->category != 0x1d) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		/* Existing English diagnostic inferred from the server log calls. */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
			__LINE__,
			"gv_HasGravediggerRoom(): building is no graveyard",
			1
		);
#endif
		return -1;
	}
	if (*(int*) (building + 0x65) == 0) {
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\friedhof_logic.c",
			__LINE__,
			"gv_HasGravediggerRoom(): no graveyard data",
			1
		);
#endif
		return -1;
	}
	cap = proto->capacity_232 + proto->capacity_231;
	workerCount = 0;
	for (entryPtr = (int) (gm_EntitySlotTable + 0x16c); entryPtr < (int) (gm_EntitySlotTable + 0x16c + 0x65400);
		 entryPtr += 0x21c) {
		if (*(unsigned short*) (entryPtr - 0x16c) != 0xffff && *(char*) (entryPtr - 0x16a) == 0x14 &&
			*(unsigned char**) entryPtr == building) {
			workerCount++;
		}
	}
	if (count != 0) {
		*count = workerCount;
	}
	return workerCount < cap;
}
