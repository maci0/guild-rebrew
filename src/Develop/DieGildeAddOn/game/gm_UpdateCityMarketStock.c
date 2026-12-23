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

extern char* lpObjektePROT;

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

/* ADDRESS: GOLD 0x004fec10 */
/* ADDRESS: GOLDDE 0x004fec10 */
void gm_UpdateMarketStockSlots(int player)
{
	Slot rec;
	MARKET_STOCK_SLOT* p;
	MARKET_STOCK_SLOT* s;
	MARKET_STOCK_SLOT* q;
	OBJECT_INSTANCE* ent;
	char* ent2;
	char* o;
	unsigned char* e;
	unsigned short* item;
	unsigned short* item2;
	int* ip;
	int v;
	int n;
	int i;
	int codes[8] = {0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x2db, 0};

	gm_MarketEntity = (char*) gm_StartFilteredEntitySearch(1, 5, 10);
	if (gm_MarketEntity == 0) {
		return;
	}
	s = p = (MARKET_STOCK_SLOT*) (gm_MarketStockTable + player * 0x2a90);
	i = gm_ActiveTownIndex;
	if (player == i) {
		p = s;
		for (n = 0x55; n != 0; n--) {
			p->active = 0;
			p = (MARKET_STOCK_SLOT*) ((char*) p + 0x80);
		}
		e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6);
		while (e != 0) {
			if ((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category != 0x0a) {
				ent = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (e + 0x5d), 1, 0, 0xff);
				i = 0;
				if (ent != 0) {
					p = s;
					while (1) {
						if (i >= 0x55) {
							break;
						}
						if (p->objekt_id != 0 && gm_QueryEntities(ent->children, 1, 0, p->objekt_id) != 0) {
							p->active = 1;
							o = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[p->objekt_id];
							item = (unsigned short*) (o + 0x2e);
							for (q = s, n = 0x55; n != 0; n--) {
								for (v = 4, item2 = item; v != 0; v--) {
									if (q->objekt_id == *item2) {
										q->active = 1;
									}
									item2++;
								}
								q = (MARKET_STOCK_SLOT*) ((char*) q + 0x80);
							}
						}
						i++;
						p = (MARKET_STOCK_SLOT*) ((char*) p + 0x80);
					}
				}
			}
			e = gm_FindNextFilteredEntity();
		}
		p = s;
		n = 0x55;
		do {
			rec = *(Slot*) s;
			ent = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, p->target_id);
			if (ent != 0) {
				ent2 = gm_QueryEntities(ent->children, 1, 0, 0xff);
				if (ent2 == 0) {
					v = cm_SendSellObjekt(ent->entity_id.s32, -1, 0xff, 1, gm_ActiveTownIndex, 0);
					while (cm_GetCommandStatus(v) == 0) {
						cm_StepCommandQueue();
					}
					ent2 = cm_GetCommandResult(v);
				}
				if (p->active != 0) {
					if (gm_QueryEntities(*(int*) (ent2 + 0x14), 1, 0, p->objekt_id) == 0) {
						v = cm_SendSellObjekt(*(int*) (ent2 + 2), -1, p->objekt_id, 1, gm_ActiveTownIndex, 0);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
					}
				}
				else {
					o = gm_QueryEntities(*(int*) (ent2 + 0x14), 1, 0, p->objekt_id);
					if (o != 0) {
						v = cm_SendSellObjekt(
							-1,
							*(int*) (ent2 + 2),
							p->objekt_id,
							((OBJECT_INSTANCE*) o)->quantity,
							gm_ActiveTownIndex,
							0
						);
						while (cm_GetCommandStatus(v) == 0) {
							cm_StepCommandQueue();
						}
					}
				}
				cm_SendUpdateSlot80((char*) &rec, player);
			}
			s = (MARKET_STOCK_SLOT*) ((char*) s + 0x80);
			p = (MARKET_STOCK_SLOT*) ((char*) p + 0x80);
		} while (--n != 0);
		ip = codes;
		for (v = *ip; v != 0; v = *++ip) {
			i = 0;
			ent = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, v);
			if (ent != 0) {
				ent2 = gm_QueryEntities(ent->children, 1, 0, 0xff);
				if (ent2 != 0) {
					o = gm_QueryEntities(*(int*) (ent2 + 0x14), 1, 5);
					while (o != 0) {
						i++;
						o = gm_NextEntityQueryMatch();
					}
					o = gm_QueryEntities(ent->children, 1, 4, 0x11);
					if (o != 0 && (int) ((OBJECT_INSTANCE*) o)->f_1c.u8[0] < i) {
						i -= ((OBJECT_INSTANCE*) o)->f_1c.u8[0];
						cm_BeginPacketFieldDelta(o, ((OBJECT_INSTANCE*) o)->entity_id.s32);
						cm_AppendPacketFieldValue(1, 1, o - cm_PacketDeltaBase + 0x1c, &i);
						cm_RequestChangeAttribute();
					}
				}
			}
		}
	}
	else {
		e = gm_FindKind47ByOwner(player);
		if (e == 0) {
			return;
		}
		ent = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (e + 0x5d), 2, 0, 0x1db, 6);
		if (ent == 0) {
			return;
		}
		ent2 = gm_QueryEntities(*(int*) (e + 0x5d), 2, 0, 0x1dc, 6);
		if (ent2 == 0) {
			return;
		}
		cm_BeginCommandSync();
		p = s;
		n = 0x55;
		do {
			rec = *(Slot*) p;
			if (rec.id != 0) {
				if (gm_QueryEntities(ent->children, 1, 0, rec.id) == 0 &&
					gm_QueryEntities(*(int*) (ent2 + 0x14), 1, 0, rec.id) == 0) {
					rec.active = 0;
				}
				else {
					if (rec.value == 0) {
						rec.value = gm_RandomMod(0xff);
						rec.active = rec.value <= 0x80;
					}
					else {
						rec.value += (unsigned char) gm_RandomMod(8) + 0x18;
						rec.active = rec.value <= 0x80;
					}
				}
				cm_SendUpdateSlot80((char*) &rec, player);
			}
			p = (MARKET_STOCK_SLOT*) ((char*) p + 0x80);
		} while (--n != 0);
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_StepCommandQueue();
		}
	}
}
