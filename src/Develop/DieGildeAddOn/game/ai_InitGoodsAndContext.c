#include "Develop/DieGildeAddOn/game/game_timestamp.h"
extern GAME_TIMESTAMP ai_LastTurnTimestamp;
extern int g_f89580;
extern int g_f89584;
extern int g_f89594;
extern int g_f8a0f4;
extern int g_f8a0b0;
extern int g_f8a0e4;
extern int g_f8a0e0;
extern int g_f8a0e8;
extern int g_f8a0ec;
extern int g_f8a0f0;
extern int g_f8a0a0;
extern int g_f8a0a4;
extern int g_f8a0a8;
extern int g_f8a0ac;

void sim_SetSyncParams(int target, unsigned char type_id, unsigned int field_6, unsigned int field_10);
int am_InitMethods(void);
/* ADDRESS: GOLD 0x0047d9d0 */
/* ADDRESS: GOLDDE 0x0047d9e0 */
int ai_InitGoodsAndContext(void)
{
	g_f89580 = 0;
	g_f89584 = 0;
	sim_SetSyncParams(((int) &ai_LastTurnTimestamp), 6, 0, 0);
	g_f89594 = 0;
	if (am_InitMethods() == 0) {
		return 0;
	}

	g_f8a0f4 = 0;
	g_f8a0b0 = 0;
	g_f8a0e4 = 0x154;
	g_f8a0e0 = 0x156;
	g_f8a0e8 = 0x158;
	g_f8a0ec = 0x172;
	g_f8a0f0 = 0x16e;
	g_f8a0a0 = 0x174;
	g_f8a0a4 = 0x176;
	g_f8a0a8 = 0x15e;
	g_f8a0ac = 0x160;

	return 1;
}
