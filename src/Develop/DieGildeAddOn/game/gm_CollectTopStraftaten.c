#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004f3c50 */
int gm_CollectTopStraftaten(int* ids, int* counts, int id)
{
	char _pad_85[12];
	int list[0x200];
	int* w;
	int* e;
	int key;
	int n;
	int i;
	int j;
	int c;
	int v;
	int k;
	int t;
	int t2;
	int* cp;
	int* ip;
	int d;

	n ^= n;
	d = (int) ids - (int) counts;
	for (i = 0; i < 0x20; i++) {
		ids[i] = -1;
		counts[i] = 0;
	}
	for (i = 0; i < 0x200; i++) {
		list[i] = -1;
	}
	w = list;
	key = *(int*) (gm_EntityIdField + (unsigned short) id * 0x21c);
	e = (int*) 0x91b6e4;
	if ((int) e < 0x91f6e4) {
		do {
			if (e[-1] == key) {
				if (0) {
				}
				k = ((int (*)(short)) FindStraftatIndexById)(e[0]);
				if (!(k != -1 && *(int*) (0x91f725 + k * 0x2d) == 1)) {
					*w++ = *(int*) (0x91f716 + k * 0x2d);
				}
			}
			e = e + 2;
		} while ((int) e < 0x91f6e4);
	}
	for (i = 1, w = list; i - 1 < 0x200; w++, i++) {
		v = *w;
		if (v == -1) {
			continue;
		}
		else {
			n++;
			*w = -1;
			c = 1;
			j = i;
			if (j < 0x200) {
			_loop_96:
				if (!(j < 0x200)) {
					goto _end_96;
				}
				if (list[j] == v) {
					c++;
					list[j] = -1;
				}
				j++;
				goto _loop_96;
			_end_96:;
			}
			if (c > counts[31]) {
				counts[31] = c;
				ids[31] = v;
			}
			for (k = 31, cp = counts + 30, ip = ids + 30; k > 0; k--, cp--, ip--) {
				ip = (int*) ((char*) cp + d);
				if (cp[1] > cp[0]) {
					t = *ip;
					t2 = ids[k];
					v = cp[1];
					ids[k] = t;
					cp[1] = cp[0];
					*ip = t2;
					cp[0] = v;
				}
			}
		}
	}
	if (n > 0x20) {
		n = 0x20;
	}
	return n;
}
