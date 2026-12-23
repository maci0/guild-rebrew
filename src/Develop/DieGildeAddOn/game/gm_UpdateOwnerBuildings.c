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

typedef struct {
	int f0;
	unsigned char type;
	char pad5[3];
	int who;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 t;
	unsigned char f36;
	char pad37[0x21];
	int f58;
	int f5c;
	char pad60[0x98];
} Msg;

typedef struct {
	int count;
	int workers[2][12];
	int other[12];
	int special;
} BUILDING_SLOTS;

typedef struct {
	int a;
	int b;
	int c;
	int d;
} FLAGS_1B4;

__declspec(dllimport) void __stdcall Sleep(unsigned long);

void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestChangeBits(int, int, int, int, int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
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
	int ergebnis[21];
	int anzahl;
	int menge;
	int i;
	int j;
	int wert_a;
	int entity_id_2;
	int wert_v;
	int flag_b1;
	char delta_byte;

	anzahl = 0;
	menge = 0x100;
	rec = lpGebaeudeINST;
	do {
		if (*rec != 0 && *(unsigned short*) (rec + 0x27) == (unsigned short) arg) {
			Msg msg_a;
			Msg msg_b;

			def = ((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*rec]);
			*(int*) (rec + 0x51) = 0;
			*(int*) (rec + 0x55) = 0;
			*(int*) (rec + 0x4d) = 0;
			if ((*(unsigned short*) (rec + 0x5a) & 0x800) || (*(unsigned short*) (rec + 0x5a) & 0x1000) ||
				(*(unsigned short*) (rec + 0x5a) & 0x2000)) {
				cm_RequestChangeBits(*(int*) (rec + 1), 0x5a, 2, 0, 0x3800);
				anzahl++;
			}
			if (*def != 4 && *def != 0x10 && *def != 0x13) {
				if (*def == 5) {
					int null_wert;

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
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state != 6 &&
						((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state != 7) {
						if (gm_AccumulateTyped2((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff]) <
							160000) {
							anzahl++;
							cm_RequestMoveCredits(
								*&((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
								-1,
								gm_ActiveTownIndex,
								def[0x247] * 16000
							);
						}
					}
				}
				else if (*def == 0xd || *def == 0xc || *def == 0xb) {
					if (*(unsigned short*) (rec + 0x27) == gm_CityEntity[0]) {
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
							FLAGS_1B4 buf_vier;

							buf_vier = *(FLAGS_1B4*) (obj + 0x1b4);
							buf_vier.a |= 1;
							cm_BeginPacketFieldDelta((char*) obj, *(int*) (obj + 4));
							cm_AppendPacketFieldDelta(4, 1, (int) obj - (int) cm_PacketDeltaBase + 0x1b4, &buf_vier);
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
							char steuer_byte;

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
				msg_b.type = 0x1b;
				msg_b.who = *(int*) (gm_CityEntity + 2);
				msg_b.fc = -1;
				msg_b.f36 = 2;
				msg_b.f58 = *(int*) (rec + 1);
				msg_b.f5c = gm_CalculateGebaeudeValue((char*) rec, *(signed char*) (rec + 0x5c));
				cm_SendCopyEntityData(&msg_b);
			}
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state == 0xd ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_state == 0 ||
				*&((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id == -1) {
				cm_SendSetGebBesitzer(*(int*) (rec + 1), *(int*) (gm_CityEntity + 2), *(int*) (gm_CityEntity + 2));
				anzahl++;
				if (*def != 0xd && *def != 0xc && *def != 0xb) {
					msg_a.type = 0x1b;
					msg_a.who = *(int*) (gm_CityEntity + 2);
					msg_a.fc = -1;
					msg_a.f36 = 2;
					msg_a.f58 = *(int*) (rec + 1);
					msg_a.f5c = gm_CalculateGebaeudeValue((char*) rec, *(signed char*) (rec + 0x5c));
					cm_SendCopyEntityData(&msg_a);
					anzahl++;
					for (i = 0; i < 768; i++) {
						if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].home_building_ptr == (char*) rec) {
							memset(&msg_a, 0, sizeof(msg_a));
							msg_a.type = 0x31;
							msg_a.who = *(int*) (gm_CityEntity + 2);
							msg_a.fc = *(int*) (rec + 1);
							msg_a.f36 = 1;
							msg_a.t = gm_GameTime;
							msg_a.f58 = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id;
							cm_SendCopyEntityData(&msg_a);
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

	wert_v = gm_GetItemGuild(*&((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].stat_category);
	if (wert_v >= 2 && wert_v <= 5) {
		gm_HasGuildHall(wert_v);
	}
	p = gm_StartFilteredEntitySearch(1, 6);
	while (p != 0) {
		if (p->slot_index.u16 == (unsigned short) arg) {
			kachel = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]);
			if (*(((unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->type.u8])) == 0x1e) {
				tile2 = ahm_GetWorkshopOwner((unsigned char*) p);
				if (tile2 != 0) {
					flag_b1 = ahm_CalcWorkshopOutputScore((char*) p);
					cm_RequestTransferCurrencyNoKill(
						*(int*) (tile2 + 4),
						kachel->entity_id.s32,
						gm_ActiveTownIndex,
						flag_b1
					);
					anzahl++;
				}
			}
			else {
				BUILDING_SLOTS slots;
				Msg msg_b;
				Msg msg_c;

				if (gm_CollectBuildingObjectSlots((unsigned char*) p, &slots)) {
					int lohn;
					int lohn_drei;
					char neu;

					for (wert_a = 0; wert_a < 2; wert_a++) {
						for (j = 0; j < 12; j++) {
							lohn =
								(gm_GetTypeWageBase((unsigned char*) kachel, p->type.u8, -1, wert_a) *
								 ((double) p->wage_percent * 0.01));
							entity_id_2 = slots.workers[wert_a][j];
							if (entity_id_2 != 0xffff) {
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
										((ENTITY_RECORD*) gm_EntitySlotTable)[slots.workers[wert_a][j]].entity_id,
										((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
										gm_ActiveTownIndex,
										lohn
									);
								}
								anzahl++;
								if (p->wage_percent < 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) >
										-120) {
									flag_b1 = (100 - p->wage_percent) / 3;
									if (flag_b1 < 1) {
										flag_b1 = 1;
									}
									delta_byte = -flag_b1;
								}
								else if (
									p->wage_percent > 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) < 100
								) {
									flag_b1 = (p->wage_percent - 100) / 3;
									delta_byte = flag_b1 < 1 ? 1 : flag_b1;
								}
								if (p->work_intensity_level < 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) >
										-120) {
									flag_b1 = (p->work_intensity_level - 100) / 5;
									if (flag_b1 < 1) {
										flag_b1 = 1;
									}
									delta_byte = (delta_byte + flag_b1);
								}
								else if (
									p->work_intensity_level > 100 &&
									gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) < 100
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
										((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
										((ENTITY_SLOT*) tile2)->entity_id.s32,
										delta_byte,
										0
									);
								}
								cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
								cm_AppendPacketFieldDelta(4, 1, 0x19c, &lohn);
								cm_RequestChangeAttribute();
								anzahl++;
								flag_b1 = gm_GetEntityRelation(arg & 0xffff, ((ENTITY_SLOT*) tile2)->entity_index.u16) +
										  delta_byte;
								if (flag_b1 < -26) {
									if (-((gm_RandomMod(0x4a) & 0xffff)) < flag_b1) {
										if (gm_RandomMod(100) > 0x32) {
											memset(&msg_c, 0, sizeof(msg_c));
											msg_c.type = 0x33;
											msg_c.who = ((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id;
											msg_c.fc = p->entity_id.s32;
											msg_c.t = gm_GameTime;
											msg_c.f36 = 1;
											msg_c.f58 = ((ENTITY_SLOT*) tile2)->entity_id.s32;
											gm_AddTime(&msg_c.t, (gm_RandomMod(6) & 0xffff) + 4, 0, 0);
											cm_SendCopyEntityData(&msg_c);
											anzahl++;
										}
										else {
											memset(&msg_b, 0, sizeof(msg_b));
											msg_b.type = 0x34;
											msg_b.who = ((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id;
											msg_b.fc = p->entity_id.s32;
											msg_b.t = gm_GameTime;
											msg_b.f36 = 1;
											msg_b.f58 = ((ENTITY_SLOT*) tile2)->entity_id.s32;
											gm_AddTime(&msg_b.t, (gm_RandomMod(6) & 0xffff) + 4, 0, 0);
											cm_SendCopyEntityData(&msg_b);
											anzahl++;
										}
									}
									if (tile2[0x165] == 2 || tile2[0x165] == 1 || tile2[0x165] == 0x13 ||
										tile2[0x165] == 0x14 || tile2[0x165] == 0x10 || tile2[0x165] == 0xf) {
										cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
										neu = (int) ((double) tile2[0x82] * 0.9 + 0.5);
										if (tile2[0x82] > 42.0f) {
											cm_AppendPacketFieldDelta(
												1,
												1,
												(int) tile2 - (int) cm_PacketDeltaBase + 0x82,
												&neu
											);
										}
										neu = (int) ((double) tile2[0x83] * 0.9 + 0.5);
										if (tile2[0x83] > 42.0f) {
											cm_AppendPacketFieldDelta(
												1,
												1,
												(int) tile2 - (int) cm_PacketDeltaBase + 0x83,
												&neu
											);
										}
										cm_RequestChangeAttribute();
										anzahl++;
									}
								}
							}
						}
					}
					for (j = 0; j < 12; j++) {
						ENTITY_SLOT* besitzer;

						besitzer = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(p->slot_index.u16)]);
						lohn_drei =
							(gm_GetTypeWageBase((unsigned char*) besitzer, p->type.u8, -1, 0) *
							 ((double) p->wage_percent * 0.01));
						entity_id_2 = slots.other[j];
						if (entity_id_2 != 0xffff) {
							tile2 = ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_2]);
							cm_RequestTransferCurrencyNoKill(
								((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_2].entity_id,
								((ENTITY_RECORD*) gm_EntitySlotTable)[arg & 0xffff].entity_id,
								gm_ActiveTownIndex,
								lohn_drei
							);
							anzahl++;
							cm_BeginPacketFieldDelta((char*) tile2, ((ENTITY_SLOT*) tile2)->entity_id.s32);
							cm_AppendPacketFieldDelta(4, 1, 0x19c, &lohn_drei);
							cm_RequestChangeAttribute();
							anzahl++;
						}
					}
				}
			}
		}
		p = gm_FindNextFilteredEntity();
	}

	if (anzahl > 0x20) {
		cm_StepCommandQueue();
		Sleep(0x14);
		anzahl = 0;
	}
	p = gm_StartFilteredEntitySearch(1, 4, arg & 0xffff);
	while (p != 0) {
		if (gm_CalcBuildingRoundBalance((unsigned char*) p, arg & 0xffff, ergebnis) != 0) {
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
			Sleep(0x14);
			anzahl = 0;
		}
	}
}
