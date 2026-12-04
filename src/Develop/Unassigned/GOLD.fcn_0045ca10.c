#include "Develop/DieGildeAddOn/game/game_data.h"
int d3_UpdateNodeShadowMap(int, int, int);

extern int d3_CurrentFloor;
/* ADDRESS: GOLD 0x0045ca10 */
void d3_UpdateObjectShadowMaps(int obj)
{
	unsigned int i;

	if ((*(unsigned char*) (obj + 0x211) & 4) == 0)
		return;
	i = 0;
	if (*(unsigned int*) 0xfb9264 > 0) {
		do {
			d3_UpdateNodeShadowMap(obj, *(int*) (0xfb91e0 + i * 4), d3_CurrentFloor);
			i++;
		} while (i < *(unsigned int*) 0xfb9264);
	}
}
