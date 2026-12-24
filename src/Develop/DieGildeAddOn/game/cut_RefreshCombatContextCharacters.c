/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
/* clang-format on */

typedef struct {
	char pad[0x184];
	char* ref;
	char tail[0x94];
} Ent21c;
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x004d1a80 */
/* ADDRESS: GOLDDETL 0x004bed70 */
/* ADDRESS: GOLD 0x004d0a30 */
/* ADDRESS: GOLDDE 0x004d0a30 */
void cut_RefreshCombatContextCharacters(void)
{
	int self;
	int n;
	int i;

	self = d3_ActiveScene;
	memset(((Ent21c**) ch_ContextCharacters), 0, sizeof(Ent21c* [32]));
	n = 0;
	for (i = 0; i < 32; i++) {
		if (n >= 31) {
			break;
		}
		if (((Ent21c*) gm_SmallEntityTable)[i].ref != 0 &&
			*(int*) (((Ent21c*) gm_SmallEntityTable)[i].ref + 0x88) == self) {
			((Ent21c**) ch_ContextCharacters)[n] = &((Ent21c*) gm_SmallEntityTable)[i];
			n++;
		}
	}
}
