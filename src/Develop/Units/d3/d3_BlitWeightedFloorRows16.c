/* Inferred C recovery of the native MMX floor-row blitter. */
extern float d3_FloorLight[4];
extern int d3_FloorOutputPitch;
extern int d3_FloorSourcePitch;
extern int d3_FloorTexelBytes;
extern int d3_FloorWeightPitch;
extern unsigned int d3_FloorBlueTable[256];
extern unsigned int d3_FloorGreenTable[256];
extern unsigned int d3_FloorRedTable[256];
/* ADDRESS: GOLD 0x0043ed70 */
/* ADDRESS: GOLDDE 0x0043ed70 */
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows)
{
	unsigned int columns, row, offset, pixel, red, green, blue, result;
	unsigned int pa, pb, pc, pd, w0, w1, w2, w3;
	unsigned char *source, *w, *a, *b, *c, *d;
	unsigned short* out;
	if (sources[0] == sources[1] && sources[2] == sources[0] && sources[3] == sources[0]) {
		source = sources[0];
		do {
			a = source;
			out = (unsigned short*) output;
			columns = *(unsigned int*) ((char*) d3_FloorLight + 0x10);
			do {
				result = *(unsigned int*) a;
				blue = result;
				blue &= 255;
				result = ((unsigned int*) d3_FloorBlueTable)[blue];
				pixel = *(unsigned int*) a;
				pixel >>= 8;
				green = pixel;
				green &= 255;
				result += ((unsigned int*) d3_FloorGreenTable)[green];
				pixel >>= 8;
				a += d3_FloorTexelBytes;
				result += ((unsigned int*) d3_FloorRedTable)[pixel];
				*out++ = (unsigned short) result;
			} while (--columns);
			source += d3_FloorSourcePitch;
			output += d3_FloorOutputPitch;
		} while (--rows);
		return;
	}
	row = 0;
	do {
		offset = row;
		w = weights;
		out = (unsigned short*) output;
		columns = *(unsigned int*) ((char*) d3_FloorLight + 0x10);
		do {
			a = sources[0] + offset;
			b = sources[1] + offset;
			w1 = w[1];
			w2 = w[2];
			pa = *(unsigned int*) a;
			pb = *(unsigned int*) b;
			c = sources[2] + offset;
			d = sources[3] + offset;
			w0 = w[0];
			pc = *(unsigned int*) c;
			w3 = w[3];
			pd = *(unsigned int*) d;
			offset += d3_FloorTexelBytes;
			w += d3_FloorTexelBytes;
			blue = (pa & 255) * w0;
			blue += (pb & 255) * w1;
			blue += (pc & 255) * w2;
			blue += (pd & 255) * w3;
			blue >>= 8;
			green = ((pa >> 8) & 255) * w0;
			green += ((pb >> 8) & 255) * w1;
			green += ((pc >> 8) & 255) * w2;
			green += ((pd >> 8) & 255) * w3;
			green >>= 8;
			red = ((int) pa >> 16) * w0;
			red += ((int) pb >> 16) * w1;
			red += ((int) pc >> 16) * w2;
			red += ((int) pd >> 16) * w3;
			red >>= 8;
			result = ((unsigned int*) d3_FloorBlueTable)[blue];
			result += ((unsigned int*) d3_FloorGreenTable)[green];
			result += ((unsigned int*) d3_FloorRedTable)[red];
			*out++ = (unsigned short) result;
		} while (--columns);
		weights += d3_FloorWeightPitch;
		row += d3_FloorSourcePitch;
		output += d3_FloorOutputPitch;
	} while (--rows);
}
