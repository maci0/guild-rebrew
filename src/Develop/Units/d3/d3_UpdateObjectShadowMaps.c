/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_FlaggedObjects[];
extern int d3_FlaggedObjectCount;
/* clang-format on */
int d3_UpdateNodeShadowMap(int, int, int);

/* ADDRESS: GOLD 0x0045ca10 */
/* ADDRESS: GOLDDE 0x0045ca20 */
void d3_UpdateObjectShadowMaps(int obj)
{
	unsigned int i;

	if ((*(unsigned char*) (obj + 0x211) & 4) == 0) {
		return;
	}
	i = 0;
	if (*(unsigned int*) &d3_FlaggedObjectCount > 0) {
		do {
			d3_UpdateNodeShadowMap(obj, *(int*) (((int) d3_FlaggedObjects) + i * 4), d3_CurrentFloor);
			i++;
		} while (i < *(unsigned int*) &d3_FlaggedObjectCount);
	}
}
