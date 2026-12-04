#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int __cdecl gm_AmountToUnits(int, unsigned char);
char* __cdecl itoa(int, char*, int);

/* ADDRESS: GOLDTL 0x0050bc10 */
/* ADDRESS: GOLDDE 0x004f6c50 */
void __cdecl d2_FormatCurrencyString(int value, unsigned char mode, char* dst)
{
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
			if (scaled >= 1000) {


			itoa(scaled, digits, 10); written = -1;
			n = strlen(digits);
			p = ((double) (strlen(digits) - 1) * flt_one_third
				+ strlen(digits));
			
			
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
			return; }
			sprintf(dst, "-%i%c", scaled, 0x11); return; }
	} else if (scaled >= 1000) {


		itoa(scaled, digits, 10); written = -1;
		n = strlen(digits);
		p = ((double) (strlen(digits) - 1) * flt_one_third
			+ (int) strlen(digits));
		
		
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
		sprintf(dst, "%s%c", text, 0x11);
		return;
	} else if (scaled != 0) { sprintf(dst, "%i%c", scaled, 0x11); return; }
	sprintf(dst, "0%c", 0x11);
}
