extern int d2_ClipTop;
extern int d2_ClipBottom;
extern unsigned short* g_6f0460;

/* ADDRESS: GOLD 0x0047b630 */
/* ADDRESS: GOLDDE 0x0047b640 */
int d2_DrawScaledRemappedRleSprite(int x, int y, int* surface, char* sprite, int factor)
{
	unsigned int* line_count;
	unsigned int* run;
	unsigned short* output;
	unsigned short* pixels;
	unsigned int carry;
	unsigned int n;
	unsigned int i;
	int height;
	int limit;
	int divisor;
	int row;
	int emit;
	int clip_y;
	line_count = (unsigned int*) (sprite + 0x32);
	run = (unsigned int*) (sprite + 0x36);
	x = surface[7] + (surface[4] * y + x) * 2;
	clip_y = d2_ClipTop;
	height = *(unsigned short*) (sprite + 0xa);
	if (height + y < clip_y) {
		return 0;
	}
	divisor = factor & 0xff;
	if (height / divisor + y > d2_ClipBottom) {
		limit = (d2_ClipBottom - y) * divisor;
	}
	else {
		limit = height;
	}
	carry = 0;
	if (y >= clip_y) {
		for (row = 0; row < limit; row++) {
			emit = row % divisor == 0;
			output = (unsigned short*) x;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor;
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						*output = g_6f0460[*pixels];
						output++;
						pixels += divisor;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				x += surface[4] * 2;
			}
			line_count = run;
			run++;
		}
	}
	else {
		for (row = 0; row < limit; row++) {
			output = (unsigned short*) x;
			emit = row % divisor == 0;
			for (i = 0; i < *line_count; i++) {
				output += ((run[0] >> 1) + carry) / (unsigned int) divisor;
				carry = (run[0] >> (carry + 1)) % (unsigned int) divisor;
				if (emit) {
					pixels = (unsigned short*) (run + 2);
					for (n = 0; n < (run[1] + carry) / (unsigned int) divisor; n++) {
						if (row / divisor + y >= d2_ClipTop) {
							*output = g_6f0460[*pixels];
						}
						pixels += divisor;
						output++;
					}
					carry = (run[1] + carry) % (unsigned int) divisor;
				}
				run = (unsigned int*) ((char*) run + run[1] * 2 + 8);
			}
			if (emit) {
				x += surface[4] * 2;
			}
			line_count = run;
			run++;
		}
	}
	return 1;
}
