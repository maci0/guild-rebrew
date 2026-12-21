/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"


#include <string.h>
/* clang-format on */

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDETL 0x0045ce90 */
/* ADDRESS: GOLDDE 0x0046c600 */
void d2_ClearRadioGroup(int i)
{
	memset((d2_RadioGroups + i * 140), 0, 0x8c);
}
unsigned char _dpad_10161d0[92656];
