/* clang-format off */
#include <string.h>
/* clang-format on */

int atoi(char*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

struct HST_LAW_BOUNDS {
	char kind;
	char strict;
	short pad2;
	int lo;
	int hi;
};
/* SIZE 0xc */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x004b0b30 */
/* ADDRESS: GOLDDETL 0x0049ee50 */
/* ADDRESS: GOLDDE 0x004b09f0 */
int hst_HandleGesetz(int a1, int a2, char* arg)
{
	int ids[2];
	int i;
	int n;
	int id;

	if (*arg != '-') {
		return 0;
	}
	{
		char names[2][32] = {"RECHTSPRECHUNG_HAERTE", "AEMTEREINKOMMEN"};
		struct HST_LAW_BOUNDS* r;

		ids[0] = 0;
		ids[1] = 0xf;
		arg++;
		for (i = 0; i < 2; i++) {
			if (memcmp(arg, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		arg += strlen(names[i]);
		if (*arg != '_') {
			return 0;
		}
		arg++;
		n = atoi(arg);
		id = ids[i];
		r = (struct HST_LAW_BOUNDS*) names;
		if (gm_GetLawEntry(id, r) == 0) {
			return 0;
		}
		if ((n < r->lo || n > r->hi) && r->strict != 0) {
			return 0;
		}
		n = MAX(MIN(r->hi, n), r->lo);
	}
	gm_SetLawValue(0, id, n);
	return 1;
}
