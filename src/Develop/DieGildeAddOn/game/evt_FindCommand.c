/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x4c */
typedef struct {
	char name[0x4c];
} Var;

extern void* evt_CommandEntryTable;

/* ADDRESS: GOLDDETL 0x00424830 */
/* ADDRESS: GOLDDE 0x0042b540 */
Var* evt_FindCommand(const char* name)
{
	int i;
	Var* p;

	i = 0;
	for (p = (evt_CommandEntryTable); i < 0x100; i++, p++) {
		if (strcmp(p->name, name) == 0) {
			break;
		}
	}
	if (i < 0x100) {
		return &((Var*) evt_CommandEntryTable)[i];
	}
	return 0;
}
