#include "Develop/Units/d2.v1/gold_gui.h"

int d2_GetResourceData(int);

/* ADDRESS: GOLD 0x004759e0 */
/* ADDRESS: GOLDDE 0x004759f0 */
int d2_QueryElementResourceSize(int id, int* out, int* out2)
{
	char* rec;
	char* font;
	char* sub;
	int kind;
	unsigned short w;

	if (id != -1) {
		rec = (char*) &d2_Controls[id];
		kind = *(int*) (rec + 0x18);
		if (kind == 1 || kind == 8 || kind == 5) {
			font = (char*) d2_GetResourceData(*(int*) (rec + 8));
			if (font != 0) {
				kind = *(int*) (rec + 0x18);
				if (kind == 8 || kind == 5) {
					sub = font + *(int*) (font + *(int*) (rec + 0x78) * 4 + 0x45);
					if (sub != 0) {
						w = *(unsigned short*) (sub + 6);
						*out = w;
						w = *(unsigned short*) (sub + 0xa);
						*out2 = w;
					}
					return 1;
				}
				*out = *(unsigned short*) (font + 0x2c);
				*out2 = *(unsigned short*) (font + 0x2e);
				return 1;
			}
		}
	}
	return 0;
}
