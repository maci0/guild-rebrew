#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* gm_DuelistEquippedItems[];
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"

int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);

int cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, unsigned char* src);
void cm_RequestChangeAttribute(void);

/* v is a separate local: c2 homes it in the dead slot of mode, and mode
 * stays a register load (an &mode argument would force byte reloads). */
/* ADDRESS: GOLD 0x004d0cf0 */
/* ADDRESS: GOLDDETL 0x004bf030 */
/* ADDRESS: GOLDDE 0x004d0cf0 */
void gm_EquipDuelist(char* obj, unsigned char mode)
{
	int i;
	unsigned char v;

	if (mode != 0) {
		*(int*) (obj + 0x110) = mode;
	}
	if (mode == 1) {
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x156, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xa8;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x156, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xa8;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
	}
	else if (mode == 2 || mode == 3) {
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x158, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xd2;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x160, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xd2;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
	}
}
