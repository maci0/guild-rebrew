#include <string.h>
/* ADDRESS: GOLDDETL 0x0040d410 */
/* ADDRESS: GOLDDE 0x0040d6e0 */
int d3_CollectMatchingSubObjects(char* name, char* query)
{
	if (strstr(name, query + 0x84) != 0) {
		((char**) query)[*(int*) (query + 0x80)] = name;
		(*(int*) (query + 0x80))++;
	}
	return *(int*) (query + 0x80) < 0x20;
}
