/* SIZE 0xe */

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

unsigned char* he_StartHandlungSearch(int, int, int);
unsigned char* he_fn_Handlung(void);
void cm_SendSetHE(int, unsigned char*);

/* ADDRESS: GOLDDETL 0x004d95e0 */
/* ADDRESS: GOLDDE 0x004eb410 */
void he_CancelErforschenActions(char* object)
{
	unsigned char* p;

	for (p = he_StartHandlungSearch(1, 3, *(int*) (object + 1)); p != 0; p = he_fn_Handlung()) {
		if (*p >= 0x95 && *p <= 0x97) {
			*(pos14_7f4c00*) (p + 0x52) = (*&gm_GameTime);
			cm_SendSetHE(-2, p);
		}
	}
}
