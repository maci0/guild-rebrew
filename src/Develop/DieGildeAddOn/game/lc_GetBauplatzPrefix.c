/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_placement.h"
/* clang-format on */

/* SIZE 0x50 */
typedef struct {
	char name[0x20];
	int ids[12];
} Entry;

Entry lc_BauplatzPrefixes[15] = {
	{"bk_BRUNNEN", {8, 9, 10}},
	{"bk_GEFAENGNIS", {17, 18, 19}},
	{"bk_HANDWERK", {11, 12, 13, 14, 15, 16, 23, 24, 25, 26, 27, 28}},
	{"bk_HANDWERK", {41, 42, 43, 47, 48, 49, 50, 51, 52, 33, 34, 35}},
	{"bk_HANDWERK", {72, 73, 74, 81, 82, 83, 78, 79, 80}},
	{"bk_KIRCHE_KL", {20}},
	{"bk_KIRCHE_GR", {22, 21}},
	{"bk_RATHAUS", {36, 37, 38}},
	{"bk_STADTWACHE", {44, 45, 46}},
	{"bk_WIRTSHAUS_GR", {53, 54, 55}},
	{"bk_WOHNSITZ_KL", {4, 5, 1, 2, 3}},
	{"bk_WOHNSITZ_GR", {6, 7}},
	{"bk_ZUNFTHAUS", {56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67}},
	{"bk_STATUEN", {84, 85, 86}},
	{"bk_DOMIZIL", {75, 76, 77}},
};

/* ADDRESS: GOLDDETL 0x0057d7a0 */
/* ADDRESS: GOLDDE 0x0058f640 */
int lc_GetBauplatzPrefix(int key, char* out)
{
	int i;
	int j;
	int* p;

	for (i = 0; i < 15; i++) {
		for (j = 0, p = lc_BauplatzPrefixes[i].ids; j < 12; j++, p++) {
			if (*p == key) {
				strcpy(out, lc_BauplatzPrefixes[i].name);
				return 1;
			}
		}
	}
	return 0;
}
