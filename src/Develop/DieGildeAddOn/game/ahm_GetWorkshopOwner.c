/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	char type;
	char pad[0x24c];
} Tile;
/* SIZE 0x24d */

void* gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDETL 0x004d8c20 */
/* ADDRESS: GOLDDE 0x004eaa50 */
void* ahm_GetWorkshopOwner(BUILDING_RECORD* building)
{
	int* idPtr;

	if (((char) (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[building->type.u8].category)) == 0x1e) {
		idPtr = building->f_65.ip;
		if (idPtr != 0) {
			return gm_LookupEntityRecordById(*idPtr);
		}
	}
	return 0;
}
