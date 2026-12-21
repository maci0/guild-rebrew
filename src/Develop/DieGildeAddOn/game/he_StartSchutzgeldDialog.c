/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

extern pos14_7f4c00 gm_GameTime;
void gm_AddTime(char*, int, int, int);

/* ADDRESS: GOLDTL 0x005530d0 */
/* ADDRESS: GOLD 0x0054b070 */
/* ADDRESS: GOLDDETL 0x00539480 */
/* ADDRESS: GOLDDE 0x0054ae20 */
void he_StartSchutzgeldDialog(char* obj)
{
	pos14_7f4c00* p;

	p = (pos14_7f4c00*) (obj + 0x52);
	*p = gm_GameTime;
	gm_AddTime((char*) p, 0, 2, 0);
}
