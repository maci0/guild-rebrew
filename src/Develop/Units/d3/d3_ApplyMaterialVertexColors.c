/* ADDRESS: GOLD 0x00452f90 */
/* ADDRESS: GOLDDE 0x00452fa0 */
void d3_ApplyMaterialVertexColors(char* mesh, char* obj)
{
	unsigned char flags;
	unsigned char b211;
	unsigned char low;
	unsigned char high;
	register char* vert;
	register int i;
	char* p;
	unsigned int col;
	volatile float scale;
	volatile float bias;
	float v;
	int c;
	char* dst;
	int out;
	unsigned char bc;
	unsigned int rep;
	int* volatile pout;

	flags = *(unsigned char*) (mesh + 0x212);
	b211 = *(unsigned char*) (mesh + 0x211);
	low = (unsigned char) ~flags & 1;
	high = (unsigned char) ~b211 >> 7;
	if (flags & 2) {
		return;
	}
	vert = *(char**) (obj + 4);
	i = 0;
	if (i < *(int*) (obj + 0xc)) {
		do {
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
				if (((unsigned char*) &col)[2] & 1) {
					pout = &out;
					bias = (float) ((unsigned char*) &col)[1];
					scale = (float) ((unsigned char*) &col)[0];
					for (c = 0; c < 3; c++) {
						dst = *(char**) (vert + c * 4);
						v = (((float*) dst)[0xc] * 0.30f + ((float*) dst)[0xd] * 0.59f + ((float*) dst)[0xe] * 0.11f +
							 bias) *
							0.00390625f;
						v *= scale;
						if (255.0f < v) {
							v = 255.0f;
						}
						*pout = v;
						bc = (unsigned char) *pout;
						((unsigned char*) &rep)[3] = bc;
						((unsigned char*) &rep)[0] = bc;
						((unsigned char*) &rep)[1] = bc;
						((unsigned char*) &rep)[2] = bc;
						*(unsigned int*) (dst + 0x40) = rep;
						*(unsigned int*) (dst + 0x44) = rep;
					}
				}
				else if ((bc = ((unsigned char*) &col)[0]) < 0xff) {
					for (c = 0; c < 3; c++) {
						dst = *(char**) (vert + c * 4);
						*(unsigned char*) (dst + 0x43) = bc;
						*(unsigned char*) (dst + 0x47) = bc;
					}
				}
			}
			vert += 0x28;
			i++;
		} while (i < *(int*) (obj + 0xc));
	}
}
