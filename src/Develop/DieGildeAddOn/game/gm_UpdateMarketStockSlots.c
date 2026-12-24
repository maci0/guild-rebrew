#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
/* SIZE 0x80 */
typedef struct {
	unsigned short id;
	char pad2[2];
	int active;
	char pad8[0x28 - 8];
	unsigned char value;
	char pad29[0x3c - 0x29];
	unsigned short target;
	char pad3e[0x80 - 0x3e];
} Slot;

unsigned short* gm_StartFilteredEntitySearch(int, ...);
void* gm_FindNextFilteredEntity(void);
void* gm_FindKind47ByOwner(int);
char* gm_QueryEntities(int, int, ...);
void* gm_NextEntityQueryMatch(void);
char* cm_GetCommandResult(int);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
unsigned short gm_RandomMod(unsigned short);
void cm_StepCommandQueue(void);

extern unsigned char gm_ActiveTownIndex;
extern char* gm_MarketEntity;
extern char gm_MarketStockTable[];
extern char* g_entity_type_table;
extern char* cm_PacketDeltaBase;
extern char* g_item_def_table;
extern int cm_GetCommandStatus(int command_handle);
extern void cm_BeginCommandSync(void);
extern void cm_EndCommandSync(void);
extern int cm_AreQueuedCommandsDone(void);
extern void cm_BeginPacketFieldDelta(char* src, int id);
extern void cm_SendUpdateSlot80(char* data, char slot_kind);
/* ADDRESS: GOLDTL 0x005017a0 */
/* ADDRESS: GOLDDETL 0x004ecde0 */
void gm_UpdateMarketStockSlots(int arg)
{
	typedef struct {
		int v[32];
	} B32;

	int init[8];
	char buf[128];
	char* t;
	char* x;
	char* y;
	char* z2;
	char* s;
	int i;
	int k;
	int n;
	int v;
	unsigned char c;

	init[0] = 0x92;
	init[1] = 0x93;
	init[2] = 0x94;
	init[3] = 0x95;
	init[4] = 0x96;
	init[5] = 0x97;
	init[6] = 0x2db;
	init[7] = 0;

	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 10);
	if (gm_MarketEntity == 0) {
		return;
	}

	t = gm_MarketStockTable + arg * 0x2a90;
	if (arg == gm_ActiveTownIndex) {
		for (i = 0; i < 0x55; i++) {
			*(int*) (t + i * 0x80 + 4) = 0;
		}

		x = (char*) gm_StartFilteredEntitySearch(1, 6);
		while (x != 0) {
			if (*(char*) (g_entity_type_table + *(unsigned char*) x * 0x24d) != 10) {
				y = (char*) gm_QueryEntities(*(int*) (x + 0x5d), 1, 0, 0xff);
				for (i = 0; y != 0 && i < 0x55; i++) {
					if (*(unsigned short*) (t + i * 0x80) != 0 &&
						gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) (t + i * 0x80)) != 0) {
						*(int*) (t + i * 0x80 + 4) = 1;
						s = g_item_def_table + *(unsigned short*) (t + i * 0x80) * 0x41;
						for (n = 0; n < 0x55; n++) {
							for (k = 0; k < 4; k++) {
								if (*(unsigned short*) (t + n * 0x80) == *(unsigned short*) (s + 0x2e + k * 2)) {
									*(int*) (t + n * 0x80 + 4) = 1;
								}
							}
						}
					}
				}
			}
			x = (char*) gm_FindNextFilteredEntity();
		}

		for (i = 0; i < 0x55; i++) {
			*(B32*) buf = *(B32*) (gm_MarketStockTable + arg * 0x2a90 + i * 0x80);
			x = (char*)
				gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, *(unsigned short*) (t + i * 0x80 + 0x3c));
			if (x != 0) {
				y = (char*) gm_QueryEntities(*(int*) (x + 0x14), 1, 0, 0xff);
				if (y == 0) {
					v = cm_SendSellObjekt(*(int*) (x + 2), -1, 0xff, 1, gm_ActiveTownIndex, 0);
					while (cm_GetCommandStatus(v) == 0) {
						cm_StepCommandQueue();
					}
					y = (char*) cm_GetCommandResult(v);
				}

				if (*(int*) (t + i * 0x80 + 4) != 0) {
					if (gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) (t + i * 0x80)) == 0) {
						v = cm_SendSellObjekt(
							*(int*) (y + 2),
							-1,
							*(unsigned short*) (t + i * 0x80),
							1,
							gm_ActiveTownIndex,
							0
						);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
					}
				}
				else {
					z2 = (char*) gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) (t + i * 0x80));
					if (z2 != 0) {
						v = cm_SendSellObjekt(
							-1,
							*(int*) (y + 2),
							*(unsigned short*) (t + i * 0x80),
							*(int*) (z2 + 0xe),
							gm_ActiveTownIndex,
							0
						);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
					}
				}

				cm_SendUpdateSlot80(buf, arg);
			}
		}

		for (i = 0; init[i] != 0; i++) {
			int j;

			j = 0;
			x = (char*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, init[i]);
			if (x != 0) {
				y = (char*) gm_QueryEntities(*(int*) (x + 0x14), 1, 0, 0xff);
				if (y != 0) {
					y = (char*) gm_QueryEntities(*(int*) (y + 0x14), 1, 5);
					while (y != 0) {
						j++;
						y = (char*) gm_NextEntityQueryMatch();
					}

					x = (char*) gm_QueryEntities(*(int*) (x + 0x14), 1, 4, 0x11);
					if (x != 0 && *(unsigned char*) (x + 0x1c) < j) {
						j -= *(unsigned char*) (x + 0x1c);
						cm_BeginPacketFieldDelta(x, *(int*) (x + 2));
						cm_AppendPacketFieldValue(1, 1, x - cm_PacketDeltaBase + 0x1c, &j);
						cm_RequestChangeAttribute();
					}
				}
			}
		}
	}
	else {
		x = (char*) gm_FindKind47ByOwner(arg);
		if (x == 0) {
			return;
		}
		y = (char*) gm_QueryEntities(*(int*) (x + 0x5d), 2, 0, 0x1db, 6);
		if (y == 0) {
			return;
		}
		z2 = (char*) gm_QueryEntities(*(int*) (x + 0x5d), 2, 0, 0x1dc, 6);
		if (z2 == 0) {
			return;
		}

		cm_BeginCommandSync();
		for (i = 0; i < 0x55; i++) {
			*(B32*) buf = *(B32*) (gm_MarketStockTable + arg * 0x2a90 + i * 0x80);
			if (*(unsigned short*) buf != 0) {
				s = (char*) gm_QueryEntities(*(int*) (y + 0x14), 1, 0, *(unsigned short*) buf);
				if (s == 0) {
					s = (char*) gm_QueryEntities(*(int*) (z2 + 0x14), 1, 0, *(unsigned short*) buf);
				}
				if (s != 0) {
					if (*(unsigned char*) (buf + 0x28) == 0) {
						c = (unsigned char) gm_RandomMod(0xff);
						*(unsigned char*) (buf + 0x28) = c;
					}
					else {
						*(unsigned char*) (buf + 0x28) += gm_RandomMod(8) + 0x18;
						c = *(unsigned char*) (buf + 0x28);
					}
					*(int*) (buf + 4) = c <= 0x80;
				}
				else {
					*(int*) (buf + 4) = 0;
				}
				cm_SendUpdateSlot80(buf, arg);
			}
		}

		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_StepCommandQueue();
		}
	}
}
