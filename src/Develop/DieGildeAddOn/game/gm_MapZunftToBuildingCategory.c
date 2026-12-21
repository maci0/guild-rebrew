/* ADDRESS: GOLD 0x00504050 */
/* ADDRESS: GOLDTL 0x00507080 */
/* ADDRESS: GOLDDETL 0x004f2220 */
/* ADDRESS: GOLDDE 0x00504050 */
int gm_MapZunftToBuildingCategory(int zunft)
{
	switch (zunft) {
	case 11:
		return 0x4;
	case 9:
		return 0x5;
	case 7:
		return 0x7;
	case 6:
		return 0x8;
	case 8:
		return 0x9;
	case 5:
		return 0xe;
	case 12:
		return 0x10;
	case 1:
		return 0x12;
	case 10:
		return 0x13;
	case 2:
		return 0x14;
	case 3:
		return 0x15;
	case 4:
		return 0x16;
	case 13:
		return 0x1d;
	case 16:
		return 0;
	}
	return 0;
}
