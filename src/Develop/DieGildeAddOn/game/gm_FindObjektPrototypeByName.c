/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */

typedef struct {
	char type;
	char name[0x40];
} Name41;
/* SIZE 0x41 */

extern char* lpObjektePROT;

int strcmpi(char*, char*);

/* ADDRESS: GOLDDETL 0x004ecad0 */
/* ADDRESS: GOLDDE 0x004fe900 */
int gm_FindObjektPrototypeByName(char* name)
{
	int i;

	for (i = 0; i < 0x2dc; i++) {
		if (strcmpi(name, (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[i] + 1) == 0) {
			return i;
		}
	}
	return 0;
}
