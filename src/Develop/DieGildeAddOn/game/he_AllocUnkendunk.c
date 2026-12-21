/* clang-format off */
#include "Develop/DieGildeAddOn/game/special_object_offer.h"
/* clang-format on */
void he_FreeAction(char*);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupSpecialObject(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x0053e4e0 */
/* ADDRESS: GOLDDE 0x0054fe80 */
void he_AllocUnkendunk(char* o)
{
	char* t;

	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	t = gm_LookupSpecialObject(0x178);
	if (t != 0 && ((SPECIAL_OBJECT_OFFER*) t)->f_4 != 0) {
		*(pos14_7f4c00*) (o + 0xb0) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (o + 0xb0), 0, ((SPECIAL_OBJECT_OFFER*) t)->f_4, 0);
		return;
	}
	he_FreeAction(o);
}
