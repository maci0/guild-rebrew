/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* clang-format on */

typedef struct {
	char type;
	char name[0x40];
} Name41;
/* SIZE 0x41 */

extern char* lpObjektePROT;

/* ADDRESS: GOLDDETL 0x004ecb10 */
/* ADDRESS: GOLDDE 0x004fe940 */
int gm_IsRawItem(int i)
{
	OBJECT_PROTOTYPE* e;

	e = &((OBJECT_PROTOTYPE*) lpObjektePROT)[i];
	if ((*(char*) &e->kind) == 1 || (*(char*) &e->kind) == 0x1a || (*(char*) &e->kind) == 0xb ||
		(*(char*) &e->kind) == 0x1c || (*(char*) &e->kind) == 0x1b || (*(char*) &e->kind) == 3 ||
		(*(char*) &e->kind) == 4) {
		return 1;
	}
	return 0;
}
