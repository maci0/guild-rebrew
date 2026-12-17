/* ADDRESS: GOLDTL 0x00455f60 */
/* ADDRESS: GOLDDETL 0x0044b720 */
void d3_RasterizeFlatHeightSpan(int z, int dz, int mode, int w, unsigned char* dst)
{
	int i;
	unsigned char v;

	if (w > 0) {
		v = (z >> 16);
		for (i = w; i != 0; i--) {
			if (v >= *dst) {
				*dst = v;
			}
			dst++;
		}
	}
}
