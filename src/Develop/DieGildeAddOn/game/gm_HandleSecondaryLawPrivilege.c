/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

int gm_FormatLawName(void*, int);

/* ADDRESS: GOLD 0x004f5f00 */
/* ADDRESS: GOLDTL 0x004f82f0 */
/* ADDRESS: GOLDDETL 0x004e40d0 */
/* ADDRESS: GOLDDE 0x004f5f00 */
int gm_HandleSecondaryLawPrivilege(char* e, int* s)
{
	GM_LAW_ENTRY rec;
	int r;
	char* p;

	r = 0;
	if (*s == 3 || *s == 1) {
		if (e[0x166] == 0) {
			return 1;
		}
		if (gm_FindLawByKindAndSub(e, 2, &rec) == 0) {
			return 1;
		}
		if (e[2] == 6) {
			gm_FormatLawName((char*) s + 0x14, rec.id);
		}
		if (*(int*) (e + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) (e + 0x1c8) & 0x100000) {
			return 1;
		}
		s[1] = rec.id;
		if (*s == 3) {
			s[0x85] = 2;
			r = d2_ShowGesetzDialog(e, s);
		}
		return r | 2;
	}
	if (*s == 4 || *s == 2) {
		if ((*(int*) (e + 0x1c8) & 0x100) == 0 || (p = *(char**) ((char*) s + 0x21c)) == 0) {
			return 1;
		}
		if (p[0x166] == 0) {
			return 1;
		}
		if (*(int*) (p + 0x1c8) & 0x100000) {
			return 1;
		}
		if (gm_FindLawByKindAndSub(p, 2, &rec) == 0) {
			return 1;
		}
		s[1] = rec.id;
		if (*s == 4) {
			s[0x85] = 2;
			r = d2_ShowGesetzDialog(e, s);
		}
		else if (e[2] == 6) {
			gm_FormatLawName((char*) s + 0x14, rec.id);
		}
		return r | 10;
	}
	return 1;
}
