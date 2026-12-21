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

#if defined(REBREW_GOLD)
extern char g_7f4ca2[];
#define LENDER_KINDS g_7f4ca2
#else
#include "Develop/DieGildeAddOn/game/client_data.h"
#define LENDER_KINDS ((char*) gm_SlotTableKindView)
#endif

/* ADDRESS: GOLDTL 0x0050d6d0 */
/* ADDRESS: GOLDDETL 0x004f8420 */
/* ADDRESS: GOLDDE 0x0050a250 */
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
	int bank_slot;
	int term_days;
	unsigned int credit_transfer_amount;
	int* output_offer_cursor;
	unsigned int offer_index;
	int* cached_offers;
	int available_bank_credits;
	int borrower_wealth;
	int principal;
	int found_cached_offers;
	int cache_index;
	int interest_rate_percent;
	int offers_to_copy;
	char lender_entity_kind;
	double interest_floor;
	double balance_limit;
	float credit_top_up;
	float wealth_limit;
	float bank_balance;
	float principal_limit_float;
	int discount_percent_delta;
	int principal_limit;

	found_cached_offers = 0;
	if (borrower && bank && bank->slot_index.u16 != 0xffff && maxOffers) {
		available_bank_credits = gm_QueryEntitySum(bank->object_list_head.s32, gm_ActiveTownIndex);
		if ((char) borrower[1] == 6) {
			if (gm_GameTime.a < 6) {
				bank_slot = bank->slot_index.u16;
				lender_entity_kind = *((unsigned int) bank_slot * 0x21c + LENDER_KINDS);
				if (lender_entity_kind != 6 && lender_entity_kind != 7) {
					credit_top_up = gm_CalcPersonWealth(*borrower) * 0.2;
					bank_balance = available_bank_credits;
					if (bank_balance < credit_top_up) {
						if (!(credit_top_up < 64000.0f)) {
							credit_top_up = 64000.0f;
						}
						available_bank_credits = (bank_balance + credit_top_up);
						credit_transfer_amount = (int) credit_top_up;
						cm_RequestMoveCredits(
							bank->entity_id.s32,
							0xffffffff,
							gm_ActiveTownIndex,
							credit_transfer_amount
						);
					}
				}
			}
			cached_offers = (int*) (((int) bank) + 0x71);
			output_offer_cursor = outOffers;
			for (cache_index = 0; cache_index < 3; cache_index++, output_offer_cursor += 3) {
				cached_principal = *(cached_offers + 3 * cache_index);
				if (cached_principal > 0) {
					if (cached_principal < available_bank_credits) {
						*(LOAN_OFFER*) output_offer_cursor = *(LOAN_OFFER*) (cached_offers + 3 * cache_index);
						found_cached_offers = -1;
					}
					else {
						found_cached_offers = -1;
						*output_offer_cursor = -1;
					}
				}
				else if (cached_principal == -1) {
					found_cached_offers = -1;
					*output_offer_cursor = -1;
				}
				else {
					*output_offer_cursor = -1;
				}
			}
			if (found_cached_offers == -1) {
				return 3;
			}
		}
		if (he_GetActiveKrediteByLender(bank->slot_index.u16, 0, 0xffff, active_loan_actions) < 9) {
			memset(outOffers, 0, maxOffers * 12);
			borrower_wealth = gm_CalcPersonWealth(*borrower);
			memset(privilege_context, 0, 0x220);
			wealth_limit = 0.3f;
			privilege_context[0] = 1;
			if (gm_CheckPrivilege(0xf, borrower, privilege_context) & 2) {
				wealth_limit = 0.6f;
			}
			else if (gm_CheckPrivilege(0xb, borrower, privilege_context) & 2) {
				/* Preserve the native 0x3ee66667 coefficient. */
				wealth_limit = 0.45000002f;
			}
			wealth_limit = (float) borrower_wealth * wealth_limit;
			balance_limit = (double) available_bank_credits * dbl_0_5;
			principal_limit = (wealth_limit < balance_limit ? wealth_limit : balance_limit);

			for (offer_index = 0; offer_index < maxOffers; offer_index++) {
				principal_limit_float = (float) principal_limit;
				discount_percent_delta = -gm_RandomMod(0x1e);
				principal = (((double) discount_percent_delta * dbl_0_01 + 1.0) * principal_limit_float);
				if (offer_index == 0) {
					principal = ((double) principal * 0.25);
				}
				else if (offer_index == 1) {
					principal = ((double) principal * dbl_0_5);
				}
				term_days = gm_RandomMod(6) + 2;
				interest_floor = bank->f_65.s32 * dbl_0_7;
				interest_rate_percent =
					(interest_floor + (bank->f_65.s32 * dbl_1_5 - interest_floor) * ((float) term_days * 0.16666667f));
				lender_entity_kind = *((unsigned int) bank->slot_index.u16 * 0x21c + LENDER_KINDS);
				if (lender_entity_kind != 6 && lender_entity_kind != 7 &&
					((char) borrower[1] == 6 || (char) borrower[1] == 7)) {
					interest_rate_percent =
						(interest_rate_percent -
						 (float) (((double) (gm_CalcEntityFavor(*borrower, bank->slot_index.u16, 1) - flt_50_0) *
								   dbl_0_01) *
								  flt_5_0));
				}
				((LOAN_OFFER*) outOffers)[offer_index].interest_rate_percent = interest_rate_percent;
				((LOAN_OFFER*) outOffers)[offer_index].principal_amount = principal;
				((LOAN_OFFER*) outOffers)[offer_index].term_days = term_days;
			}
			if ((char) borrower[1] == 6) {
				LOAN_OFFER* src;
				LOAN_OFFER* dst;
				offers_to_copy = 3;
				src = (LOAN_OFFER*) outOffers;
				dst = (LOAN_OFFER*) (((int) bank) + 0x71);
				do {
					*dst++ = *src++;
				} while (--offers_to_copy);
			}
			return 3;
		}
	}
	return 0;
}

#undef LENDER_KINDS
