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
