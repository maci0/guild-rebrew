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
	char active_loan_actions[36];
	unsigned int privilege_context[136];
	int cached_principal;
	int bank_slot_or_term_days;
	unsigned int credit_transfer_amount;
	int* output_offer_cursor;
	unsigned int loopIndex;
	int* cached_offer_cursor;
	int available_bank_credits;
	int total;
	int price;
	int flag;
	int cache_index_or_interest_or_copy_count;
	char lender_entity_kind;
	double cap;
	float offer;
	float ratio;
	float have;
	float totalFloat;

	flag = 0;
	if (borrower && bank && bank->slot_index.u16 != 0xffff && maxOffers) {
		available_bank_credits = gm_QueryEntitySum(bank->object_list_head.s32, gm_ActiveTownIndex);
		if ((char) borrower[1] == 6) {
			if (gm_GameTime.a < 6) {
				bank_slot_or_term_days = bank->slot_index.u16;
				lender_entity_kind = *((unsigned int) bank_slot_or_term_days * 0x21c + g_7f4ca2);
				if (lender_entity_kind != 6 && lender_entity_kind != 7) {
					offer = gm_CalcPersonWealth(*borrower) * 0.2;
					have = available_bank_credits;
					if (have < offer) {
						if (!(offer < 64000.0f)) {
							offer = 64000.0f;
						}
						available_bank_credits = (have + offer);
						credit_transfer_amount = (int) offer;
						cm_RequestMoveCredits(
							bank->entity_id.s32,
							0xffffffff,
							gm_ActiveTownIndex,
							credit_transfer_amount
						);
					}
				}
			}
			cached_offer_cursor = (int*) (((int) bank) + 0x71);
			output_offer_cursor = outOffers;
			for (cache_index_or_interest_or_copy_count = 0; cache_index_or_interest_or_copy_count < 3;
				 cache_index_or_interest_or_copy_count++, cached_offer_cursor += 3, output_offer_cursor += 3) {
				cached_principal = *cached_offer_cursor;
				if (cached_principal > 0) {
					if (cached_principal < available_bank_credits) {
						*(LOAN_OFFER*) output_offer_cursor = *(LOAN_OFFER*) cached_offer_cursor;
						flag = -1;
					}
					else {
						flag = -1;
						*output_offer_cursor = -1;
					}
				}
				else if (cached_principal == -1) {
					flag = -1;
					*output_offer_cursor = -1;
				}
				else {
					*output_offer_cursor = -1;
				}
			}
			if (flag == -1) {
				return 3;
			}
		}
		if (he_GetActiveKrediteByLender(bank->slot_index.u16, 0, 0xffff, active_loan_actions) < 9) {
			memset(outOffers, 0, maxOffers * 12);
			total = gm_CalcPersonWealth(*borrower);
			memset(privilege_context, 0, 0x220);
			ratio = 0.3f;
			privilege_context[0] = 1;
			if (gm_CheckPrivilege(0xf, borrower, privilege_context) & 2) {
				ratio = 0.6f;
			}
			else if (gm_CheckPrivilege(0xb, borrower, privilege_context) & 2) {
				/* Preserve the native 0x3ee66667 coefficient. */
				ratio = 0.45000002f;
			}
			ratio = (float) total * ratio;
			cap = (double) available_bank_credits * dbl_0_5;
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
				bank_slot_or_term_days = gm_RandomMod(6) + 2;
				cap = bank->f_65.s32 * dbl_0_7;
				cache_index_or_interest_or_copy_count =
					(cap + (bank->f_65.s32 * dbl_1_5 - cap) * ((float) bank_slot_or_term_days * 0.16666667f));
				lender_entity_kind = *((unsigned int) bank->slot_index.u16 * 0x21c + g_7f4ca2);
				if (lender_entity_kind != 6 && lender_entity_kind != 7 &&
					((char) borrower[1] == 6 || (char) borrower[1] == 7)) {
					cache_index_or_interest_or_copy_count =
						(cache_index_or_interest_or_copy_count -
						 (float) (((double) (gm_CalcEntityFavor(*borrower, bank->slot_index.u16, 1) - flt_50_0) *
								   dbl_0_01) *
								  flt_5_0));
				}
				((LOAN_OFFER*) outOffers)[loopIndex].interest_rate_percent = cache_index_or_interest_or_copy_count;
				((LOAN_OFFER*) outOffers)[loopIndex].principal_amount = price;
				((LOAN_OFFER*) outOffers)[loopIndex].term_days = bank_slot_or_term_days;
			}
			if ((char) borrower[1] == 6) {
				LOAN_OFFER* src;
				LOAN_OFFER* dst;
				cache_index_or_interest_or_copy_count = 3;
				src = (LOAN_OFFER*) outOffers;
				dst = (LOAN_OFFER*) (((int) bank) + 0x71);
				do {
					*dst++ = *src++;
				} while (--cache_index_or_interest_or_copy_count);
			}
			return 3;
		}
	}
	return 0;
}
