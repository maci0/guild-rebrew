/* SIZE 0x194 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	int a;
	int b;
	char pad[1];
	char on;
	char pad2[0xa];
	char* owner;
	char pad3[0x17c];
} T40c300;

/* ADDRESS: GOLDDETL 0x0040b200 */
/* ADDRESS: GOLDDE 0x0040b4d0 */
void ch_ClearSceneActionFinishCallbacks(int key)
{
	int i;

	for (i = 0; i < 2000; i++) {
		if (((T40c300*) ch_ActionQueuePool)[i].on != 0 && ((T40c300*) ch_ActionQueuePool)[i].a != 0 &&
			((T40c300*) ch_ActionQueuePool)[i].owner != 0 &&
			*(int*) (((T40c300*) ch_ActionQueuePool)[i].owner + 0x88) == key &&
			((T40c300*) ch_ActionQueuePool)[i].b != 0) {
			((T40c300*) ch_ActionQueuePool)[i].b = 0;
		}
	}
}
