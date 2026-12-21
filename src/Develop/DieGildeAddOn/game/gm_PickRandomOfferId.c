#include "offer.h"

unsigned short gm_RandomMod(unsigned short);

/* ADDRESS: GOLDDETL 0x00597ee0 */
/* ADDRESS: GOLDDE 0x005a9f10 */
unsigned short gm_PickRandomOfferId(int lo, int hi)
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
