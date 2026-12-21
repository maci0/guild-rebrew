#include "Develop/Units/d3/object_kinds.h"
/* ADDRESS: GOLDTL 0x004378c0 */
/* ADDRESS: GOLDDETL 0x00430b10 */
/* ADDRESS: GOLDDE 0x00438c60 */
char d3_MatchObjectTypeMask(int which, unsigned int flags)
{
	switch (which) {
	case 0:
		return (flags & 0x20) == 0x20;
	case d3_OBJECT_CAMERA:
		return (flags & 1) == 1;
	case d3_OBJECT_MODEL:
		return (flags & 0x40) == 0x40;
	case d3_OBJECT_HIDDEN:
		return (flags & 0x80) == 0x80;
	case 2:
		return (flags & 0x100) == 0x100;
	case 5:
		return (flags & 2) == 2;
	case 6:
		return (flags & 4) == 4;
	case 7:
		return (flags & 8) == 8;
	case 8:
		return (flags & 0x10) == 0x10;
	}
	return 0;
}
