extern unsigned int d3_FloorBlueTable[256];
extern unsigned int d3_FloorGreenTable[256];
extern unsigned int d3_FloorRedTable[256];
extern int d3_FloorTexelBytes;
extern int d3_FloorSourcePitch;
extern int d3_FloorOutputPitch;
extern int d3_FloorWeightPitch;

/* Weights of the four source rows for one pixel. */
/* SIZE 0x04 */
typedef struct {
	unsigned char row[4];
} FLOOR_WEIGHTS;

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
	FLOOR_WEIGHTS weight;
	unsigned int x;
	unsigned int y;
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
			output += d3_FloorOutputPitch;
			sources[0] += d3_FloorSourcePitch;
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
			weight = *(FLOOR_WEIGHTS*) w;
			w += d3_FloorTexelBytes;
			red = a[2] * weight.row[0] + b[2] * weight.row[1] + c[2] * weight.row[2] + d[2] * weight.row[3];
			green = a[1] * weight.row[0] + b[1] * weight.row[1] + c[1] * weight.row[2] + d[1] * weight.row[3];
			blue = a[0] * weight.row[0] + b[0] * weight.row[1] + c[0] * weight.row[2] + d[0] * weight.row[3];
			*out++ = (unsigned short) d3_FloorRedTable[(unsigned char) (red >> 8)] +
					 (unsigned short) d3_FloorGreenTable[(unsigned char) (green >> 8)] +
					 (unsigned short) d3_FloorBlueTable[(unsigned char) (blue >> 8)];
			a += d3_FloorTexelBytes;
			b += d3_FloorTexelBytes;
			c += d3_FloorTexelBytes;
			d += d3_FloorTexelBytes;
		}
		output += d3_FloorOutputPitch;
		weights += d3_FloorWeightPitch;
		sources[0] += d3_FloorSourcePitch;
		sources[1] += d3_FloorSourcePitch;
		sources[2] += d3_FloorSourcePitch;
		sources[3] += d3_FloorSourcePitch;
	}
}
