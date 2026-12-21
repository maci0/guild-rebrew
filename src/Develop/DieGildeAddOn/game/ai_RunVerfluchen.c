#if defined(REBREW_GOLD)
/* clang-format off */
#include <string.h>
/* clang-format on */

extern unsigned char g_6f1bc5;
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern short g_770aec;

void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void cm_RequestTransferCurrencyNoKill(int destId, int srcId, char slotKind, int amount);
void cm_SendCopyEntityData(char* packet);
/* ADDRESS: GOLD 0x004ab9f0 */
/* ADDRESS: GOLDDE 0x004ab9f0 */
int ai_RunVerfluchen(char* actor, char* action)
{
	char msg[0xf8];

	cm_RequestChangeBits(*(int*) (actor + 4), 0x1cc, 4, 0x10, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (actor + 4), (*(char*) &g_6f1bc5), -*(int*) (action + 0x10));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x9d;
	*(int*) (msg + 8) = *(int*) (actor + 4);
	*(int*) (msg + 0xc) = -1;
	*(int*) (msg + 0x28) = g_770ae0;
	*(int*) (msg + 0x2c) = g_770ae4;
	*(int*) (msg + 0x30) = g_770ae8;
	*(short*) (msg + 0x34) = g_770aec;
	msg[0x36] = 2;
	*(int*) (msg + 0x58) = *(int*) (action + 0xc);
	*(int*) (msg + 0x5c) = *(int*) (action + 4);
	cm_SendCopyEntityData(msg);
	return 0x45;
}
#else
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif

void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004ab9f0 */
/* ADDRESS: GOLDTL 0x004abb10 */
/* ADDRESS: GOLDDETL 0x00499e50 */
int ai_RunVerfluchen(char* actor, char* action)
{
	char msg[0xf8];

	cm_RequestChangeBits(*(int*) (actor + 4), 0x1cc, 4, 0x10, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (actor + 4), (*(char*) &gm_ActiveTownIndex), -*(int*) (action + 0x10));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x9d;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	msg[0x36] = 2;
	*(int*) (msg + 0x58) = *(int*) (action + 0xc);
	*(int*) (msg + 0x5c) = *(int*) (action + 4);
	cm_SendCopyEntityData(msg);
	return 0x45;
}
#endif
