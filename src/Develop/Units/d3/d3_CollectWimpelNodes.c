#include <string.h>
/* ADDRESS: GOLDDETL 0x005166d0 */
/* ADDRESS: GOLD 0x005286a0 */
/* ADDRESS: GOLDDE 0x00528660 */
char d3_CollectWimpelNodes(char* name, int* list)
{
	if (strstr(name, "sp_WIMPEL")) {
		list[list[0] + 1] = (int) name;
		list[0]++;
	}
	return list[0] < 0x20;
}
