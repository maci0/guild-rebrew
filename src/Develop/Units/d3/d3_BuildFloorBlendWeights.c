/* Inferred from the four fixed-point floor blend channels. */
/* ADDRESS: GOLD 0x0043f080 */
/* ADDRESS: GOLDDE 0x0043f080 */
void d3_BuildFloorBlendWeights(unsigned char* output, unsigned int size)
{
	int step;
	unsigned int row;
	unsigned int column;
	int value[4];
	int delta[4];

	step = (int) (256 / size);
	for (row = 0; row < size; row++) {
		value[3] = 0;
		value[2] = (row * step) << 8;
		value[1] = 0;
		value[0] = 65535 - value[2];
		delta[1] = (value[0] >> 8) * step;
		delta[0] = -delta[1];
		delta[3] = (value[2] >> 8) * step;
		delta[2] = -delta[3];
		for (column = 0; column < size; column++) {
			output[(row * size + column) * 4 + 0] = (value[0] >> 8);
			output[(row * size + column) * 4 + 1] = (value[1] >> 8);
			output[(row * size + column) * 4 + 2] = (value[2] >> 8);
			output[(row * size + column) * 4 + 3] = (value[3] >> 8);
			value[0] += delta[0];
			value[1] += delta[1];
			value[2] += delta[2];
			value[3] += delta[3];
		}
	}
}
