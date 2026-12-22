/* ADDRESS: GOLD 0x004fec10 */
/* ADDRESS: GOLDDE 0x004fec10 */
int gm_UpdateMarketStockSlots(void)
{
	typedef char*(__cdecl * P0)(void);
	typedef char*(__cdecl * P1)(int);
	typedef char*(__cdecl * P2)(int, int);
	typedef char*(__cdecl * P3)(int, int, int);
	typedef char*(__cdecl * P4)(int, int, int, int);
	typedef char*(__cdecl * P6)(int, int, int, int, unsigned char, int);
	typedef char*(__cdecl * P5)(int, int, int, int, int);
	typedef int(__cdecl * Q0)(void);
	typedef int(__cdecl * Q1)(int);
	typedef int(__cdecl * Q2)(int, int);
	typedef struct {
		int v[32];
	} B32;
	int a;
	int* sp;
	int init[8];
	char buf[128];
	int j;
	char* t;
	char* s;
	char* e;
	char* x;
	char* y;
	char* z2;
	int i;
	int k;
	int n;
	int v;
	int d;
	unsigned short w;
	unsigned char c;

	sp = &a;
	a = sp[44];
	init[0] = 0x92;
	init[1] = 0x93;
	init[2] = 0x94;
	init[3] = 0x95;
	init[4] = 0x96;
	init[5] = 0x97;
	init[6] = 0x2db;
	init[7] = 0;
	*(char**) 0x6f1bc8 = ((P3) 0x402580)(1, 5, 10);
	if (*(char**) 0x6f1bc8 == 0) {
		return 0;
	}
	v = (sp[44] << 4) + sp[44];
	v = v + v * 4;
	v = sp[44] + v * 8;
	t = &((char*) 0x6f2000)[v << 4];
	e = t;
	d = *(unsigned char*) 0x6f1bd0;
	if (sp[44] == d) {
		s = e + 4;
		i = 0x55;
		while (i != 0) {
			*(int*) s = 0;
			s += 0x80;
			i--;
		}
		x = ((P2) 0x402580)(1, 6);
		while (x != 0) {
			d = *(unsigned char*) x;
			s = *(char**) 0x6f1000 + d;
			if (*(char*) (s + (((d + d * 2) * 16 + d) * 3) * 4) != 10) {
				y = ((P4) 0x401280)(*(int*) (x + 0x5d), 1, 0, 0xff);
				if (y != 0) {
					s = t;
					j = 0;
					while (j < 0x55) {
						if (*(unsigned short*) s != 0) {
							z2 = ((P4) 0x401280)(*(int*) (y + 0x14), 1, 0, *(unsigned short*) s);
							if (z2 != 0) {
								*(int*) (s + 4) = 1;
								x = *(char**) 0x6f1004 + (*(unsigned short*) s << 6) + *(unsigned short*) s;
								x += 0x2e;
								i = 0x55;
								e = t;
								while (i != 0) {
									w = *(unsigned short*) e;
									z2 = x;
									k = 4;
									while (k != 0) {
										if (w == *(unsigned short*) z2) {
											*(int*) (e + 4) = 1;
										}
										z2 += 2;
										k--;
									}
									e += 0x80;
									i--;
								}
							}
						}
						s += 0x80;
						j++;
					}
				}
			}
			x = ((P0) 0x402420)();
		}
		e = t;
		n = 0x55;
		do {
			*(B32*) buf = *(B32*) t;
			x = ((P4) 0x401280)(*(int*) (*(char**) 0x6f1bc8 + 0x5d), 1, 0, (int) *(unsigned short*) (e + 0x3c));
			if (x != 0) {
				y = ((P4) (char*) 0x401280)(*(int*) (x + 0x14), 1, 0, 0xff);
				if (y == 0) {
					y = ((P6) 0x4fbe00)(*(int*) (x + 2), -1, 0xff, 1, *(unsigned char*) 0x6f1bd0, 0);
					if (((Q1) (char*) 0x4fba00)((int) y) == 0) {
						do {
							((Q0) (char*) 0x431220)();
						} while (((Q1) (char*) 0x4fba00)((int) y) == 0);
					}
					y = (char*) ((Q1) 0x4fbb00)((int) y);
					if (y == 0) {
						y = x;
					}
				}
				if (*(int*) (e + 4) != 0) {
					z2 = ((P4) (char*) 0x401280)(*(int*) (y + 0x14), 1, 0, *(unsigned short*) e);
					if (z2 == 0) {
						y = ((P6) (char*) 0x4fbe00)(
							*(int*) (y + 2),
							-1,
							*(unsigned short*) e,
							1,
							*(unsigned char*) 0x6f1bd0,
							0
						);
						if (((Q1) (char*) 0x4fba00)((int) y) == 0) {
							do {
								((Q0) (char*) 0x431220)();
							} while (((Q1) (char*) 0x4fba00)((int) y) == 0);
						}
					}
				}
				else {
					z2 = ((P4) (char*) 0x401280)(*(int*) (y + 0x14), 1, 0, *(unsigned short*) e);
					if (z2 != 0) {
						y = ((P6) (char*) 0x4fbe00)(
							-1,
							*(int*) (y + 2),
							*(unsigned short*) e,
							*(int*) (z2 + 0xe),
							*(unsigned char*) 0x6f1bd0,
							0
						);
						if (((Q1) (char*) 0x4fba00)((int) y) == 0) {
							do {
								((Q0) (char*) 0x431220)();
							} while (((Q1) (char*) 0x4fba00)((int) y) == 0);
						}
					}
				}
				((Q2) (char*) 0x4fc200)((int) buf, sp[44]);
			}
			e += 0x80;
			t += 0x80;
		} while (--n != 0);
		i = 0x92;
		s = (char*) init;
		do {
			j = 0;
			x = ((P4) 0x401280)(*(int*) (*(char**) 0x6f1bc8 + 0x5d), 1, 0, i);
			if (x != 0) {
				y = ((P4) (char*) 0x401280)(*(int*) (x + 0x14), 1, 0, 0xff);
				if (y != 0) {
					z2 = ((P3) 0x401280)(*(int*) (y + 0x14), 1, 5);
					if (z2 != 0) {
						do {
							j++;
						} while (((P0) 0x4010b0)() != 0);
					}
					y = ((P4) 0x401280)(*(int*) (x + 0x14), 1, 4, 0x11);
					if (y != 0) {
						v = *(unsigned char*) (y + 0x1c);
						if (v < j) {
							j = j - v;
							((Q2) 0x4fbc00)((int) y, *(int*) (y + 2));
							((int(__cdecl*)(int, int, char*, int*)) 0x4fbd00)(1, 1, y + 0x1c - *(char**) 0x6f1008, &j);
							((Q0) 0x4fbf00)();
						}
					}
				}
			}
			i = *(int*) (s + 4);
			s += 4;
		} while (i != 0);
		return 0;
	}
	x = ((P1) 0x4023f0)(sp[44]);
	if (x == 0) {
		return 0;
	}
	y = ((P5) 0x401280)(*(int*) (x + 0x5d), 2, 0, 0x1db, 6);
	if (y == 0) {
		return 0;
	}
	z2 = ((P5) 0x401280)(*(int*) (x + 0x5d), 2, 0, 0x1dc, 6);
	if (z2 == 0) {
		return 0;
	}
	((Q0) 0x4fbb20)();
	e = t;
	n = 0x55;
	do {
		*(B32*) buf = *(B32*) t;
		if (*(unsigned short*) buf != 0) {
			s = ((P4) 0x401280)(*(int*) (y + 0x14), 1, 0, *(unsigned short*) buf);
			if (s == 0) {
				s = ((P4) 0x401280)(*(int*) (z2 + 0x14), 1, 0, *(unsigned short*) buf);
			}
			if (s != 0) {
				c = *(unsigned char*) (buf + 0x28);
				if (c == 0) {
					c = (unsigned char) ((Q1) 0x4f0000)(0xff);
				}
				else {
					v = ((Q1) 0x4f0000)(8);
					c = *(unsigned char*) (buf + 0x28);
					c += (unsigned char) v + 0x18;
				}
				*(unsigned char*) (buf + 0x28) = c;
				*(int*) (buf + 4) = c <= 0x80;
			}
			else {
				*(int*) (buf + 4) = 0;
			}
			((Q2) (char*) 0x4fc200)((int) buf, sp[44]);
		}
		e += 0x80;
		t += 0x80;
	} while (--n != 0);
	((Q0) 0x4fbb30)();
	while (((Q0) (char*) 0x4fbb40)() == 0) {
		((Q0) (char*) 0x431220)();
	}
	return 0;
}
