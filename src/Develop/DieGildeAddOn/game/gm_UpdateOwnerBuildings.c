#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"

#include <string.h>
extern unsigned short* gm_CityEntity;
extern pos14_7f4c00 gm_GameTime;
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

extern void(__stdcall* imp_Sleep)(unsigned int);

void cm_RequestChangeBits(int, int, int, int, int);
void cm_AppendCommandSyncField(int, int, int, void*);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_RequestFreeEntity(int);
void cm_SendSetGebBesitzer(int, int, int);
void cm_SendCopyEntityData(void*);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
void gm_AdjustGebaeudeCondition(char*, int);
unsigned char* gm_FindBuildingOwner(unsigned char*);
unsigned char* ahm_GetWorkshopOwner(unsigned char*);
int gm_AccumulateTyped2(char*);
BUILDING_RECORD* gm_SearchTable67(int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
int gm_CalculateGebaeudeValue(char*, int);
unsigned short gm_RandomMod(int);
void gm_HasGuildHall(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_CollectBuildingObjectSlots(unsigned char* building, void* outArg);
void* sim_StartEntityQueryByType(unsigned char*);
unsigned char* gm_FindBuildingPrimarySlot(unsigned char*);
int init_SpawnBuildingCharacter(int, int, int, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_StepCommandQueue(void);
int gm_CalcBuildingRoundBalance(unsigned char*, int, int*);
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int gm_SumQueryEntryValues(int, char);
int gm_GetEntityRelation(int, int);

/* ADDRESS: GOLDTL 0x005422c0 */
/* ADDRESS: GOLD 0x0053a780 */
/* ADDRESS: GOLDDETL 0x00528b50 */
/* ADDRESS: GOLDDE 0x0053a520 */
void gm_UpdateOwnerBuildings(unsigned int arg)
{
	unsigned char* rec;
	unsigned char* def;
	ENTITY_SLOT* kachel;
	unsigned char* tile2;
	unsigned char* obj;
	unsigned char* q;
	unsigned char* r;
	BUILDING_RECORD* p;
	ENTITY_SLOT* gebaeude_slot;
	int ergebnis[21];
	int buf_vier[4];
	unsigned char msg[0x2e8];
	int anzahl;
	int menge;
	int i;
	int j;
	int wert_a;
	int index;
	int offset;
	int entity_id_2;
	int null_wert;
	int wert_v;
	int flag_b1;
	float faktor;
	char steuer_byte;
	char delta_byte;

	anzahl = 0;
	menge = 0x100;
	rec = lpGebaeudeINST;
	do {
		if (*rec != 0 && *(unsigned short*) (rec + 0x27) == (unsigned short) arg) {
			def = ((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*rec]);
			*(int*) (rec + 0x51) = 0;
			*(int*) (rec + 0x55) = 0;
			*(int*) (rec + 0x4d) = 0;
			wert_v = *(unsigned short*) (rec + 0x5a);
			if ((wert_v & 0x3800) != 0) {
				cm_RequestChangeBits(*(int*) (rec + 1), 0x5a, 2, 0, 0x3800);
				anzahl++;
			}
			if (*def != 4 && *def != 0x10 && *def != 0x13) {
				if (*def == 5) {
					null_wert = 0;
					cm_BeginPacketFieldDelta((char*) rec, *(int*) (rec + 1));
					for (i = 0; i < 3; i++) {
						cm_AppendCommandSyncField(
							4,
							1,
							((i * 3) << 2) - (int) cm_PacketDeltaBase + (int) rec + 0x71,
							&null_wert
						);
					}
					cm_SendSetAttribute();
					anzahl++;
					offset = (arg & 0xffff);
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_state != 6 &&
						((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_state != 7) {
						if (gm_AccumulateTyped2((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[offset]) < 160000) {
							anzahl++;
							cm_RequestMoveCredits(
								*&((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_id,
								-1,
								gm_ActiveTownIndex,
								def[0x247] * 16000
							);
						}
					}
				}
				else if (*def == 0xd || *def == 0xc || *def == 0xb) {
					if (gm_CityEntity[0] == *(unsigned short*) (rec + 0x27)) {
						obj = gm_FindBuildingOwner(rec);
						if (obj == 0) {
							anzahl++;
							cm_RequestAssignWorker(
								(int) rec,
								1,
								0,
								((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*rec])[0x223]
							);
						}
						else if ((obj[0x1b4] & 1) == 0) {
							buf_vier[0] = *(int*) (obj + 0x1b4);
							((unsigned char*) buf_vier)[0] |= 1;
							buf_vier[1] = *(int*) (obj + 0x1b8);
							buf_vier[2] = *(int*) (obj + 0x1bc);
							buf_vier[3] = *(int*) (obj + 0x1c0);
							cm_BeginPacketFieldDelta((char*) obj, *(int*) (obj + 4));
							cm_AppendPacketFieldDelta(4, 1, (int) obj - (int) cm_PacketDeltaBase + 0x1b4, buf_vier);
							cm_RequestChangeAttribute();
						}
					}
				}
				else if (*def == 0x1d) {
					gv_UpdateGraveyardPlots((char*) rec);
				}
			}
			else {
				obj = (unsigned char*) gm_QueryEntities(*(int*) (rec + 0x5d), 1, 0, 0xca);
				while (obj != 0) {
					anzahl++;
					if (obj[0x37] <= 5) {
						cm_SendRemoveLinkedObject(*(int*) (rec + 1), -1, *(int*) (obj + 2));
					}
					else {
						r = (unsigned char*) gm_SearchTable67(*(int*) (obj + 0x2a));
						if (r != 0) {
							steuer_byte = (obj[0x37] - gm_GetBuildingProtLevel(r) * 2);
							steuer_byte = steuer_byte < 0 ? 0 : steuer_byte;
							cm_BeginPacketFieldDelta((char*) obj, *(int*) (obj + 2));
							cm_AppendPacketFieldDelta(1, 1, (int) obj - (int) cm_PacketDeltaBase + 0x37, &steuer_byte);
							cm_RequestChangeAttribute();
						}
						else {
							cm_RequestFreeEntity(*(int*) (obj + 2));
						}
					}
					obj = (unsigned char*) gm_NextEntityQueryMatch();
				}
			}
			if (*(unsigned short*) (rec + 0x25) == gm_CityEntity[0] && (rec[0x5a] & 3) == 0 && *def != 1 && *def != 3 &&
				*def != 6 && *def != 0xa && *def != 0xb && *def != 0xc && *def != 0xd && *def != 0xf && *def != 0x1c &&
				*def != 0x1b && *def != 0x1a && *def != 0x19 && *def != 0x18 && *def != 0x17) {
				(msg + 0xf8)[4] = 0x1b;
				*(int*) ((msg + 0xf8) + 8) = *(int*) (gm_CityEntity + 2);
				*(int*) ((msg + 0xf8) + 0xc) = -1;
				(msg + 0xf8)[0x36] = 2;
				*(int*) ((msg + 0xf8) + 0x58) = *(int*) (rec + 1);
				*(int*) ((msg + 0xf8) + 0x5c) = gm_CalculateGebaeudeValue((char*) rec, *(signed char*) (rec + 0x5c));
				cm_SendCopyEntityData((msg + 0xf8));
			}
			offset = (arg & 0xffff);
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_state == 0xd ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_state == 0 ||
				*&((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_id == -1) {
				cm_SendSetGebBesitzer(*(int*) (rec + 1), *(int*) (gm_CityEntity + 2), *(int*) (gm_CityEntity + 2));
				anzahl++;
				if (*def != 0xd && *def != 0xc && *def != 0xb) {
					msg[4] = 0x1b;
					((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 2);
					((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
					msg[0x36] = 2;
					*(int*) (msg + 0x58) = *(int*) (rec + 1);
					*(int*) (msg + 0x5c) = gm_CalculateGebaeudeValue((char*) rec, *(signed char*) (rec + 0x5c));
					cm_SendCopyEntityData(msg);
					anzahl++;
					for (gebaeude_slot = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[0].entity_id;
						 (unsigned char*) gebaeude_slot <
						 (unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[768].entity_id;
						 gebaeude_slot = (ENTITY_SLOT*) ((unsigned char*) gebaeude_slot + sizeof(ENTITY_SLOT))) {
						if (*(void**) ((unsigned char*) gebaeude_slot + 0x168) == rec) {
							memset(msg, 0, 0xf8);
							msg[4] = 0x31;
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (rec + 1);
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 2);
							*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
							msg[0x36] = 1;
							*(int*) (msg + 0x58) = *(int*) gebaeude_slot;
							cm_SendCopyEntityData(msg);
							anzahl++;
						}
					}
				}
			}
			if (gm_RandomMod(100) > 0x1e && *def != 0xd && *def != 0xc && *def != 0xb && *def != 0x10 &&
				(rec[0x5a] & 1) == 0 && *def != 0xa) {
				wert_v = (gm_RandomMod(3) & 0xffff) + 2;
				gm_AdjustGebaeudeCondition((char*) rec, -wert_v);
				anzahl++;
			}
		}
		rec += 0xa9;
		menge--;
	} while (menge != 0);

	index = arg & 0xffff;
	offset = index;
	wert_v = gm_GetItemGuild(*&((ENTITY_RECORD*) gm_EntitySlotTable)[offset].stat_category);
	if (wert_v >= 2 && wert_v <= 5) {
		gm_HasGuildHall(wert_v);
	}
	p = gm_StartFilteredEntitySearch(1, 6);
	while (p != 0) {
		if (p->slot_index.u16 == (unsigned short) arg) {
			kachel = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]);
			if (*(((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->type.u8])) == 0x1e) {
				r = ahm_GetWorkshopOwner((unsigned char*) p);
				if (r != 0) {
					wert_v = ahm_CalcWorkshopOutputScore((char*) p);
					cm_RequestTransferCurrencyNoKill(
						*(int*) (r + 4),
						kachel->entity_id.s32,
						gm_ActiveTownIndex,
						wert_v
					);
					anzahl++;
				}
			}
			else {
				if (gm_CollectBuildingObjectSlots((char*) p, (int*) msg)) {
					for (wert_a = 0; wert_a < 2; wert_a++) {
						for (j = 0; j < 12; j++) {
							faktor =
								gm_GetTypeWageBase((unsigned char*) kachel, (unsigned char) p->type.u8, -1, wert_a);
							wert_v = (((double) p->wage_percent * 0.01) * faktor);
							entity_id_2 = ((int*) msg)[1 + wert_a * 12 + j];
							if (entity_id_2 == 0xffff) {
								continue;
							}
							delta_byte = 0;
							tile2 = ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_2]);
							r = (unsigned char*) ((ENTITY_SLOT*) tile2)->character_instance.s32;
							if (r == 0) {
								if (((ENTITY_SLOT*) tile2)->current_building.s32 != 0) {
									q = sim_StartEntityQueryByType(((ENTITY_SLOT*) tile2)->current_building.up);
									if (q != 0 && *(int*) (q + 2) != -1) {
										anzahl++;
										init_SpawnBuildingCharacter(
											((ENTITY_SLOT*) tile2)->entity_id.s32,
											*(int*) (((ENTITY_SLOT*) tile2)->current_building.s32 + 1),
											*(int*) (q + 2),
											0,
											0
										);
									}
								}
								else {
									q = gm_FindBuildingPrimarySlot((unsigned char*) p);
									if (q != 0 && *(int*) (q + 2) != -1) {
										anzahl++;
										init_SpawnBuildingCharacter(
											((ENTITY_SLOT*) tile2)->entity_id.s32,
											p->entity_id.s32,
											*(int*) (q + 2),
											0,
											0
										);
									}
								}
							}
							else {
								r[0x8c] &= 0xfb;
							}
							if (tile2[2] != 0x14) {
								cm_RequestTransferCurrencyNoKill(
									((ENTITY_SLOT*) tile2)->entity_id.s32,
									kachel->entity_id.s32,
									gm_ActiveTownIndex,
									wert_v
								);
							}
							anzahl++;
							if (p->wage_percent < 100 &&
								gm_GetEntityRelation(index, ((ENTITY_SLOT*) tile2)->entity_index.u16) > -120) {
								flag_b1 = (100 - p->wage_percent) / 3;
								if (flag_b1 < 1) {
									flag_b1 = 1;
								}
								delta_byte = -flag_b1;
							}
							else if (
								p->wage_percent > 100 &&
								gm_GetEntityRelation(index, ((ENTITY_SLOT*) tile2)->entity_index.u16) < 100
							) {
								flag_b1 = (p->wage_percent - 100) / 3;
								delta_byte = flag_b1 < 1 ? 1 : flag_b1;
							}
							if (p->work_intensity_level < 100 &&
								gm_GetEntityRelation(index, ((ENTITY_SLOT*) tile2)->entity_index.u16) > -120) {
								flag_b1 = (p->work_intensity_level - 100) / 5;
								if (flag_b1 < 1) {
									flag_b1 = 1;
								}
								delta_byte = (delta_byte + flag_b1);
							}
							else if (
								p->work_intensity_level > 100 &&
								gm_GetEntityRelation(index, ((ENTITY_SLOT*) tile2)->entity_index.u16) < 100
							) {
								flag_b1 = (100 - p->work_intensity_level) / 5;
								if (flag_b1 < 1) {
									flag_b1 = 1;
								}
								delta_byte = (delta_byte - flag_b1);
							}
							if (delta_byte != 0) {
								anzahl++;
								cm_RequestCopyEntityData(
									kachel->entity_id.s32,
									((ENTITY_SLOT*) tile2)->entity_id.s32,
									delta_byte,
									0
								);
							}
							cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
							cm_AppendPacketFieldDelta(4, 1, 0x19c, &wert_v);
							cm_RequestChangeAttribute();
							anzahl++;
							flag_b1 =
								gm_GetEntityRelation(index, ((ENTITY_SLOT*) tile2)->entity_index.u16) + delta_byte;
							if (flag_b1 < -26) {
								if (-((gm_RandomMod(0x4a) & 0xffff)) < flag_b1) {
									if (gm_RandomMod(100) > 0x32) {
										memset((msg + 0x1f0), 0, 0xf8);
										*(int*) ((msg + 0x1f0) + 0xc) = p->entity_id.s32;
										*(int*) ((msg + 0x1f0) + 8) =
											*&((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_id;
										*(pos14_7f4c00*) ((msg + 0x1f0) + 0x28) = gm_GameTime;
										(msg + 0x1f0)[4] = 0x33;
										(msg + 0x1f0)[0x36] = 1;
										*(int*) ((msg + 0x1f0) + 0x58) = ((ENTITY_SLOT*) tile2)->entity_id.s32;
										gm_AddTime(
											(pos14_7f4c00*) ((msg + 0x1f0) + 0x28),
											(gm_RandomMod(6) & 0xffff) + 4,
											0,
											0
										);
										cm_SendCopyEntityData((msg + 0x1f0));
										anzahl++;
									}
									else {
										memset((msg + 0xf8), 0, 0xf8);
										*(int*) ((msg + 0xf8) + 8) =
											*&((ENTITY_RECORD*) gm_EntitySlotTable)[offset].entity_id;
										*(int*) ((msg + 0xf8) + 0xc) = p->entity_id.s32;
										*(pos14_7f4c00*) ((msg + 0xf8) + 0x28) = gm_GameTime;
										(msg + 0xf8)[4] = 0x34;
										(msg + 0xf8)[0x36] = 1;
										*(int*) ((msg + 0xf8) + 0x58) = ((ENTITY_SLOT*) tile2)->entity_id.s32;
										gm_AddTime(
											(pos14_7f4c00*) ((msg + 0xf8) + 0x28),
											(gm_RandomMod(6) & 0xffff) + 4,
											0,
											0
										);
										cm_SendCopyEntityData((msg + 0xf8));
										anzahl++;
									}
								}
								if (tile2[0x165] == 2 || tile2[0x165] == 1 || tile2[0x165] == 0x13 ||
									tile2[0x165] == 0x14 || tile2[0x165] == 0x10 || tile2[0x165] == 0xf) {
									cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
									flag_b1 = tile2[0x82];
									steuer_byte = (int) ((double) flag_b1 * 0.9 + 0.5);
									if (flag_b1 > 42.0f) {
										cm_AppendPacketFieldDelta(
											1,
											1,
											(int) tile2 - (int) cm_PacketDeltaBase + 0x82,
											&steuer_byte
										);
									}
									flag_b1 = tile2[0x83];
									steuer_byte = (int) ((double) flag_b1 * 0.9 + 0.5);
									if (flag_b1 > 42.0f) {
										cm_AppendPacketFieldDelta(
											1,
											1,
											(int) tile2 - (int) cm_PacketDeltaBase + 0x83,
											&steuer_byte
										);
									}
									cm_RequestChangeAttribute();
									anzahl++;
								}
							}
						}
					}
					for (j = 0; j < 12; j++) {
						faktor = gm_GetTypeWageBase(
							(unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)],
							(unsigned char) p->type.u8,
							-1,
							0
						);
						wert_v = (((double) p->wage_percent * 0.01) * faktor);
						entity_id_2 = ((int*) msg)[0x19 + j];
						if (entity_id_2 != 0xffff) {
							tile2 = ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_2]);
							cm_RequestTransferCurrencyNoKill(
								((ENTITY_SLOT*) tile2)->entity_id.s32,
								((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)])
									->entity_id.s32,
								gm_ActiveTownIndex,
								wert_v
							);
							cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
							cm_AppendPacketFieldDelta(4, 1, 0x19c, &wert_v);
							cm_RequestChangeAttribute();
							anzahl += 2;
						}
					}
				}
			}
		}
		p = gm_FindNextFilteredEntity();
	}

	if (anzahl > 0x20) {
		cm_StepCommandQueue();
		imp_Sleep(0x14);
		anzahl = 0;
	}
	p = gm_StartFilteredEntitySearch(1, 4, index);
	while (p != 0) {
		if (gm_CalcBuildingRoundBalance((unsigned char*) p, index, ergebnis) != 0) {
			if (ergebnis[12]) {
				r = (unsigned char*) gm_QueryEntities(p->object_list_head.s32, 2, 6, 0, 0xe8);
				if (r != 0) {
					wert_v = gm_SumQueryEntryValues(*(int*) (r + 0x14), gm_ActiveTownIndex);
					if (wert_v > 0) {
						anzahl++;
						cm_RequestMoveCredits(
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]) + 4),
							*(int*) (r + 2),
							(unsigned char) gm_ActiveTownIndex,
							wert_v
						);
					}
				}
			}
			if (ergebnis[15]) {
				r = (unsigned char*) gm_QueryEntities(p->object_list_head.s32, 1, 0, 0xf0);
				if (r != 0) {
					wert_v = gm_SumQueryEntryValues(*(int*) (r + 0x14), gm_ActiveTownIndex);
					if (wert_v > 0) {
						anzahl++;
						cm_RequestMoveCredits(
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]) + 4),
							*(int*) (r + 2),
							(unsigned char) gm_ActiveTownIndex,
							wert_v
						);
					}
				}
			}
		}
		p = gm_FindNextFilteredEntity();
		if (anzahl > 0x20) {
			cm_StepCommandQueue();
			imp_Sleep(0x14);
			anzahl = 0;
		}
	}
}
