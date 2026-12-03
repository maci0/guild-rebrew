#include "offer.h"

unsigned short __cdecl gm_RandomMod(unsigned short);

/* ADDRESS: GOLDDE 0x00597ee0 */
unsigned short __cdecl gm_PickRandomOfferId(int lo, int hi)
{
	int r;
	int n;
	int k;
	Offer* o;

	r = gm_RandomMod(gm_SpecialObjectOfferCount);
	n = gm_SpecialObjectOfferCount;
	k = n;
	while (k != 0) {
		o = &gm_SpecialObjectOffers[r];
		if (o->textId >= lo && o->textId <= hi) {
			return o->id;
		}
		k--;
		r = (r + 1) % n;
	}
	return 0;
}
