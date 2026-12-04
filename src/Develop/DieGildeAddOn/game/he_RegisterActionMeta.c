#include "Develop/DieGildeAddOn/game/game_data.h"

// SIZE 0x20
struct s_7e2ac0 {
	int key;
	char name[16];
	int a;
	int v;
	int w;
};

#include "Develop/client_types.h"
extern s_7e2ac0 he_ActionJobNames[48];


#include <string.h>

/* ADDRESS: GOLDDE 0x00519430 */
int __cdecl he_RegisterActionMeta(int key, char* name, int a, int v, int w)
{
	int i;

	for (i = 0; i < 48; i++) {
		if (((struct s_7e2ac0*)he_ActionJobNames)[i].key == 0) {
			if (name != 0) {
				strcpy(((struct s_7e2ac0*)he_ActionJobNames)[i].name, name);
			}
			((struct s_7e2ac0*)he_ActionJobNames)[i].key = key;
			((struct s_7e2ac0*)he_ActionJobNames)[i].a = a;
			((struct s_7e2ac0*)he_ActionJobNames)[i].v = v;
			((struct s_7e2ac0*)he_ActionJobNames)[i].w = w;
			return 1;
		}
	}
	return 0;
}
