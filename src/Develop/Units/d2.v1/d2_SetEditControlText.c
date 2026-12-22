/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/gold_gui.h"
/* clang-format on */

typedef struct Slot {
	char pad0[0x18];
	int w;
	char pad1c[0x40 - 0x1c];
	char* link;
	char pad44[0x84 - 0x44];
	int font;
	int pad88;
	char* buf;
	char copy[0x40];
	int len;
	char padd4[0x2f4 - 0xd4];
} Slot;
/* SIZE 0x2f4 */

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

int d2_MeasureTextWidth(const char* text, int font);
int d2_MeasureTextWidth(const char* text, int font);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00473b20 */
/* ADDRESS: GOLDDE 0x00473b30 */
void d2_SetEditControlText(int slot, char* text)
{
	GuiEnt* s;
	char* par;
	int n;

	s = &d2_Controls[slot];
	par = (char*) s->parent;
	if (par && s->buf) {
		if (s->u.edit.len) {
			memmove(
				s->buf,
				s->buf + s->u.edit.len,
				strlen(*(char**) (par + 0x2c)) - (s->buf - *(char**) (par + 0x2c)) + 1
			);
		}
		n = strlen(text);
		s->u.edit.len = n;
		memmove(s->buf + n, s->buf, strlen(*(char**) (par + 0x2c)) - (s->buf - *(char**) (par + 0x2c)) + 1);
		memcpy(s->buf, text, n);
		s->w = d2_MeasureTextWidth(text, s->font);
		strcpy(s->u.edit.copy, text);
	}
}
#else
/* ADDRESS: GOLDTL 0x0046ff90 */
/* ADDRESS: GOLDDETL 0x004634f0 */
void d2_SetEditControlText(int slot, char* text)
{
	Slot* s;
	char* par;
	int n;

	s = &((Slot*) d2_Controls)[slot];
	par = s->link;
	if (par && s->buf) {
		if (s->len) {
			memmove(s->buf, s->buf + s->len, strlen(*(char**) (par + 0x3c)) - (s->buf - *(char**) (par + 0x3c)) + 1);
		}
		n = strlen(text);
		s->len = n;
		memmove(s->buf + n, s->buf, strlen(*(char**) (par + 0x3c)) - (s->buf - *(char**) (par + 0x3c)) + 1);
		memcpy(s->buf, text, n);
		s->w = d2_MeasureTextWidth(text, s->font);
		strcpy(s->copy, text);
	}
}
#endif
