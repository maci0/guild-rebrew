#include <string.h>

typedef struct {
	unsigned int items[0x20];
	int count;
} TRANSPORTER_LIST;

/* ADDRESS: GOLD 0x00555410 */
/* ADDRESS: GOLDDE 0x005551c0 */
char he_CollectTransporterDummies(char* name, TRANSPORTER_LIST* list)
{
	if (strstr(name, "dummy_TRANSPORTER") != 0) {
		list->items[list->count] = (unsigned int) name;
		list->count = list->count + 1;
	}
	return list->count < 0x20;
}
