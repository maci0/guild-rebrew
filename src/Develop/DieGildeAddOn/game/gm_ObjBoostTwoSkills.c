/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void gm_GenerateShuffledIndices(int, int*);
void io_FormatTextBuffer(char*, int, ...);

/* ADDRESS: GOLDDETL 0x005bef20 */
/* ADDRESS: GOLDDE 0x005d1300 */
int gm_ObjBoostTwoSkills(unsigned char* e, int* ctx)
{
	int first;
	int ids[5];
	char text[0x800];
	int second;
	int i;
	int n;

	second = 0;
	first = 0;
	ctx[4] = 1;
	gm_GenerateShuffledIndices(5, ids);
	i = 0;
	n = 0;
	while (n < 2 && i < 5) {
		if (e[ids[i] + 0x80] < 0xfc) {
			gm_IncreaseEntitySkill(e, ids[i]);
			n++;
			if (n == 1) {
				first = ids[i];
			}
			else if (n == 2) {
				second = ids[i];
			}
		}
		i++;
	}
	if (e[2] == 6) {
		cm_RequestUpdateResidenceDecor(*(int*) (e + 4));
		io_FormatTextBuffer(text, 0xfe8, **(unsigned short**) ctx * 2 + 0xd71, second + 0x16b7, first + 0x16b7);
		d2_ShowUseObjDialog(text);
	}
	return 1;
}
