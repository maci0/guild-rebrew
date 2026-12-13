/* Inferred C recovery of the native MMX floor-row blitter. */
/* ADDRESS: GOLD 0x0043ed70 */
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows)
{
	unsigned int columns, offset, pixel, red, green, blue;
	unsigned int p0, p1, p2, p3, weight, sum;
	unsigned char* source;
	offset = 0;
	if (sources[0] == sources[1] && sources[0] == sources[2] && sources[0] == sources[3]) {
		source = sources[0];
		do {
			columns = *(unsigned int*) 0xfbb870;
			do {
				pixel = *(unsigned int*) source;
				blue = pixel & 255;
				sum = ((unsigned int*) 0xfbac60)[blue];
				pixel >>= 8;
				green = pixel & 255;
				sum += ((unsigned int*) 0xfbb060)[green];
				pixel >>= 8;
				source += *(int*) 0xfc0d40;
				sum += ((unsigned int*) 0xfbb460)[pixel & 255];
				*(unsigned short*) output = (unsigned short) sum;
				output += 2;
			} while (--columns);
			source += *(int*) 0xfbbd10;
			output += *(int*) 0xfbb874;
		} while (--rows);
		return;
	}
	do {
		columns = *(unsigned int*) 0xfbb870;
		do {
			p0 = *(unsigned int*) (sources[0] + offset);
			p1 = *(unsigned int*) (sources[1] + offset);
			p2 = *(unsigned int*) (sources[2] + offset);
			p3 = *(unsigned int*) (sources[3] + offset);
			weight = *(unsigned int*) weights;
			offset += *(int*) 0xfc0d40;
			weights += *(int*) 0xfc0d40;
			blue = (((p0 & 255) * (weight & 255) + ((p1 & 255) * ((weight >> 8) & 255))) +
					((p2 & 255) * ((weight >> 16) & 255) + ((p3 & 255) * (weight >> 24)))) >>
				   8;
			green = ((((p0 >> 8) & 255) * (weight & 255) + (((p1 >> 8) & 255) * ((weight >> 8) & 255))) +
					 (((p2 >> 8) & 255) * ((weight >> 16) & 255) + (((p3 >> 8) & 255) * (weight >> 24)))) >>
					8;
			red = ((((p0 >> 16) & 255) * (weight & 255) + (((p1 >> 16) & 255) * ((weight >> 8) & 255))) +
				   (((p2 >> 16) & 255) * ((weight >> 16) & 255) + (((p3 >> 16) & 255) * (weight >> 24)))) >>
				  8;
			sum = ((unsigned int*) 0xfbac60)[blue];
			sum += ((unsigned int*) 0xfbb060)[green];
			sum += ((unsigned int*) 0xfbb460)[red];
			*(unsigned short*) output = sum;
			output += 2;
		} while (--columns);
		weights += *(int*) 0xfc2560;
		offset += *(int*) 0xfbbd10;
		output += *(int*) 0xfbb874;
	} while (--rows);
}
