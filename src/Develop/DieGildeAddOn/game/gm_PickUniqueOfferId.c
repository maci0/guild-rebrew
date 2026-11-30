#include "offer.h"

unsigned short __cdecl gm_RandomMod(unsigned short);

/* ADDRESS: GOLDTL 0x005b5660 */
/* ADDRESS: GOLDDE 0x00597e60 */
unsigned short __cdecl gm_PickUniqueOfferId(int count, unsigned short* ids)
{
	int idx;
	int i;
	int tries;
	Offer* o;

	idx = gm_RandomMod(gm_SpecialObjectOfferCount);
	for (tries = gm_SpecialObjectOfferCount; tries != 0; tries--) {
		o = &gm_SpecialObjectOffers[idx];
		i = 0;
		while (i < count && ids[i] != o->id) {
			i++;
		}
		if (i >= count) {
			return (unsigned short) o->id;
		}
		idx = (idx + 1) % gm_SpecialObjectOfferCount;
	}
	return 0;
}
