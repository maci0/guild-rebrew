#include "Develop/DieGildeAddOn/game/game_data.h"
/* for slots: if([p]!=0xffff) ai_UpdateEntityDrives(p). */

#include "Develop/DieGildeAddOn/game/spiel.h"
extern unsigned char g_slot_table[];

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047da70 */
/* ADDRESS: GOLDDE 0x0047da80 */
void ai_UpdateAllEntityDrives(void)
{
	int p;
	for (p = (int) g_slot_table; p < ((int) g_slot_table + 0x65400); p += 0x21c) {
		if (*(unsigned short*) p != 0xffff) {
			ai_UpdateEntityDrives(p);
		}
	}
}
#else
/* ADDRESS: GOLDTL 0x0047cf30 */
/* ADDRESS: GOLDDETL 0x0046bef0 */
void ai_UpdateAllEntityDrives(void)
{
	int p;
	for (p = (int) &gm_EntitySlotTable; p < ((int) &gm_EntitySlotTable + 0x65400); p += 0x21c) {
		if (*(unsigned short*) p != 0xffff) {
			ai_UpdateEntityDrives(p);
		}
	}
}
#endif
