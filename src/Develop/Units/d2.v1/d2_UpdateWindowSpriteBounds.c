/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
/* clang-format on */
/* ADDRESS: GOLD 0x0052ea60 */
/* ADDRESS: GOLDDE 0x0052ea30 */
void d2_UpdateWindowSpriteBounds(int index)
{
	int offset;
	int id;
	char* item;
	offset = index * 0x3c4;
	id = *(int*) (offset + ((int) d2_Windows + 0x388));
	if (id != -1) {
		item = (char*) (*(int*) &d2_FileObjTable + id * 0x54);
		*(short*) (offset + ((int) d2_Windows + 0x8)) = *(short*) (item + 0x50);
		*(short*) (offset + ((int) d2_Windows + 0xa)) = *(short*) (item + 0x52);
		*(int*) (offset + ((int) d2_Windows + 0x398)) = 0x18;
		*(int*) (offset + ((int) d2_Windows + 0x39c)) = 0x18;
		*(int*) (offset + ((int) d2_Windows + 0x3a0)) = 0x1b;
		*(int*) (offset + ((int) d2_Windows + 0x3a4)) = 0xb;
	}
}
