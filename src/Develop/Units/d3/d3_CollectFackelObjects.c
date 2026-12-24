/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct {
	unsigned int items[0x20];
	int count;
} FACKEL_LIST;

/* ADDRESS: GOLDTL 0x00514d30 */
/* ADDRESS: GOLDDETL 0x004ff7a0 */
/* ADDRESS: GOLD 0x005115e0 */
/* ADDRESS: GOLDDE 0x005115b0 */
char d3_CollectFackelObjects(char* name, FACKEL_LIST* list)
{
	if (strstr(name, "ub_FACKEL_") != 0) {
		list->items[list->count] = (unsigned int) name;
		list->count = list->count + 1;
	}
	return list->count < 0x20;
}
