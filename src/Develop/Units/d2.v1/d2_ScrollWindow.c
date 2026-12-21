#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"

typedef struct D2_SCROLL_WINDOW {
	char pad0[0xa];
	short height;
	char padc[0x244 - 0xc];
	int limit;
	int base;
	int pad24c;
	int scroll;
	int total;
	char pad258[0x3c4 - 0x258];
} D2_SCROLL_WINDOW;

#define SCROLL_WINDOWS ((D2_SCROLL_WINDOW*) d2_Windows)
/* ADDRESS: GOLD 0x00472750 */
/* ADDRESS: GOLDDE 0x00472760 */
void d2_ScrollWindow(int delta, int step, int k)
{
	int scroll;
	int base;
	int sum;
	int height;
	int v;
	int* sp;

	scroll = SCROLL_WINDOWS[k].scroll;
	base = SCROLL_WINDOWS[k].base;
	sum = base + scroll;
	if (sum > 0 && step < 0) {
		v = -sum;
		if (step > v) {
			v = step;
		}
		SCROLL_WINDOWS[k].scroll = v;
	}
	else {
		height = SCROLL_WINDOWS[k].height;
		if (height + base + scroll < SCROLL_WINDOWS[k].limit && step > 0) {
			v = SCROLL_WINDOWS[k].limit - height - base - scroll;
			if (step < v) {
				v = step;
			}
			sp = &SCROLL_WINDOWS[k].scroll;
			*sp += v;
		}
	}
	SCROLL_WINDOWS[k].total += delta;
}
#else
#ifdef REBREW_GOLD
extern int d2_Windows[96];
#endif
#if defined(REBREW_GOLD)
typedef struct D2_SCROLL_WINDOW {
	char pad0[0xa];
	short height;
	char padc[0x244 - 0xc];
	int limit;
	int base;
	int pad24c;
	int scroll;
	int total;
	char pad258[0x3c4 - 0x258];
} D2_SCROLL_WINDOW;

#define SCROLL_WINDOWS ((D2_SCROLL_WINDOW*) d2_Windows)
#else
typedef struct D2_SCROLL_WINDOW {
	char pad0[0x10];
	int height;
	char pad14[0x254 - 0x14];
	int limit;
	int base;
	int pad25c;
	int scroll;
	int total;
	char pad268[0x3cc - 0x268];
} D2_SCROLL_WINDOW;
/* SIZE 0x3cc */

#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];

#define SCROLL_WINDOWS ((D2_SCROLL_WINDOW*) d2_Windows)
#endif

/* ADDRESS: GOLDDETL 0x00462330 */
void d2_ScrollWindow(int delta, int step, int k)
{
	int scroll;
	int base;
	int sum;
	int v;
	int* sp;

	scroll = *&SCROLL_WINDOWS[k].scroll;
	base = SCROLL_WINDOWS[k].base;
	sum = base + scroll;
	if (sum > 0 && step < 0) {
		v = -sum;
		if (step > v) {
			v = step;
		}
		SCROLL_WINDOWS[k].scroll = v;
	}
	else if (sum + SCROLL_WINDOWS[k].height < SCROLL_WINDOWS[k].limit && step > 0) {
		v = SCROLL_WINDOWS[k].limit - *(int*) ((char*) &SCROLL_WINDOWS[k].height) - base - scroll;
		if (step < v) {
			v = step;
		}
		sp = &SCROLL_WINDOWS[k].scroll;
		*sp += v;
	}
	SCROLL_WINDOWS[k].total += delta;
}
#endif
