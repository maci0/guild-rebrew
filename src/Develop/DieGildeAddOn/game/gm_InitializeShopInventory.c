/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#pragma pack(push, 1)
/* SIZE 0x69 */
typedef struct {
	char pad0[0x5d];
	int home;
	char pad61[4];
	int variant;
} Estate;

/* SIZE 0x6 */
typedef struct {
	char pad0[2];
	int id;
} Shop;
#pragma pack(pop)

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x2ac];
	unsigned short buy[16];
	unsigned short sell[16];
	char pad2ec[8];
} Variant;

/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */

Estate* gm_StartFilteredEntitySearch(int, int, int);
Shop* gm_QueryEntities(int, int, int, int, int);

void cm_AppendPacketFieldDelta(int, int, int, int*);
void cm_RequestChangeAttribute(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
Estate* gm_AddObjekt(void);
Estate* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDDETL 0x004fd4b0 */
/* ADDRESS: GOLDDE 0x0050f340 */
void gm_InitializeShopInventory(void)
{
	Estate* s;
	int count;
	int kind;
	Shop* w;
	unsigned short* p;
	int i;

	s = gm_StartFilteredEntitySearch(1, 0, 0x47);
	if (s == 0) {
		return;
	}
	do {
		kind = s->variant;
		w = gm_QueryEntities(s->home, 2, 0, 0x1db, 6);
		if (w != 0) {
			count = 0;
			for (i = 0; i < 16; i++) {
				if (((Variant*) gm_TownTable)[kind].buy[i] != 0) {
					count++;
				}
			}
			cm_BeginPacketFieldDelta((char*) w, w->id);
			cm_AppendPacketFieldDelta(1, 1, (char*) w - cm_PacketDeltaBase + 0x1c, &count);
			count = 4;
			cm_AppendPacketFieldDelta(4, 1, (char*) w - cm_PacketDeltaBase + 0xe, &count);
			cm_RequestChangeAttribute();
			p = ((Variant*) gm_TownTable)[kind].buy;
			for (i = 16; i != 0; i--) {
				if (*p != 0) {
					cm_SendSellObjekt(w->id, -1, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
					cm_SendSellObjekt(-1, w->id, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
				}
				p++;
			}
		}
		w = gm_QueryEntities(s->home, 2, 0, 0x1dc, 6);
		if (w != 0) {
			count = 0;
			for (i = 0; i < 16; i++) {
				if (((Variant*) gm_TownTable)[kind].sell[i] != 0) {
					count++;
				}
			}
			cm_BeginPacketFieldDelta((char*) w, w->id);
			cm_AppendPacketFieldDelta(1, 1, (char*) w - cm_PacketDeltaBase + 0x1c, &count);
			count = 4;
			cm_AppendPacketFieldDelta(4, 1, (char*) w - cm_PacketDeltaBase + 0xe, &count);
			cm_RequestChangeAttribute();
			p = ((Variant*) gm_TownTable)[kind].sell;
			for (i = 16; i != 0; i--) {
				if (*p != 0) {
					cm_SendSellObjekt(w->id, -1, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
					cm_SendSellObjekt(-1, w->id, *p, 1, (*(char*) &gm_ActiveTownIndex), 0);
				}
				p++;
			}
		}
		s = gm_FindNextFilteredEntity();
	} while (s != 0);
}
