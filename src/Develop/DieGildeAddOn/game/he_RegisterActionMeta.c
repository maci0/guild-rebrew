/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x20 */
struct s_7e2ac0 {
	int key;
	char name[16];
	int a;
	int v;
	int w;
};

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern s_7e2ac0 he_ActionJobNames[48];

/* clang-format off */
#include <string.h>
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00519430 */
/* ADDRESS: GOLDDE 0x0052b350 */
int he_RegisterActionMeta(int key, char* name, int a, int v, int w)
{
	int i;

	for (i = 0; i < 48; i++) {
		if (((struct s_7e2ac0*) he_ActionJobNames)[i].key == 0) {
			if (name != 0) {
				strcpy(((struct s_7e2ac0*) he_ActionJobNames)[i].name, name);
			}
			((struct s_7e2ac0*) he_ActionJobNames)[i].key = key;
			((struct s_7e2ac0*) he_ActionJobNames)[i].a = a;
			((struct s_7e2ac0*) he_ActionJobNames)[i].v = v;
			((struct s_7e2ac0*) he_ActionJobNames)[i].w = w;
			return 1;
		}
	}
	return 0;
}
