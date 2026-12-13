#include "offer.h"

unsigned short gm_RandomMod(unsigned short);

/* ADDRESS: GOLDTL 0x005b5660 */
/* ADDRESS: GOLDDE 0x00597e60 */
unsigned short gm_PickUniqueOfferId(int count, unsigned short* ids)
{
	char _pad_7[4];
	register int _dummy_reg_1 = 0;
	int _dummy_83;
	unsigned int idx;
	int i;
	int tries;
	Offer* o;

	idx = gm_RandomMod(gm_SpecialObjectOfferCount);
	for (tries = (int) gm_SpecialObjectOfferCount; tries; tries--) {
		o = &gm_SpecialObjectOffers[idx];
		for (i = 0; i < count; i++) {
			if (*(ids + i) == (*o).id) {
				break;
			}
		}
		if (i >= count) {
			return (*o).id;
		}
		(idx) = (17 + idx) % gm_SpecialObjectOfferCount;
	}
	goto ret_false;
ret_false:
	return 0;
}
