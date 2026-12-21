#include "offer.h"

/* ADDRESS: GOLDDETL 0x005a8460 */
/* ADDRESS: GOLDDE 0x005ba620 */
char* gm_LookupSpecialObject(int id)
{
	int index;
	int entryId;

	entryId = gm_SpecialObjectOffers[0].id;
	index = 0;
	while (entryId != 0) {
		if (entryId == id) {
			return (char*) &gm_SpecialObjectOffers[index];
		}
		index++;
		entryId = gm_SpecialObjectOffers[index].id;
	}
	return 0;
}
