/* Select three random free building sites around the entity and report
 * their computed offsets. */

#include <string.h>
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct { int values[3]; } LOAN_OFFER;

extern unsigned char gm_ActiveTownIndex;
extern double g_6628f0;
extern double dbl_0_01, g_6629c8, g_662ad8, g_662908, g_6653f8, dbl_1_5;
extern float g_662914, g_662a98;

int __cdecl gm_QueryEntitySum(int, unsigned char);
int __cdecl gm_CalcPersonWealth(unsigned short);
int __cdecl he_GetActiveKrediteByLender(int, int, int, char*);
float __cdecl gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int __cdecl gm_CheckPrivilege(int, unsigned short*, unsigned int*);
void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
unsigned short __cdecl gm_RandomMod(int);

extern char g_7f4ca2[];

/* ADDRESS: GOLDTL 0x0050d6d0 */
/* ADDRESS: GOLDDE 0x004f8420 */
unsigned int __cdecl gm_GenerateLoanOffers(BUILDING_RECORD* bank, unsigned short* borrower, unsigned int maxOffers,
                                  int* outOffers)
{
	char v15[36];
	unsigned int v16[136];
	int v4;
	int v6;
	unsigned int v8;
	int* v9;
	unsigned int loopIndex;
	int* v12;
	int v21;
	int total;
	int price;
	int flag;
	int v18;
	char v2;
	double cap;
	float offer;
	float ratio;
	float have;

	flag = 0;
	if (borrower && bank && bank->slot_index.u16 != 0xffff && maxOffers) {
		v21 = gm_QueryEntitySum(bank->f_5d.s32, gm_ActiveTownIndex);
		if ((char) borrower[1] == 6) {
			if (gm_GameTime.a < 6) {
				v6 = (int) bank->slot_index.u16;
				v2 = *(char*) ((unsigned int) v6 * 0x21c + g_7f4ca2);
				if (v2 != 6 && v2 != 7) {
					offer = gm_CalcPersonWealth(*borrower) * 0.2;
					have = (float) v21;
					if (have < offer) {
						if (!(offer < 64000.0f))
							offer = 64000.0f;
						v21 = (int) (have + offer);
						v8 = (int) offer;
						cm_RequestMoveCredits(bank->entity_id.s32, 0xffffffff,
						             gm_ActiveTownIndex, v8);
					}
				}
			}
			v12 = (int*) (((int) bank) + 0x71);
			v9 = outOffers;
			for (v18 = 0; v18 < 3; v18++, v12 += 3, v9 += 3) {
				v4 = *v12;
				if (v4 > 0) {
					if (v4 < v21) {
						*(LOAN_OFFER*) v9 = *(LOAN_OFFER*) v12;
						flag = -1;
					} else {
						flag = -1;
						*v9 = -1;
					}
				} else if (v4 == -1) {
					flag = -1;
					*v9 = -1;
				} else {
					*v9 = -1;
				}
			}
			if (flag == -1) {
				return 3;
			}
		}
		if (he_GetActiveKrediteByLender(bank->slot_index.u16, 0, 0xffff, v15) < 9) {
			memset(outOffers, 0, maxOffers * 12);
			total = gm_CalcPersonWealth(*borrower);
			memset(v16, 0, 0x220);
			ratio = 0.3f;
			v16[0] = 1;
			if (gm_CheckPrivilege(0xf, borrower, v16) & 2) {
				ratio = 0.6f;
			} else if (gm_CheckPrivilege(0xb, borrower, v16) & 2) {
				/* Preserve the native 0x3ee66667 coefficient. */
				ratio = 0.45000002f;
			}
			ratio = (float) total * ratio;
			cap = (double) v21 * g_662908;
			total = (int) (ratio < cap ? ratio : cap);
			for (loopIndex = 0; loopIndex < maxOffers; loopIndex++) {
				price = -gm_RandomMod(0x1e);
				price = (int) (((double) price * 0.01 + g_6629c8) * (float) total);
				if (loopIndex == 0) {
					price = (int) ((double) price * 0.25);
				} else if (loopIndex == 1) {
					price = (int) ((double) price * g_662908);
				}
				v6 = gm_RandomMod(6) + 2;
				cap = bank->f_65.s32 * g_6653f8;
				v18 = (int) (cap + (bank->f_65.s32 * dbl_1_5 - cap)
				              * ((float) v6 * 0.16666667f));
				v2 = *(char*) ((unsigned int) bank->slot_index.u16 *
				                   0x21c +
				               g_7f4ca2);
				if (v2 != 6 && v2 != 7 &&
				    ((char) borrower[1] == 6 || (char) borrower[1] == 7)) {
					offer = (float) v18;
					v18 = (int) (offer -
					    (float) (((double) (gm_CalcEntityFavor(*borrower, bank->slot_index.u16, 1) - g_662914)
					    * 0.01) * g_662a98));
				}
				outOffers[loopIndex * 3 + 2] = v18;
				outOffers[loopIndex * 3] = price;
				outOffers[loopIndex * 3 + 1] = v6;
			}
			if ((char) borrower[1] == 6) {
				LOAN_OFFER* src;
				LOAN_OFFER* dst;
				v18 = 3;
				src = (LOAN_OFFER*) outOffers;
				dst = (LOAN_OFFER*) (((int) bank) + 0x71);
				do {
					*dst++ = *src++;
				} while (--v18);
			}
			return 3;
		}
	}
	return 0;
}
