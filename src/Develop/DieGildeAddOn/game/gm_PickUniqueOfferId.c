#include "offer.h"

unsigned short gm_RandomMod(unsigned short);

/* ADDRESS: GOLDTL 0x005b5660 */
/* ADDRESS: GOLDDETL 0x00597e60 */
/* ADDRESS: GOLDDE 0x005a9e90 */
unsigned short gm_PickUniqueOfferId(int count, unsigned short* ids)
{
	int offer_index;
	int i;
	int duplicate;
	int remaining;
	Offer* offer;

	offer_index = gm_RandomMod(gm_SpecialObjectOfferCount);
	remaining = gm_SpecialObjectOfferCount;
	while (remaining) {
		offer = &gm_SpecialObjectOffers[offer_index];
		duplicate = 0;
		for (i = 0; i < count; i++) {
			if (ids[i] == offer->id) {
				duplicate = 1;
				break;
			}
		}
		if (!duplicate) {
			return offer->id;
		}
		/* Reload the stack counter before signed division. */
		remaining = *(volatile int*) &remaining - 1;
		offer_index = (offer_index + 1) % gm_SpecialObjectOfferCount;
	}
	return 0;
}
