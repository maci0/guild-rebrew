/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int* const d2_TutorialState;

/* ADDRESS: GOLDDETL 0x00565710 */
/* ADDRESS: GOLDDE 0x005770e0 */
int d2_CheckTutCh3Action155Gate(int* m)
{
	if (m[0] == 0x20) {
		if (m[3] == 0x155 && d2_TutorialState[15] == 3) {
			return 1;
		}
		return 0;
	}
	return d2_CheckTutMsg1aNotCat12Node74(m);
}
