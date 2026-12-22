extern int d2_ClipBottom;
extern int d2_ResourceCount;
extern int d2_SuppressTextOutput;
extern char* d2_FileObjTable;

/* ADDRESS: GOLD 0x0046f190 */
/* ADDRESS: GOLDDE 0x0046f1a0 */
int d2_RenderWrappedText(void)
{
	char lines[1536];
	int* args;
	int top;
	int x;
	int y;
	int w;
	int h;
	int flags;
	int len;
	int idx;
	int pos;
	int line;
	int avail;
	int cur;
	int drawx;
	int drawy;
	int tmp;
	int mode;
	int p;
	int q;
	int (*drawfn)(void);
	args = (int*) ((char*) &top + 0x63c);
	x = args[0];
	y = args[1];
	w = args[2];
	h = args[3];
	flags = args[4];
	*(int*) 0x6ed8f4 = 0;
	*(int*) 0x6ed974 = x;
	*(int*) 0x6ed970 = 9999;
	*(int*) 0x6ed8f8 = 0;
	if (!*(int*) 0x6ed8f0) {
		*(int*) 0x6ed8f0 = (*(int(__cdecl*)(char*)) 0x46f1a5)("FONT");
	}
	tmp = *(unsigned short*) ((char*) *(int*) 0x6ed8f0 + 0x2e);
	*(int*) 0x6ed978 = tmp;
	for (idx = 0; idx < 384; idx++) {
		((int*) lines)[idx] = 0;
	}
	if (flags & 0xa0) {
		if (flags & 0x100) {
			drawx = x;
			drawy = x;
		}
		else {
			drawx = w - 9999 + x;
			drawy = y;
		}
		if (!(flags & 0x80)) {
			if (drawx + w > *(short*) 0x6ed900) {
				*(int*) 0x6ed970 = *(short*) 0x6ed900 - drawx;
			}
			if (drawy + h > *(short*) 0x6ed904) {
				drawy = *(short*) 0x6ed904 - h;
				y = drawy;
			}
		}
		mode = 1;
		if (!(drawy + h >= *(int*) 0x6ed908)) {
			mode = 0;
		}
		if (!(drawy <= d2_ClipBottom)) {
			mode = 0;
		}
		if (drawy < *(int*) 0x6ed908) {
			h -= *(int*) 0x6ed908 - drawy;
			drawy = *(int*) 0x6ed908;
		}
		if (drawy + h > d2_ClipBottom) {
			h = d2_ClipBottom - drawy;
		}
		if (mode) {
			(*(void(__cdecl*)(int)) 0x4650a0)(args[5]);
			tmp = *(int*) ((char*) *(int*) 0x6ed910 + 0x74);
			drawx = drawy / 2 + drawx;
			drawy = h / 2 + drawy;
			(*(void(__cdecl*)(int, int, int, int)) 0x45c0c0)(tmp, drawx, drawy, args[6]);
			(*(void(__cdecl*)(int)) 0x465020)(args[6]);
		}
		*(int*) 0x6ed8f4 = w;
		*(int*) 0x6ed8f8 = h;
	}
	drawfn = (int (*)(void)) 0x45a000;
	if (flags & 0x40) {
		drawfn = (int (*)(void)) 0x45a100;
	}
	len = 0;
	if (args[2]) {
		for (len = 0; ((char*) args[2])[len]; len++) {
		}
	}
	*(int*) &lines[1536 - 4] = len;
	pos = 0;
	idx = 0;
	avail = w + *(int*) 0x6ed970;
	while (pos < len) {
		char* src;
		char* dst;
		src = (char*) args[2] + pos;
		dst = lines + idx * 96;
		p = 0;
		do {
			dst[p] = src[p];
			p++;
		} while (src[p]);
		dst[p] = 0;
		cur = 0;
		for (q = 0; dst[q]; q++) {
			cur += (*(int(__cdecl*)(int, char*)) 0x45b870)((int) d2_FileObjTable, dst + q);
		}
		if (!(avail >= idx * 96 + cur)) {
			cur = avail;
		}
		pos += p;
		idx++;
		if (p == 0) {
			break;
		}
	}
	*(int*) &lines[1536 - 8] = idx;
	*(int*) &lines[1536 - 12] = pos;
	*(int*) &lines[1536 - 16] = cur;
	{
		int dx;
		int dy;
		int gw;
		int adv;
		char* cp;
		dx = x;
		dy = y;
		for (line = 0; line < idx; line++) {
			cp = lines + line * 96;
			dx = x;
			if (flags & 8) {
				cur = 0;
				for (q = 0; cp[q]; q++) {
					cur += (*(int(__cdecl*)(int, char*)) 0x45b870)((int) d2_FileObjTable, cp + q);
				}
				dx = x + (w - cur) / 2;
			}
			else if (flags & 0x10) {
				cur = 0;
				for (q = 0; cp[q]; q++) {
					cur += (*(int(__cdecl*)(int, char*)) 0x45b870)((int) d2_FileObjTable, cp + q);
				}
				dx = x + w - cur;
			}
			for (q = 0; cp[q]; q++) {
				if (cp[q] == 0x7e) {
					cp[q] = 0x2d;
				}
				gw = (*(int(__cdecl*)(int, char*)) 0x45b870)((int) d2_FileObjTable, cp + q);
				adv = gw;
				if (gw) {
					adv += *(short*) ((char*) gw + 0x1a) + d2_ResourceCount;
				}
				if (cp[q] == 0x20) {
					dx += adv;
					continue;
				}
				tmp = 0;
				*(char*) &tmp = cp[q];
				if (flags & 4) {
					(*(void(__cdecl*)(int, int, int, int, int)) 0x45a100)(*(int*) 0x6ed8f0, dx + 6, dy + 6, tmp, 0);
				}
				(*(void(__cdecl*)(int, int, int, int, int)) drawfn)(*(int*) 0x6ed8f0, dx, dy, tmp, 0);
				if (flags & 2) {
					(*(void(__cdecl*)(int, int, int, int, int)) 0x45a100)(*(int*) 0x6ed8f0, dx, dy, tmp, 0);
				}
				else if (flags & 1) {
					(*(void(__cdecl*)(int, int, int, int, int)) 0x45a000)(*(int*) 0x6ed8f0, dx, dy, tmp, 0);
				}
				dx += adv;
				if (dx > x + w + d2_ResourceCount) {
					while (dx > x + w + d2_ResourceCount) {
						dx = x;
						dy += d2_SuppressTextOutput;
					}
				}
			}
			dy += d2_SuppressTextOutput;
			if (dx - x > *(int*) 0x6ed8f4) {
				*(int*) 0x6ed8f4 = dx - x;
			}
		}
		if (dy - y > *(int*) 0x6ed8f8) {
			*(int*) 0x6ed8f8 = dy - y - d2_SuppressTextOutput;
		}
	}
	return 0;
}
