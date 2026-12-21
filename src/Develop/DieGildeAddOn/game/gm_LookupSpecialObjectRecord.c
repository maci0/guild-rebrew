#include "offer.h"

/* ADDRESS: GOLD 0x005ba7b0 */
/* ADDRESS: GOLDTL 0x005c6220 */
/* ADDRESS: GOLDDETL 0x005a84a0 */
/* ADDRESS: GOLDDE 0x005ba660 */
char* gm_LookupSpecialObjectRecord(int key, int* out)
{
	int n;
	int v;

	v = gm_SpecialObjectOffers[0].id;
	n = 0;
	while (v != 0) {
		if (v == key) {
			if (out != 0) {
				*out = n;
			}
			return (char*) &gm_SpecialObjectOffers[n];
		}
		n++;
		v = gm_SpecialObjectOffers[n].id;
	}
	return 0;
}
