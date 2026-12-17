/* SIZE 0xc */
typedef struct {
	char* e;
	char b;
	int c;
} E402950;

/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V402950;

extern int ch_FadeSlots[0x30];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void ch_SetVisible(char* e, int on);
void d3_ChangeObjectTransparency(char* o, int v, V402950 c);

void ch_StartFade(char* e, char b)
{
	int i;
	V402950 v;
	char* o;

	for (i = 0; i < 16; i++) {
		if (((E402950*) ch_FadeSlots)[i].e == 0) {
			break;
		}
	}
	if (i >= 16) {
		return;
	}
	((E402950*) ch_FadeSlots)[i].e = e;
	((E402950*) ch_FadeSlots)[i].b = b;
	((E402950*) ch_FadeSlots)[i].c = ch_UpdateTime - 1;
	ch_SetVisible(e, 1);
	*(int*) &v = 0;
	v.r = 0xff;
	v.f0 = 0;
	o = *(char**) (e + 0x34);
	d3_ChangeObjectTransparency(o, *(int*) (o + 0x1cc), v);
	if (*(char***) (e + 0x124) != 0) {
		o = **(char***) (e + 0x124);
		d3_ChangeObjectTransparency(o, *(int*) (o + 0x1cc), v);
	}
	*(short*) (e + 0x8c) |= 0x40;
}
