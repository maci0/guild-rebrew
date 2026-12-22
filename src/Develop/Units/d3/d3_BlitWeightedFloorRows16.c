/* Inferred C recovery of the native MMX floor-row blitter. */
/* ADDRESS: GOLD 0x0043ed70 */
/* ADDRESS: GOLDDE 0x0043ed70 */
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows)
{
	unsigned int columns, offset, pixel, red, green, blue, result;
	unsigned int pa, pb, pc, pd, w0, w1, w2, w3;
	unsigned char *source, *w, *a, *b, *c, *d;
	if (sources[0] == sources[1] && sources[2] == sources[0] && sources[3] == sources[0]) {
		source = sources[0];
		offset = 0;
		do {
			a = source;
			pixel = 0;
			columns = *(unsigned int*) 0xfbb870;
			offset += pixel;
			do {
				result = *(unsigned int*) a;
				blue = result;
				blue &= 255;
				result = ((unsigned int*) 0xfbac60)[blue];
				pixel = *(unsigned int*) a;
				pixel >>= 8;
				green = pixel;
				green &= 255;
				result += ((unsigned int*) 0xfbb060)[green];
				pixel >>= 8;
				a += *(int*) 0xfc0d40;
				result += ((unsigned int*) 0xfbb460)[pixel & 255];
				*(unsigned short*) output = (unsigned short) result;
				output += 2;
			} while (--columns);
			source += *(int*) 0xfbbd10;
			output += *(int*) 0xfbb874;
		} while (--rows);
		return;
	}
	offset = 0;
	do {
		w = weights;
		columns = *(unsigned int*) 0xfbb870;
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
			pd = *(unsigned int*) d;
			w3 = w[3];
			offset += *(int*) 0xfc0d40;
			w += *(int*) 0xfc0d40;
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
			red = ((pa >> 16) & 255) * w0;
			red += ((pb >> 16) & 255) * w1;
			red += ((pc >> 16) & 255) * w2;
			red += ((pd >> 16) & 255) * w3;
			red >>= 8;
			result = ((unsigned int*) 0xfbac60)[blue];
			result += ((unsigned int*) 0xfbb060)[green];
			result += ((unsigned int*) 0xfbb460)[red];
			*(unsigned short*) output = (unsigned short) result;
			output += 2;
		} while (--columns);
		weights += *(int*) 0xfc2560;
		offset += *(int*) 0xfbbd10;
		output += *(int*) 0xfbb874;
	} while (--rows);
}
