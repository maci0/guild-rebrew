/* clang-format off */
#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

BUILDING_RECORD* gm_SearchTable67(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x005643e0 */
/* ADDRESS: GOLDDETL 0x0054a590 */
/* ADDRESS: GOLDDE 0x0055bf50 */
/* ADDRESS: GOLD 0x0055c1a0 */
void he_StartGebaeudeKaufangebot(char* e)
{
	BUILDING_RECORD* p;
	pos14_7f4c00* q;

	p = gm_SearchTable67(*(int*) (e + 0xac));
	q = (pos14_7f4c00*) (e + 0x52);
	*q = gm_GameTime;
	gm_AddTime(q, 0, gm_RandomMod(0xa) + 0xa, 0);
	cm_RequestChangeBits(p->entity_id.s32, 0x5a, 2, 0x200, 0);
}
