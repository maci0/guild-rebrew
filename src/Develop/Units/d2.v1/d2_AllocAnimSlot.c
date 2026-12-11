/* ADDRESS: GOLD 0x0047cd10 */
int d2_AllocAnimSlot(unsigned short a, unsigned short b, int rec, unsigned char flags)
{
	int i;
	int v;
	unsigned short w;
	unsigned char c;
	unsigned char* p;
	char* slot;

	i = 0;
	slot = (char*) 0xf8a520;
	while (1) {
		if (*(int*) slot == 0) {
			break;
		}
		slot += 0x11;
		i++;
		if (slot < (char*) 0xf8a630) {
			continue;
		}
		return -1;
	}
	if (i >= 0x10) {
		return -1;
	}
	v = rec;
	w = a;
	*(unsigned short*) (0xf8a52d + i + (i << 4)) = w;
	w = b;
	*(int*) (0xf8a520 + i + (i << 4)) = v;
	*(char*) (0xf8a524 + i + (i << 4)) = 0;
	*(char*) (0xf8a525 + i + (i << 4)) = 0;
	*(unsigned short*) (0xf8a52f + i + (i << 4)) = w;
	*(unsigned short*) (0xf8a526 + i + (i << 4)) = 0;
	p = *(unsigned char**) (v + 0x3e);
	c = *(unsigned char*) (p + v);
	*(unsigned short*) (0xf8a526 + i + (i << 4)) = c;
	w = 1;
	if (flags & 1) {
		*(int*) (0xf8a528 + i + (i << 4)) = w;
	}
	return i;
}
