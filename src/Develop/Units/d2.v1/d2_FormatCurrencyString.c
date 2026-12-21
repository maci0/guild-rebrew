/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

int gm_AmountToUnits(int, unsigned char);
char* itoa(int, char*, int);

/* ADDRESS: GOLDTL 0x0050bc10 */
/* ADDRESS: GOLD 0x00508ab0 */
/* ADDRESS: GOLDDETL 0x004f6c50 */
/* ADDRESS: GOLDDE 0x00508a80 */
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst)
{
	int _cond_934;
	register int _dummy_reg_87 = 0;
	register int _dummy_reg_90 = 0;
	char digits[0x40];
	char text[0x80];
	int scaled;
	int n;
	int p;
	int i;
	int written;

	scaled = gm_AmountToUnits(abs(value), mode);
	if (value < 0) {
		if (scaled != 0) {
			_cond_934 = (scaled >= 1000);
			if (_cond_934) {

				itoa(scaled, digits, 10);
				written = -1;
				n = strlen(digits);
				p = strlen(digits) + (flt_one_third * (strlen(digits) - 1));

				i = strlen(digits);
				if (i >= 0) {
					char* c;
					c = text + p;
					do {
						*c = digits[i];
						c--;
						if (i != 0 && written > 0 && (written + 1) % 3 == 0) {
							*c = '.';
							c--;
						}
						written++;
					} while (--i >= 0);
				}
				text[p] = 0;
				sprintf(dst, "-%s%c", text, 0x11);
				return;
			}
			sprintf(dst, "-%i%c", scaled, 0x11);
			return;
		}
	}
	else if (scaled >= 1000) {

		itoa(scaled, digits, 10);
		written = -1;
		n = strlen(digits);
		p = strlen(digits) + ((strlen(digits) - 1) * flt_one_third);

		i = strlen(digits);
		if (i >= 0) {
			char* c;
			c = text + p;
			do {
				*c = digits[i];
				c--;
				if (i != 0 && written > 0 && (1 + written) % 3 == 0) {
					*c = '.';
					c--;
				}
				written++;
			} while (--i >= 0);
		}
		text[p] = 0;
		sprintf(dst, "%s%c", text, 0x11);
		return;
	}
	else if (scaled != 0) {
		sprintf(dst, "%i%c", scaled, 0x11);
		return;
	}
	sprintf(dst, "0%c", 0x11);
}
