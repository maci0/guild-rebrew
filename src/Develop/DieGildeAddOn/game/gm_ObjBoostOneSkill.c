/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void gm_GenerateShuffledIndices(int, int*);
void io_FormatTextBuffer(char*, int, ...);

/* ADDRESS: GOLDDETL 0x005bea80 */
/* ADDRESS: GOLDDE 0x005d0e60 */
int gm_ObjBoostOneSkill(unsigned char* e, int* action)
{
	int ids[5];
	char text[0x800];
	int last;
	int i;
	int count;

	last = 0;
	action[4] = 1;
	gm_GenerateShuffledIndices(5, ids);
	i = 0;
	count = 0;
	while (count < 1 && i < 5) {
		if (e[ids[i] + 0x80] < 0xfc) {
			gm_IncreaseEntitySkill(e, ids[i]);
			last = ids[i];
			count++;
		}
		i++;
	}
	if (e[2] == 6) {
		cm_RequestUpdateResidenceDecor(*(int*) (e + 4));
		io_FormatTextBuffer(text, 0xfe8, **(unsigned short**) action * 2 + 0xd71, last + 0x16b7);
		d2_ShowUseObjDialog(text);
	}
	return 1;
}
