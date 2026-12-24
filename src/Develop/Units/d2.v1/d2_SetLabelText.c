#ifdef REBREW_GOLD
struct d2_TextObj {
	char pad0[0x14];
	unsigned short f14;
	char pad1[0x46];
	int f5c;
	int f60;
	char pad2[0x10];
	short f74;
	char pad3[0x02];
	char* f78;
	char pad4[0x270];
};

extern char* d2_Controls;
unsigned short d2_MeasureTextWidth(char* text, int width);
/* ADDRESS: GOLD 0x004734c0 */
/* ADDRESS: GOLDDE 0x004734d0 */
void d2_SetLabelText(int index, char* text)
{
	char c;
	char* s;
	char* d;

	s = text;
	d = ((struct d2_TextObj*) d2_Controls)[index].f78;
	do {
		c = *s++;
		*d++ = c;
	} while (c != 0);

	if (((struct d2_TextObj*) d2_Controls)[index].f5c == 0 && ((struct d2_TextObj*) d2_Controls)[index].f60 == 0) {
		((struct d2_TextObj*) d2_Controls)[index].f14 =
			d2_MeasureTextWidth(text, ((struct d2_TextObj*) d2_Controls)[index].f74);
	}
}
#else
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

int d2_MeasureTextWidth(const char* s, int a);

/* ADDRESS: GOLDTL 0x0046f940 */
/* ADDRESS: GOLDDETL 0x00462ea0 */
void d2_SetLabelText(int i, const char* s)
{
	const char* p;
	char* d;
	char c;

	p = s;
	d = *(char**) (((char*) &((D2_CONTROL_TL*) d2_Controls)[i].value_088));
	do {
		c = *p++;
		*d++ = c;
	} while (c != 0);
	if (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[i].value_06c)) == 0 &&
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[i].value_070)) == 0) {
		*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[i].width)) =
			d2_MeasureTextWidth(s, *(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[i].font)));
	}
}
#endif
