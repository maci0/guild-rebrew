#include "Develop/Units/d2.v1/d2_gui.h"


#include <string.h>

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDE 0x0045ce90 */
void __cdecl d2_ClearRadioGroup(int i)
{
	memset((d2_RadioGroups + i * 140), 0, 0x8c);
}
unsigned char _dpad_10161d0[92656];
