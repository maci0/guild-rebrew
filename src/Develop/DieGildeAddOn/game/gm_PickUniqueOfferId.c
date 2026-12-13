#include "offer.h"

unsigned short gm_RandomMod(unsigned short);

/* ADDRESS: GOLDTL 0x005b5660 */
/* ADDRESS: GOLDDE 0x00597e60 */
unsigned short gm_PickUniqueOfferId(int count, unsigned short* ids)
{
	int idx;
	int i;
	int tries;
	Offer* o;

	idx = gm_RandomMod(gm_SpecialObjectOfferCount);
	tries = gm_SpecialObjectOfferCount;
	if (tries != 0) {
		while (1) {
			o = &gm_SpecialObjectOffers[idx];
			i = 0;
			if (i >= count) {
				return o->id;
			}
			while (1) {
				if (ids[i] == o->id) {
					break;
				}
				i++;
				if (i >= count) {
					return o->id;
				}
			}
			tries--;
			if (tries == 0) {
				break;
			}
			idx = (idx + 1) % gm_SpecialObjectOfferCount;
		}
	}
	return 0;
}
