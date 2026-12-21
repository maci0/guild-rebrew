/* ADDRESS: GOLD 0x00504c00 */
/* ADDRESS: GOLDTL 0x00507c30 */
/* ADDRESS: GOLDDETL 0x004f2dd0 */
/* ADDRESS: GOLDDE 0x00504c00 */
int gm_MapEntityToCategorySlot(unsigned int k)
{
	switch (k) {
	case 0:
		return 0;
	case 1:
	case 2:
		return 0xb;
	case 3:
	case 4:
		return 0x7;
	case 5:
	case 6:
		return 0x6;
	case 7:
	case 8:
		return 0x8;
	case 13:
	case 14:
		return 0x5;
	case 15:
	case 16:
		return 0xc;
	case 17:
	case 18:
		return 0x1;
	case 19:
	case 20:
		return 0xa;
	case 21:
	case 22:
		return 0x2;
	case 23:
	case 24:
		return 0x3;
	case 25:
	case 26:
		return 0x4;
	case 27:
	case 28:
		return 0xd;
	case 31:
	case 32:
		return 0xe;
	case 33:
	case 34:
		return 0xf;
	}
	return 0;
}
