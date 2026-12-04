#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

void __cdecl gm_AddTime(void* clock, int arg2, int arg3, int arg4);
int __cdecl gm_RandomMod(int range);
int __cdecl cm_SendSetHE(char a1, unsigned char* e);

/* ADDRESS: GOLD 0x00541cc0 */
/* ADDRESS: GOLDTL 0x00549b90 */
/* ADDRESS: GOLDDE 0x00530070 */
void __cdecl he_StartElectionCampaign(char* p)
{
	if (((HE_ACTION_RECORD*) p)->flags.u8 & 4) {
		return;
	}
	*(pos14_7f4c00*) (p + 0x52) = gm_GameTime;
	gm_AddTime(p + 0x52, 1, 0, 0);
	*(pos14_7f4c00*) (p + 0xb0) = gm_GameTime;
	gm_AddTime(p + 0xb0, 0x18, 0, 0);
	*(int*) (p + 0xb6) = 0;
	((HE_ACTION_RECORD*) p)->f_b4.s16 = (gm_RandomMod(4) + 0x13);
	((HE_ACTION_RECORD*) p)->f_c0 = 1;
	((HE_ACTION_RECORD*) p)->f_84 = cm_SendSetHE(0, (unsigned char*) p);
}
