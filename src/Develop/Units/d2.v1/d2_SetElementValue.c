/* clang-format off */
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "d2_gui.h"
#include "d2_capacity.h"
/* clang-format on */

#ifdef REBREW_GOLD
#define d2_GUI_POOL d2_Controls
#define d2_GUI_ID_LIMIT 0x300
#define d2_GUI_NUMBER_OFFSET 0x80
#define d2_GUI_DIRTY_OFFSET 0x48
#define d2_GUI_STATE_OFFSET 0x28
#else
#define d2_GUI_POOL d2_Controls
#define d2_GUI_ID_LIMIT d2_ELEMENT_CAPACITY
#define d2_GUI_NUMBER_OFFSET 0x90
#define d2_GUI_DIRTY_OFFSET 0x58
#define d2_GUI_STATE_OFFSET 0x38
#endif

/* Inferred interface: widget kind and flags select the payload. */
/* ADDRESS: GOLDTL 0x00472380 */
/* ADDRESS: GOLDDETL 0x004656a0 */
/* ADDRESS: GOLDDE 0x00475cb0 */
void d2_SetElementValue(int id, ...)
{
	D2_GUI_ITEM* e;
	char* sub;
	int fl;
	int step;
	int v;
	int n;
	int firstValue;
	int secondValue;
	int thirdValue;
	int fourthValue;
	char* text;
	va_list ap;

	if (id == -1 || id > d2_GUI_ID_LIMIT) {
		return;
	}
	va_start(ap, id);
	e = &((D2_GUI_ITEM*) d2_GUI_POOL)[id];
	if (e->kind == 0x41) {
		sub = e->data;
		if (*(int*) (sub + 0x28) & 1) {
			text = va_arg(ap, char*);
			if (strlen(text) > 0xfe) {
				va_end(ap);
				return;
			}
			strcpy(sub + 0x2c, text);
			va_end(ap);
			return;
		}
		if (*(int*) (sub + 0x28) & 2) {
			firstValue = va_arg(ap, int);
			secondValue = va_arg(ap, int);
			thirdValue = va_arg(ap, int);
			*(int*) (sub + 0x1c) = firstValue;
			*(int*) (sub + 0x18) = secondValue;
			*(int*) (sub + 0x12c) = thirdValue;
			_itoa(thirdValue, sub + 0x2c, 10);
			fl = *(int*) (sub + 0x28);
			if (fl & 0x80) {
				step = d2_GetValueStep(sub);
				*(int*) (sub + 0x18) -= (*(int*) (sub + 0x18) - *(int*) (sub + 0x1c)) % step;
				*(int*) (sub + 0x1c) += (*(int*) (sub + 0x18) - *(int*) (sub + 0x1c)) % step;
				v = *(int*) (sub + 0x12c) / step * step;
				n = (*(int*) (sub + 0x18) - *(int*) (sub + 0x1c)) / step;
				*(int*) (sub + 0x12c) = v;
				if (n > 0x19) {
					*(int*) (sub + 0x18) = step * 25;
				}
				if (v == -1 && (fl & 0x40)) {
					va_end(ap);
					return;
				}
				*(int*) (sub + 0x12c) = *(int*) (sub + 0x1c) > v ? *(int*) (sub + 0x1c) : v;
			}
			va_end(ap);
			return;
		}
	}
	if (e->kind == 0x45) {
		firstValue = va_arg(ap, int);
		secondValue = va_arg(ap, int);
		thirdValue = va_arg(ap, int);
		*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET) = firstValue;
		*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET + 4) = secondValue;
		*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET - 4) = thirdValue;
		if (*((unsigned char*) e + d2_GUI_NUMBER_OFFSET + 8) & 0x10) {
			fourthValue = va_arg(ap, int);
			*(int*) ((char*) e + d2_GUI_NUMBER_OFFSET + 0x10) = fourthValue;
		}
	}
	else if (*(int*) ((char*) e + d2_GUI_DIRTY_OFFSET) != 0 || *(int*) ((char*) e + d2_GUI_DIRTY_OFFSET + 4) != 0) {
		firstValue = va_arg(ap, int);
		*(int*) ((char*) e + d2_GUI_STATE_OFFSET + 4) = *(int*) ((char*) e + d2_GUI_STATE_OFFSET) =
			(unsigned char) firstValue;
	}
	va_end(ap);
}
