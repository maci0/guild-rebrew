/* Generate loan offers from the lender and borrower terms. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"

#include <string.h>
typedef struct {
	int principal_amount;
	int term_days;
	int interest_rate_percent;
} LOAN_OFFER;

extern unsigned char gm_ActiveTownIndex;
extern double dbl_0_01, dbl_1_0_alt, dbl_0_25, dbl_0_5, dbl_0_7, dbl_1_5;
extern float flt_50_0, flt_5_0;

int gm_QueryEntitySum(int, unsigned char);
int gm_CalcPersonWealth(unsigned short);
int he_GetActiveKrediteByLender(int, int, int, char*);
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int gm_CheckPrivilege(int, unsigned short*, unsigned int*);
void cm_RequestMoveCredits(int, int, unsigned char, int);
unsigned short gm_RandomMod(int);

extern char g_7f4ca2[];

/* ADDRESS: GOLDTL 0x0050d6d0 */
/* ADDRESS: GOLDDE 0x004f8420 */
unsigned int gm_GenerateLoanOffers(
	BUILDING_RECORD* bank,
	unsigned short* borrower,
	unsigned int maxOffers,
	int* outOffers
)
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
	float totalFloat;

	flag = 0;
	if (borrower && bank && bank->slot_index.u16 != 0xffff && maxOffers) {
		v21 = gm_QueryEntitySum(bank->object_list_head.s32, gm_ActiveTownIndex);
		if ((char) borrower[1] == 6) {
			if (gm_GameTime.a < 6) {
				v6 = bank->slot_index.u16;
				v2 = *((unsigned int) v6 * 0x21c + g_7f4ca2);
				if (v2 != 6 && v2 != 7) {
					offer = gm_CalcPersonWealth(*borrower) * 0.2;
					have = v21;
					if (have < offer) {
						if (!(offer < 64000.0f)) {
							offer = 64000.0f;
						}
						v21 = (have + offer);
						v8 = (int) offer;
						cm_RequestMoveCredits(bank->entity_id.s32, 0xffffffff, gm_ActiveTownIndex, v8);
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
					}
					else {
						flag = -1;
						*v9 = -1;
					}
				}
				else if (v4 == -1) {
					flag = -1;
					*v9 = -1;
				}
				else {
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
			}
			else if (gm_CheckPrivilege(0xb, borrower, v16) & 2) {
				/* Preserve the native 0x3ee66667 coefficient. */
				ratio = 0.45000002f;
			}
			ratio = (float) total * ratio;
			cap = (double) v21 * dbl_0_5;
			total = (ratio < cap ? ratio : cap);
			totalFloat = (float) total;
			for (loopIndex = 0; loopIndex < maxOffers; loopIndex++) {
				price = -gm_RandomMod(0x1e);
				price = (((double) price * dbl_0_01 + 1.0) * totalFloat);
				if (loopIndex == 0) {
					price = ((double) price * 0.25);
				}
				else if (loopIndex == 1) {
					price = ((double) price * dbl_0_5);
				}
				v6 = gm_RandomMod(6) + 2;
				cap = bank->f_65.s32 * dbl_0_7;
				v18 = (cap + (bank->f_65.s32 * dbl_1_5 - cap) * ((float) v6 * 0.16666667f));
				v2 = *((unsigned int) bank->slot_index.u16 * 0x21c + g_7f4ca2);
				if (v2 != 6 && v2 != 7 && ((char) borrower[1] == 6 || (char) borrower[1] == 7)) {
					v18 =
						(v18 - (float) (((double) (gm_CalcEntityFavor(*borrower, bank->slot_index.u16, 1) - flt_50_0) *
										 dbl_0_01) *
										flt_5_0));
				}
				((LOAN_OFFER*) outOffers)[loopIndex].interest_rate_percent = v18;
				((LOAN_OFFER*) outOffers)[loopIndex].principal_amount = price;
				((LOAN_OFFER*) outOffers)[loopIndex].term_days = v6;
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
