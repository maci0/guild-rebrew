/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include <string.h>
/* clang-format on */

/* Two flags of a building object: both are set for the prototype 0x1f, only the first for all others. */
#ifdef REBREW_GOLD
#define OBJECT_BUILDING_FLAGS_OFF 0x212
#define OBJECT_BUILDING_FLAG 4
#define OBJECT_BUILDING_GATE_FLAG 8
#else
#define OBJECT_BUILDING_FLAGS_OFF 0x216
#define OBJECT_BUILDING_FLAG 1
#define OBJECT_BUILDING_GATE_FLAG 2
#endif

/* ADDRESS: GOLDDETL 0x004ff8f0 */
/* ADDRESS: GOLDDE 0x00511700 */
char d3_ClassifyBuildingSceneObject(char* o)
{
	unsigned char* t;

	if (strncmp(o, "gb_", 3) == 0) {
		t = 0;
		if (o[0x4b] == 2) {
			t = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(*(int*) (o + 0x48) & 0xffffff)];
		}
		if (t == 0) {
			if (strstr(o, "_TOR_") == 0) {
				o[OBJECT_BUILDING_FLAGS_OFF] =
					(o[OBJECT_BUILDING_FLAGS_OFF] & ~OBJECT_BUILDING_GATE_FLAG) | OBJECT_BUILDING_FLAG;
				return 1;
			}
		}
		else if ((((BUILDING_PROTOTYPE*) t)->category) != 0x1f) {
			o[OBJECT_BUILDING_FLAGS_OFF] =
				(o[OBJECT_BUILDING_FLAGS_OFF] & ~OBJECT_BUILDING_GATE_FLAG) | OBJECT_BUILDING_FLAG;
			return 1;
		}
		else {
			o[OBJECT_BUILDING_FLAGS_OFF] |= OBJECT_BUILDING_FLAG | OBJECT_BUILDING_GATE_FLAG;
		}
	}
	return 1;
}
