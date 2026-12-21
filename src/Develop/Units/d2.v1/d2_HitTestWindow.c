/* clang-format off */
#include "d2_capacity.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#if defined(REBREW_GOLD)
typedef D2_CONTROL_GOLD HitObj;
typedef short HIT_ARG_T;
extern int d2_HitWindowResult;
extern HitObj** d2_ZOrderStack;
#define HIT_STACK d2_ZOrderStack
#define HIT_RESULT d2_HitWindowResult
#define HIT_CAPACITY 0x300
#define HIT_COORD(v) (v)
#define HIT_OWNER(o) ((char*) (o)->value_040)
#define HIT_X(o) ((o)->x)
#define HIT_Y(o) ((o)->y)
#define HIT_WIDTH(o) ((o)->width)
#define HIT_HEIGHT(o) ((o)->height)
#define HIT_TOP(o) ((o)->clip_top)
#define HIT_BOTTOM(o) ((o)->clip_bottom)
#define HIT_HIDDEN(o) ((o)->hidden || (o)->value_038)
#define HIT_KIND(o) (((HitObj*) d2_Controls)[(o)->value_000].kind)
#define HIT_VALUE(o) ((o)->value_078)
#else
typedef struct HitObj {
	int f0;
	char pad4[0xc];
	int f10;
	int f14;
	int f18;
	int f1c;
	char pad20[0x10];
	int f30;
	int f34;
	char pad38[0x10];
	int f48;
	int f4c;
	char* f50;
	char pad54[0x34];
	int f88;
} HitObj;
/* SIZE 0x8c */
typedef int HIT_ARG_T;

extern int d2_HitWindowResult;
extern HitObj** d2_ZOrderStack;
#define HIT_STACK d2_ZOrderStack
#define HIT_RESULT d2_HitWindowResult
#define HIT_CAPACITY d2_ELEMENT_CAPACITY
#define HIT_COORD(v) (v)
#define HIT_OWNER(o) ((o)->f50)
#define HIT_X(o) ((o)->f10)
#define HIT_Y(o) ((o)->f14)
#define HIT_WIDTH(o) ((o)->f18)
#define HIT_HEIGHT(o) ((o)->f1c)
#define HIT_TOP(o) ((o)->f30)
#define HIT_BOTTOM(o) ((o)->f34)
#define HIT_HIDDEN(o) ((o)->f4c != 0 || (o)->f48 != 0)
#define HIT_KIND(o) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(o)->f0].kind)))
#define HIT_VALUE(o) ((o)->f88)
#endif

/* ADDRESS: GOLDTL 0x0046ac40 */
/* ADDRESS: GOLDDETL 0x0045e430 */
/* ADDRESS: GOLDDE 0x0046e190 */
int d2_HitTestWindow(HIT_ARG_T x, HIT_ARG_T y)
{
	HitObj* o;
	int n;
	int hit;

	HIT_RESULT = -1;
	for (n = HIT_CAPACITY - 1; n >= 0; n--) {
		hit = 0;
		o = HIT_STACK[n];
		if (o == 0) {
			continue;
		}
		if (HIT_OWNER(o) != 0) {
			hit = *(int*) (HIT_OWNER(o) + 0x198);
		}
		if (HIT_COORD(x) < HIT_X(o) || HIT_COORD(x) > HIT_X(o) + HIT_WIDTH(o)) {
			continue;
		}
		if (HIT_COORD(y) < HIT_Y(o) || HIT_COORD(y) > HIT_Y(o) + HIT_HEIGHT(o)) {
			continue;
		}
		if (hit != 0) {
			continue;
		}
		if (HIT_COORD(y) < HIT_TOP(o) || HIT_COORD(y) > HIT_BOTTOM(o)) {
			continue;
		}
		if (HIT_HIDDEN(o)) {
			continue;
		}
		if (HIT_KIND(o) != 0x40) {
			continue;
		}
		HIT_RESULT = HIT_VALUE(o);
		break;
	}
	return HIT_RESULT;
}
