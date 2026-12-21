/* clang-format off */
#include <string.h>

#include "Develop/Units/d2.v1/gold_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDE 0x0046bd30 */
void d2_DrawWrappedText(int slot, int n, char* out)
{
	char buf[0x400];
	char* p;
	char* q;
	int i;

	i = 0;
	strcpy(buf, (char*) d2_Controls + slot * 0x2ec + 0xdc);
	q = buf;
	p = strchr(buf + 1, '|');
	for (; i < n; i++) {
		if (p == 0) {
			return;
		}
		q = p;
		p = strchr(p + 1, '|');
	}
	if (p != 0) {
		*p = 0;
		strcpy(out, q);
	}
}
