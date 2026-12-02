#include "Develop/DieGildeAddOn/game/object_prototype.h"


typedef struct
{
	char type;
	char name[0x40];
} Name41;
// SIZE 0x41

extern char* lpObjektePROT;

int __cdecl strcmpi(char*, char*);

/* ADDRESS: GOLDDE 0x004ecad0 */
int __cdecl gm_FindObjektPrototypeByName(char* name)
{
	int i;

	for (i = 0; i < 0x2dc; i++) {
		if (strcmpi(name, (char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[i] + 1) == 0) {
			return i;
		}
	}
	return 0;
}
