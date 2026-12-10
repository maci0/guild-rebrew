/* ADDRESS: GOLD 0x0043fc10 */
int d3_AcquireFloorTileTexture(void)
{
	int* p;
	int i, j, n, k, v, c, s;
	unsigned char *src, *dst;

	p = d3_AcquireFloorTileTexture();
	if (p == 0) {
		return 0;
	}

	n = *p;
	if (n == 0) {
		return 0;
	}

	for (i = 0; i < n; i++) {
		src = (unsigned char*) p + 4 + i * 4;
		dst = (unsigned char*) p + 4 + i * 4;
		for (j = 0; j < n; j++) {
			k = (i + j) % n;
			v = src[k];
			*dst = v;
			dst++;
		}
	}

	return *p;
}
