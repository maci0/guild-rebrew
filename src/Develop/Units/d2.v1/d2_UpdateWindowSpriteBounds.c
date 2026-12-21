/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLD 0x0052ea60 */
/* ADDRESS: GOLDDE 0x0052ea30 */
void d2_UpdateWindowSpriteBounds(int index)
{
	int offset;
	int id;
	char* item;
	offset = index * 0x3c4;
	id = *(int*) (offset + 0xf8f4a8);
	if (id != -1) {
		item = (char*) (*(int*) &d2_FileObjTable + id * 0x54);
		*(short*) (offset + 0xf8f128) = *(short*) (item + 0x50);
		*(short*) (offset + 0xf8f12a) = *(short*) (item + 0x52);
		*(int*) (offset + 0xf8f4b8) = 0x18;
		*(int*) (offset + 0xf8f4bc) = 0x18;
		*(int*) (offset + 0xf8f4c0) = 0x1b;
		*(int*) (offset + 0xf8f4c4) = 0xb;
	}
}
