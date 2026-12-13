/* Inferred C recovery of the native MMX floor-row blitter. */
/* ADDRESS: GOLD 0x0043ed70 */
void d3_BlitWeightedFloorRows16(char* output, unsigned char* weights, unsigned char** sources, unsigned int rows)
{
	unsigned int columns, pixel, red, green, blue, temp, weight, dword3, sum;
	unsigned char *source, *w;
	if (sources[0] == sources[1] && sources[0] == sources[2] && sources[0] == sources[3]) {
		source = sources[0];
		do {
			columns = *(unsigned int*) 0xfbb870;
			do {
				pixel = *(unsigned int*) source;
				blue = pixel & 255;
				pixel >>= 8;
				green = pixel & 255;
				pixel >>= 8;
				source += *(int*) 0xfc0d40;
				temp = ((unsigned int*) 0xfbac60)[blue];
				temp += ((unsigned int*) 0xfbb060)[green];
				temp += ((unsigned int*) 0xfbb460)[pixel];
				*(unsigned short*) output = temp;
				output += 2;
			} while (--columns);
			source += *(int*) 0xfbbd10;
			output += *(int*) 0xfbb874;
		} while (--rows);
		return;
	}
	pixel = 0;
	do {
		w = weights;
		columns = *(unsigned int*) 0xfbb870;
		do {
			blue = *(unsigned int*) (sources[0] + pixel);
			green = *(unsigned int*) (sources[1] + pixel);
			red = *(unsigned int*) (sources[2] + pixel);
			dword3 = *(unsigned int*) (sources[3] + pixel);
			weight = *(unsigned int*) w;
			pixel += *(int*) 0xfc0d40;
			w += *(int*) 0xfc0d40;
			sum = ((blue & 255) * (weight & 255) + (green & 255) * ((weight >> 8) & 255) +
				   (red & 255) * ((weight >> 16) & 255) + (dword3 & 255) * (weight >> 24)) >>
				  8;
			temp = ((unsigned int*) 0xfbac60)[sum];
			sum = (((blue >> 8) & 255) * (weight & 255) + ((green >> 8) & 255) * ((weight >> 8) & 255) +
				   ((red >> 8) & 255) * ((weight >> 16) & 255) + ((dword3 >> 8) & 255) * (weight >> 24)) >>
				  8;
			temp += ((unsigned int*) 0xfbb060)[sum];
			sum = (((blue >> 16) & 255) * (weight & 255) + ((green >> 16) & 255) * ((weight >> 8) & 255) +
				   ((red >> 16) & 255) * ((weight >> 16) & 255) + ((dword3 >> 16) & 255) * (weight >> 24)) >>
				  8;
			temp += ((unsigned int*) 0xfbb460)[sum];
			*(unsigned short*) output = temp;
			output += 2;
		} while (--columns);
		weights += *(int*) 0xfc2560;
		pixel += *(int*) 0xfbbd10;
		output += *(int*) 0xfbb874;
	} while (--rows);
}
