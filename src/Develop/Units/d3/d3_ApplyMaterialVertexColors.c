/* ADDRESS: GOLD 0x00452f90 */
void d3_ApplyMaterialVertexColors(char* mesh, char* obj)
{
	unsigned char flags;
	unsigned char b211;
	unsigned char low;
	unsigned char high;
	char* vert;
	int i;
	char* p;
	unsigned int col;
	float bias;
	float scale;
	float v;
	int c;
	char* dst;
	int out;

	flags = *(unsigned char*) (mesh + 0x212);
	b211 = *(unsigned char*) (mesh + 0x211);
	low = (unsigned char) ~flags & 1;
	high = (unsigned char) ~b211 >> 7;
	if (flags & 2) {
		return;
	}
	vert = *(char**) (obj + 4);
	i = *(int*) (obj + 0xc);
	if (i <= 0) {
		return;
	}
	for (;;) {
		p = *(char**) (vert + 0x14);
		if (p != 0) {
			if (low) {
				*(unsigned char*) (vert + 0x26) =
					((((*(unsigned char*) (p + 0x68) >> 2) ^ *(unsigned char*) (vert + 0x26)) & 4) ^
					 *(unsigned char*) (vert + 0x26));
			}
			if (high) {
				col = *(unsigned int*) (p + 0x6c);
			}
			else {
				col = *(unsigned int*) (obj + 0x190);
			}
			if ((col >> 8) & 1) {
				bias = (float) (col & 0xff);
				scale = (float) ((col >> 16) & 0xff);
				for (c = 0; c < 3; c++) {
					dst = *(char**) (vert + c * 4);
					v = (((float*) dst)[0xc] * 0.30f + ((float*) dst)[0xd] * 0.59f + ((float*) dst)[0xe] * 0.11f +
						 bias) *
						0.00390625f * scale;
					if (255.0f < v) {
						out = 0x437f0000;
					}
					else {
						out = (int) v;
					}
					*(int*) (dst + 0x40) = out;
					*(int*) (dst + 0x44) = out;
				}
			}
			else if (col < 0xff) {
				for (c = 0; c < 3; c++) {
					dst = *(char**) (vert + c * 4);
					*(unsigned char*) (dst + 0x43) = col & 0xff;
					*(unsigned char*) (dst + 0x47) = col & 0xff;
				}
			}
		}
		i = *(int*) (obj + 0xc);
		vert += 0x28;
		if (++i > *(int*) (obj + 0xc)) {
			break;
		}
	}
}
