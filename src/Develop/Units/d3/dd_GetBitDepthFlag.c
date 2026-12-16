/* ADDRESS: GOLD 0x0041c420 */
int dd_GetBitDepthFlag(int bits_per_pixel)
{
	if (bits_per_pixel == 8) {
		return 0x800;
	}
	else if (bits_per_pixel == 0x10) {
		return 0x400;
	}
	else if (bits_per_pixel == 0x18) {
		return 0x200;
	}
	return bits_per_pixel == 0x20 ? 0x100 : 0;
}
