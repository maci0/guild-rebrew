#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004f3c50 */
int gm_CollectTopStraftaten(int* ids, int* counts, int id)
{
	int list[0x200];
	int i;
	int* w;
	int* e;
	int key;
	int n;
	int j;
	int c;
	int v;
	int k;
	int t;
	int t2;
	int* cp;
	int* ip;
	int d;

	n = 0;
	d = (int) ids - (int) counts;
	for (i = 0; i < 0x20; i++) {
		*(int*) (d + (int) counts + i * 4) = -1;
		counts[i] = 0;
	}
	for (i = 0; i < 0x200; i++) {
		list[i] = -1;
	}
	w = list;
	key = ((int*) gm_EntityIdField)[(unsigned short) id * 0x87];
	e = ((int*) 0x91b6e0) + (unsigned short) id * 0x87;
	for (e = (int*) 0x91b6e4; (int) e < 0x91f6e4; e += 2) {
		if (e[-1] == key) {
			k = FindStraftatIndexById(e[0]);
			if (k != -1 && *(int*) (0x91f725 + k * 0x2d) == 1) {
				*w++ = *(int*) (0x91f716 + k * 0x2d);
			}
		}
	}
	for (i = 1, w = list; i - 1 < 0x200; w++, i++) {
		v = *w;
		if (v == -1) {
			continue;
		}
		c = 1;
		n++;
		*w = -1;
		for (j = i; j < 0x200; j++) {
			if (list[j] == v) {
				c++;
				list[j] = -1;
			}
		}
		if (c > counts[31]) {
			counts[31] = c;
			ids[31] = v;
		}
		for (k = 31, cp = counts + 30; k > 0; k--, cp--) {
			if (cp[1] > cp[0]) {
				v = cp[1];
				t = *(int*) (d + (int) cp);
				t2 = ids[k];
				ids[k] = t;
				cp[1] = cp[0];
				*(int*) (d + (int) cp) = t2;
				cp[0] = v;
			}
		}
	}
	if (n > 0x20) {
		n = 0x20;
	}
	return n;
}
