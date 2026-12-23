extern unsigned int d3_FloorBlueTable[256];
extern unsigned int d3_FloorGreenTable[256];
extern unsigned int d3_FloorRedTable[256];
extern int d3_FloorTexelBytes;
extern int d3_FloorSourcePitch;
extern int d3_FloorOutputPitch;
extern int d3_FloorWeightPitch;

/* Writes a size by size tile of 16 bit pixels; equal source rows are copied without weights.
 * Advances the four source rows. */
/* ADDRESS: GOLD 0x0043eab0 */
/* ADDRESS: GOLDDE 0x0043eab0 */
void d3_BlitWeightedFloorRows16NoMMX(char* output, unsigned char* weights, unsigned char** sources, unsigned int size)
{
	unsigned char* a;
	unsigned char* b;
	unsigned char* c;
	unsigned char* d;
	unsigned char* w;
	unsigned short* out;
	unsigned int weight;
	unsigned int x;
	unsigned int y;
	int w0;
	int w1;
	int w2;
	int w3;
	int red;
	int green;
	int blue;

	if (sources[0] == sources[1] && sources[1] == sources[2] && sources[2] == sources[3]) {
		for (y = 0; y < size; y++) {
			a = sources[0];
			out = (unsigned short*) output;
			for (x = 0; x < size; x++) {
				*out++ = (unsigned short) d3_FloorRedTable[a[2]] + (unsigned short) d3_FloorGreenTable[a[1]] +
						 (unsigned short) d3_FloorBlueTable[a[0]];
				a += d3_FloorTexelBytes;
			}
			sources[0] += d3_FloorSourcePitch;
			output += d3_FloorOutputPitch;
		}
		return;
	}
	for (y = 0; y < size; y++) {
		out = (unsigned short*) output;
		w = weights;
		a = sources[0];
		b = sources[1];
		c = sources[2];
		d = sources[3];
		for (x = 0; x < size; x++) {
			weight = *(unsigned int*) w;
			w += d3_FloorTexelBytes;
			w0 = weight & 0xff;
			w1 = (weight >> 8) & 0xff;
			w2 = (weight >> 16) & 0xff;
			w3 = (weight >> 24) & 0xff;
			red = (a[2] * w0 + b[2] * w1 + c[2] * w2 + d[2] * w3) >> 8;
			green = (a[1] * w0 + b[1] * w1 + c[1] * w2 + d[1] * w3) >> 8;
			blue = (a[0] * w0 + b[0] * w1 + c[0] * w2 + d[0] * w3) >> 8;
			*out++ = (unsigned short) d3_FloorRedTable[red & 0xff] + (unsigned short) d3_FloorGreenTable[green & 0xff] +
					 (unsigned short) d3_FloorBlueTable[blue & 0xff];
			a += d3_FloorTexelBytes;
			b += d3_FloorTexelBytes;
			c += d3_FloorTexelBytes;
			d += d3_FloorTexelBytes;
		}
		sources[0] += d3_FloorSourcePitch;
		sources[1] += d3_FloorSourcePitch;
		sources[2] += d3_FloorSourcePitch;
		sources[3] += d3_FloorSourcePitch;
		weights += d3_FloorWeightPitch;
		output += d3_FloorOutputPitch;
	}
}
