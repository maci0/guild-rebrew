/* clang-format off */
#include <string.h>

#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern GuiEnt** d2_ZOrderStack;

#if defined(REBREW_GOLDDE)
void ReportClientMessage(char*);

/* ADDRESS: GOLDDE 0x004730e0 */
void d2_ReorderControlInWindow(int index, char* owner)
{
	int i;
	char* p;

	for (i = 0; i < 0x2ff; i++) {
		if (((char**) d2_ZOrderStack)[i] == (char*) d2_Controls + index * 0x2ec) {
			if (i == 0x2ff) {
				((char**) d2_ZOrderStack)[0x2ff] = 0;
			}
			else {
				memmove(&((char**) d2_ZOrderStack)[i], &((char**) d2_ZOrderStack)[i + 1], 0xbf8 - i * 4);
			}
			break;
		}
	}
	for (i = 0x2ff; i >= 0; i--) {
		p = ((char**) d2_ZOrderStack)[i];
		if (p != 0 &&
			((*(char**) (p + 0x30) == owner && *(int*) (p + 0x18) != 0x40) || *(int*) p == *(int*) (owner + 0x26c))) {
			break;
		}
	}
	if (i < 0) {
		ReportClientMessage("Toby, wir haben ein Problem...");
		return;
	}
	memmove(&((char**) d2_ZOrderStack)[i + 2], &((char**) d2_ZOrderStack)[i + 1], 0xbf8 - i * 4);
	((char**) d2_ZOrderStack)[i + 1] = (char*) d2_Controls + index * 0x2ec;
}

#else
/* ADDRESS: GOLD 0x004730d0 */
void d2_ReorderControlInWindow(int index, char* owner)
{
	int i;
	char* p;

	for (i = 0; i < 0x2ff; i++) {
		if (((char**) d2_ZOrderStack)[i] == (char*) d2_Controls + index * 0x2ec) {
			if (i == 0x2ff) {
				((char**) d2_ZOrderStack)[0x2ff] = 0;
			}
			else if (i < 0x2ff) {
				memmove(&((char**) d2_ZOrderStack)[i], &((char**) d2_ZOrderStack)[i + 1], 0xbf8 - i * 4);
			}
			break;
		}
	}
	for (i = 0x2ff; i >= 0; i--) {
		p = ((char**) d2_ZOrderStack)[i];
		if (p != 0 &&
			((*(char**) (p + 0x30) == owner && *(int*) (p + 0x18) != 0x40) || *(int*) p == *(int*) (owner + 0x26c))) {
			break;
		}
	}
	if (i >= 0) {
		if (i < 0x2ff) {
			memmove(&((char**) d2_ZOrderStack)[i + 2], &((char**) d2_ZOrderStack)[i + 1], 0xbf8 - i * 4);
		}
		((char**) d2_ZOrderStack)[i + 1] = (char*) d2_Controls + index * 0x2ec;
	}
}
#endif
