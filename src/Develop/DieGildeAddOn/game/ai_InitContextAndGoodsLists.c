/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

extern int ai_NextTurnEntityIndex;
extern GAME_TIMESTAMP ai_LastTurnTimestamp;
extern int ai_TurnCarryAccumulator;
extern int g_100e774;
extern int g_100e730;
extern int g_100e764;
extern int ai_WeaponGoodsIds[];
extern int g_100e768;
extern int g_100e76c;
extern int g_100e770;
extern int ai_ArmorGoodsIds[];
extern int g_100e724;
extern int g_100e728;
extern int g_100e72c;

void sim_SetSyncParams(void* target, int type_id, int field_6, int field_10);
int am_InitMethods(void);

/* ADDRESS: GOLDTL 0x0047ce90 */
/* ADDRESS: GOLDDETL 0x0046be50 */
int ai_InitContextAndGoodsLists(void)
{
	ai_NextTurnEntityIndex = 0;
	ai_LastTurnTimestamp.unit_0 = 0;
	sim_SetSyncParams(&ai_LastTurnTimestamp, 6, 0, 0);
	ai_TurnCarryAccumulator = 0;
	if (!am_InitMethods()) {
		return 0;
	}
	g_100e774 = 0;
	g_100e730 = 0;
	g_100e764 = 0x154;
	ai_WeaponGoodsIds[0] = 0x156;
	g_100e768 = 0x158;
	g_100e76c = 0x172;
	g_100e770 = 0x16e;
	ai_ArmorGoodsIds[0] = 0x174;
	g_100e724 = 0x176;
	g_100e728 = 0x15e;
	g_100e72c = 0x160;
	return 1;
}
