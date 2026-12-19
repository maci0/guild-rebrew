#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <stdio.h>
#include <string.h>
extern char str_empty[];
extern char gm_EntityIdField[];
extern char gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int cut_CombatActive;
extern unsigned short* cut_CombatAttackerEntity;
extern char* cut_CombatDefenderEntity;
extern int cut_CombatCancelledEntity;
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern unsigned char* lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
extern int d2_CurrentWindowId;
extern int cm_PacketDeltaBase;
extern char* d2_ObjektNameTable[];
typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} COMBAT_BUILDING_STUB;

void d2_SetMouseTooltip(char*);
void d2_ShowStatusBanner(char*);
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_QueryEntities(int, ...);
char* gm_LookupEntityRecordById(int);
void gm_CheckCombatGearWear(char*);
char* gm_LookupEntityRecordIn32SlotTable(int);
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
int gm_SearchTable67(int);
void d2_DrawCombatParticipants(char*, int, int);
int d2_DrawPartyStoreItems(int, int, int);
char* gm_GetEntityTableEntry(char*);
short* gm_ResolveParentEntity(short* entity);
void cm_SendSellObjekt(int, int, int, int, int, int);
float gm_GetSeasonPrice(int, unsigned char);
char* gm_NextEntityQueryMatch(void);
void gm_IncrementMissionActionCount(char*, int);
void cm_SendSetGebBesitzer(int, int, int);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowMessageBox(char*, unsigned int);
void io_ClearInputButtonFlags(int);
int d2_DestroyForm(int);
int cut_RandMod(int);
int gm_AccumulateTyped2(char*);
void cm_RequestMoveCredits(int, int, int, int);
int gm_MapEntityStatRange(int);
void cm_RequestCopyEntityData(int, int, int, int);
void d2_AddElementToWindow(int, int, int, int);
void d2_DrawSegmentedBar(int, int, int, int);
int gm_ConvertUnitsToAmount(int, int);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendCommandSyncField(int, int, int, int*);
void cm_RequestChangeAttribute(void);
#include "Develop/Units/d2.v1/d2_gui.h"
int gm_MapBuildingCatToGuildSlot(int);
int gm_CheckStatLevel(int, int);
int gm_RandomMod(unsigned short);
void gm_AdjustGebaeudeCondition(char*, int);

typedef struct COMBAT_CUTSCENE_DLG COMBAT_CUTSCENE_DLG;

/* ADDRESS: GOLDTL 0x004d6170 */
/* ADDRESS: GOLDDETL 0x004c30c0 */
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG* ctx)
{
	volatile int mode;
	register char* side;
	OBJECT_INSTANCE* rec;
	int vermoegen;
	int screen;
	int beute_hi;
	int beute_lo;
	int beute2_hi;
	int beute2_lo;
	char small[0x100];
	char text_buf[0x400];
	char text_teil[0x400];
	char nachricht[0x800];
	int* id;
	int n;
	int tally;
	char* entity;
	char* aktuell;
	unsigned char flags;
	unsigned char kind;
	char* zeile_rec;
	int i;
	int spalte;
	int line;
	int bonus;
	int beute_summe;
	int choice;
	char* cursor;
	int mask;
	char* looked;
	char looked_kind;
	char* self;

	self = (char*) ctx;
	rec = 0;
	mode = 0;
	d2_SetMouseTooltip(str_empty);
	d2_ShowStatusBanner(str_empty);
	if (*(int*) (self + 0x10c) != -1) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
		if (rec == 0) {
			rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
		}
	}
	if (cut_CombatActive == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
		for (id = (int*) (self + 0x80), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				entity = gm_LookupEntityRecordById(*id);
				if (entity != 0) {
					gm_CheckCombatGearWear(entity);
				}
			}
		}
		for (id = (int*) (self + 0xc0), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				entity = gm_LookupEntityRecordById(*id);
				if (entity != 0) {
					gm_CheckCombatGearWear(entity);
				}
			}
		}
	}
	if (cut_CombatCancelledEntity == 0) {
		tally = 0;
		for (id = (int*) (self + 0x80), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				looked = gm_LookupEntityRecordIn32SlotTable(*id);
				looked_kind = looked[8];
				if (looked_kind != 0 && looked_kind != 4 &&
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->character_instance.s32 + 0x34) + 0x218) != 1) {
					tally++;
				}
			}
		}
		n = 0;
		for (id = (int*) (self + 0xc0), i = 16; i != 0; i--, id++) {
			if (*id != -1) {
				looked = gm_LookupEntityRecordIn32SlotTable(*id);
				looked_kind = looked[8];
				if (looked_kind != 0 && looked_kind != 4 &&
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->character_instance.s32 + 0x34) + 0x218) != 1) {
					n++;
				}
			}
		}
		if (n > tally) {
			side = cut_CombatDefenderEntity;
		}
		else {
			side = (char*) cut_CombatAttackerEntity;
		}
	}
	else {
		side = (char*) cut_CombatAttackerEntity;
		if ((char*) cut_CombatCancelledEntity != cut_CombatDefenderEntity) {
			side = cut_CombatDefenderEntity;
		}
	}
	screen = d2_LoadForm(0, 0, "cutscenes\\combat_end");
	d2_CenterForm(screen, 3);
	d2_SetForm(screen, 2);
	io_AppendText((char*) (0x7d));
	i = 1;
	d2_SetForm(screen, i);
	if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == *(int*) (side + 4)) {
		if (side == (char*) cut_CombatAttackerEntity) {
			if (self[0x7c] & 1) {
				io_AppendText((char*) (0x1189), *cut_CombatAttackerEntity, *(unsigned short*) cut_CombatDefenderEntity);
				io_AppendText((char*) (0x118a));
			}
			else {
				io_AppendText((char*) (0x1189), *cut_CombatAttackerEntity, *(unsigned short*) cut_CombatDefenderEntity);
			}
		}
		else {
			io_AppendText((char*) (0x118e), *(unsigned short*) cut_CombatDefenderEntity, *cut_CombatAttackerEntity);
		}
	}
	else if (side == cut_CombatDefenderEntity) {
		io_AppendText((char*) (0x118c), *cut_CombatAttackerEntity, *(unsigned short*) cut_CombatDefenderEntity);
		if (self[0x7c] & 1) {
			entity = gm_QueryEntities(0, 2, 7, 1, *(int*) (self + 0x100));
			if (*(int*) (entity + 0x24) != 0 && gm_SearchTable67(*(int*) (*(int*) (entity + 0x24) + 0xb4)) != 0) {
				io_AppendText((char*) (0x118d));
			}
		}
	}
	else {
		io_AppendText((char*) (0x118f), *(unsigned short*) cut_CombatDefenderEntity, *cut_CombatAttackerEntity);
	}
	choice = 2;
	if (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		do {
			if (io_RightButtonReleased || d2_DialogButtonAction == choice) {
				d2_DialogCloseRequested = i;
			}
		} while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0);
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1191));
	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *entity].category;
	if (kind == 0x13) {
		mode = 0;
	}
	else if (kind == 0x10) {
		mode = 1;
	}
	else if (kind == 4) {
		mode = 2;
	}
	io_AppendText((char*) (0x1193), *(unsigned short*) cut_CombatDefenderEntity, mode + 0x1125);
	d2_DrawCombatParticipants(self + 0xc0, 0, 0x64);
	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
	if (entity == 0) {
		goto kind_zero;
	}
	kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *entity].category;
	if (kind == 0x13) {
		goto kind_zero;
	}
	else if (kind == 0x10) {
		mode = 1;
	}
	else if (kind == 4) {
		mode = 2;
	}
	goto kind_done;
kind_zero:
	mode = 0;
kind_done:;
	io_AppendText((char*) ((int) "$7A"));
	io_AppendText((char*) (0x1193), *cut_CombatAttackerEntity, mode + 0x1125);
	d2_DrawCombatParticipants(zeile_rec = self + 0x80, 0, 0x12c);
	while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased || d2_DialogButtonAction == 2) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1197));
	flags = self[0x7c];
	if (flags & 1) {
		if (gm_LocalPlayerSlot == *cut_CombatAttackerEntity) {
			d2_DrawPartyStoreItems(0x24, 0x32, 2);
		}
		else if (gm_LocalPlayerSlot == *(unsigned short*) cut_CombatDefenderEntity) {
			if (side == cut_CombatDefenderEntity) {
				bonus = d2_DrawPartyStoreItems(0x24, 0x32, 0);
			}
			else {
				bonus = d2_DrawPartyStoreItems(0x24, 0x32, 1);
			}
			aktuell = gm_GetEntityTableEntry(cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += bonus;
			}
			if (*(int*) (self + 0x10c) != -1) {
				entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (entity + 0x4d) += bonus;
			}
		}
		for (id = (int*) (self + 0x100), i = 3; i != 0; i--, id++) {
			if (*id == -1) {
				continue;
			}
			aktuell = gm_QueryEntities(0, 2, 7, 1, *id);
			aktuell = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 0, 0x1dd);
			aktuell = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
			while (aktuell != 0) {
				if (side == cut_CombatDefenderEntity) {
					*(int*) (aktuell + 0xa) = *(unsigned short*) cut_CombatDefenderEntity;
				}
				if (*(int*) (aktuell + 0xa) == *(unsigned short*) cut_CombatDefenderEntity) {
					if (rec != 0 && cut_CombatActive == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
						gm_ResolveParentEntity((short*) aktuell);
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (aktuell + 6),
							*(unsigned short*) aktuell,
							*(int*) (aktuell + 0xe),
							gm_ActiveTownIndex,
							0
						);
					}
					gm_GetSeasonPrice(*(unsigned short*) aktuell, gm_ActiveTownIndex);
				}
				aktuell = gm_NextEntityQueryMatch();
			}
		}
	sync:
		while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
			if (io_RightButtonReleased || d2_DialogButtonAction == 2) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	else if ((flags & 2) && side == cut_CombatDefenderEntity && *(unsigned short*) side == gm_LocalPlayerSlot) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
		io_FormatTextBuffer(nachricht, 0x119f, entity, *(unsigned short*) cut_CombatDefenderEntity, entity);
		if ((unsigned char) *entity != 0x1e && (unsigned char) *entity != 0x20 && (unsigned char) *entity != 0x1f) {
			io_FormatTextBuffer(text_teil, 0x11a0, (int) (unsigned char) *entity * 14 + 0x48e);
			strcat(nachricht, text_teil);
		}
		io_FormatTextBuffer(text_teil, 0x11a1);
		strcat(nachricht, text_teil);
		io_FormatTextBuffer(text_teil, 0x11a2);
		strcat(nachricht, text_teil);
		io_FormatTextBuffer(text_teil, 0x11a3);
		strcat(nachricht, text_teil);
		choice = d2_ShowMessageBox(nachricht, 0x11);
		if ((unsigned char) *entity == 0x1e || (unsigned char) *entity == 0x20 || (unsigned char) *entity == 0x1f) {
			choice++;
		}
		if (choice == 1) {
			kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *entity].category;
			if (kind == 4 || kind == 0x10) {
				gm_IncrementMissionActionCount(cut_CombatDefenderEntity, 0x1c);
			}
			cm_SendSetGebBesitzer(
				*(int*) (entity + 1),
				*(int*) (cut_CombatDefenderEntity + 4),
				*(int*) (cut_CombatDefenderEntity + 4)
			);
			io_FormatTextBuffer(nachricht, 0x11a4, *(unsigned short*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(nachricht, 0);
		}
		else if (choice == 2) {
			text_buf[0] = str_empty[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, 0x11a5, *(unsigned short*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			aktuell = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
			if (aktuell == 0) {
				aktuell = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
			}
			vermoegen = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (vermoegen >= 0x9c400) {
				vermoegen = 0x9c400;
			}
			beute_hi = 0;
			beute_lo = cut_RandMod(0x32);
			beute_summe = (((double) *(__int64*) &beute_lo * 0.001 + 0.07) * (vermoegen < 0 ? 0 : vermoegen));
			io_FormatTextBuffer(text_buf, (int) "$Z%T$A", beute_summe);
			cm_RequestMoveCredits(
				*(int*) (cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				beute_summe
			);
			if (aktuell != 0 && rec != 0) {
				entity = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
				while (entity != 0) {
					beute_lo = cut_RandMod(0x14) + 0x50;
					beute_hi = 0;
					n = (*(int*) (entity + 0xe) * ((double) *(__int64*) &beute_lo * 0.01));
					if (n < 1) {
						n = 1;
					}
					sprintf(small, "%i %s$A", n, d2_ObjektNameTable[*(unsigned short*) entity * 2]);
					strcat(text_buf, small);
					if (cut_CombatActive == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (aktuell + 2),
							*(unsigned short*) entity,
							n,
							gm_ActiveTownIndex,
							0
						);
					}
					beute_summe =
						(gm_GetSeasonPrice(*(unsigned short*) entity, gm_ActiveTownIndex) * (double) n +
						 (double) beute_summe);
					entity = gm_NextEntityQueryMatch();
				}
			}
			goto settle;
		}
		else if (choice == 3) {
		reduce:
			text_buf[0] = str_empty[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, 0x11a6, *(unsigned short*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			if (cut_CombatActive == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
				gm_AdjustGebaeudeCondition(entity, 0x14 - cut_RandMod(0x14));
			}
		}
		else if (choice == 0) {
			io_FormatTextBuffer(
				nachricht,
				0x11a7,
				*(unsigned short*) cut_CombatDefenderEntity,
				*(unsigned short*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(nachricht, 0);
			for (zeile_rec = gm_EntitySlotTable + 0x164; zeile_rec < gm_EntitySlotTable + 0x65564; zeile_rec += 0x21c) {
				if (*(unsigned short*) (zeile_rec - 0x164) != 0xffff && *(unsigned char*) (zeile_rec - 0x15c) != 0) {
					i = gm_MapEntityStatRange(*(unsigned char*) zeile_rec);
					if (i == 0xa || i == 0xb || i == 0xc) {
						cm_RequestCopyEntityData(
							*(int*) (cut_CombatDefenderEntity + 4),
							*(int*) (zeile_rec - 0x160),
							6,
							1
						);
					}
				}
			}
		}
	}
	else if (flags & 4) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *entity].category == 0x13) {
			beute_summe = 0;
			for (id = (int*) (self + 0x80), i = 0; i < 16; i++, id++) {
				if (*id != -1) {
					aktuell = gm_LookupEntityRecordIn32SlotTable(*id);
					spalte = (i % 4) * 80 + 0x30;
					line = (i / 4 + 1) * 100;
					d2_AddElementToWindow(spalte, line, 0x5db, d2_CurrentWindowId);
					d2_AddElementToWindow(spalte + 2, line, *(int*) (aktuell + 0x18c), d2_CurrentWindowId);
					d2_DrawSegmentedBar(spalte, line + 0x3c, *(unsigned char*) (aktuell + 0x83), 0x4eb);
					bonus = 0;
					if (aktuell[8] == 0) {
						bonus = (*(unsigned char*) (aktuell + 0x83) * (1.0f / 42.0f) + 1.0f);
						d2_AddElementToWindow(spalte + 6, line + 6, 0x3b, d2_CurrentWindowId);
						bonus = gm_ConvertUnitsToAmount(bonus * 40, gm_ActiveTownIndex);
					}
					if (side == cut_CombatDefenderEntity) {
						if (aktuell[8] != 0) {
							cm_BeginPacketFieldDelta(aktuell, *(int*) (aktuell + 4));
							vermoegen = 0;
							cm_AppendCommandSyncField(4, 1, (int) aktuell - cm_PacketDeltaBase + 0x16c, &vermoegen);
							cm_RequestChangeAttribute();
						}
						io_FormatTextBuffer(small, (int) "%T", bonus);
						if (bonus != 0) {
							d2_ShowTxt(spalte, line + 0x50, small, d2_CurrentWindowId);
						}
						beute_summe += bonus;
					}
				}
			}
			if (beute_summe != 0) {
				cm_RequestMoveCredits(*(int*) (cut_CombatDefenderEntity + 4), -1, gm_ActiveTownIndex, beute_summe);
			}
			else if (*(unsigned short*) cut_CombatDefenderEntity == gm_LocalPlayerSlot) {
				io_AppendText((char*) (0x11b6));
			}
			if (*(int*) (self + 0x10c) != -1) {
				entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (entity + 0x4d) += beute_summe;
			}
			goto sync;
		}
	}
	else if (
		self[0x7c] != 0 && side == cut_CombatDefenderEntity && cut_CombatDefenderEntity[2] != 6 &&
		cut_CombatDefenderEntity[2] != 7
	) {
		i = gm_MapBuildingCatToGuildSlot((unsigned char) *entity);
		if (gm_CheckStatLevel(*(unsigned short*) cut_CombatDefenderEntity, i) == 0 || *entity == 0xd ||
			*entity == 0xc || *entity == 0xb) {
			mask = 0xffff;
			choice = (gm_RandomMod(3) & mask) + 1;
			if (choice != 0) {
				if (choice == 2) {
					text_buf[0] = str_empty[0];
					memset(text_buf + 1, 0, 0x3ff);
					io_FormatTextBuffer(text_buf, 0x11a5, *(unsigned short*) cut_CombatDefenderEntity, entity);
					d2_ShowMessageBox(text_buf, 0);
					aktuell = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
					if (aktuell == 0) {
						aktuell = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
					}
					vermoegen = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
					if (vermoegen >= 0x9c400) {
						vermoegen = 0x9c400;
					}
					beute2_lo = cut_RandMod(0x32);
					beute2_hi = 0;
					beute_summe = (((double) *(__int64*) &beute2_lo * 0.001 + 0.07) * (vermoegen < 0 ? 0 : vermoegen));
					io_FormatTextBuffer(text_buf, (int) "$Z%T$A", beute_summe);
					cm_RequestMoveCredits(
						*(int*) (cut_CombatDefenderEntity + 4),
						*(int*) ((char*) cut_CombatAttackerEntity + 4),
						gm_ActiveTownIndex,
						beute_summe
					);
					if (aktuell != 0 && rec != 0) {
						cursor = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
						while (cursor != 0) {
							beute_lo = cut_RandMod(0x14) + 0x50;
							beute_hi = 0;
							n = (*(int*) (cursor + 0xe) * ((double) *(__int64*) &beute_lo * 0.01));
							if (n < 1) {
								n = 1;
							}
							sprintf(small, "%i %s$A", n, d2_ObjektNameTable[*(unsigned short*) cursor * 2]);
							strcat(text_buf, small);
							if (cut_CombatActive == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
								cm_SendSellObjekt(
									rec->entity_id.s32,
									*(int*) (aktuell + 2),
									*(unsigned short*) cursor,
									n,
									gm_ActiveTownIndex,
									0
								);
							}
							beute_summe =
								(gm_GetSeasonPrice(*(unsigned short*) cursor, gm_ActiveTownIndex) * (double) n +
								 (double) beute_summe);
							cursor = gm_NextEntityQueryMatch();
						}
					}
					goto settle;
				}
				else if (choice == 3) {
					goto reduce;
				}
				else if (choice == 1) {
					io_FormatTextBuffer(
						text_teil,
						0x11a7,
						*(unsigned short*) cut_CombatDefenderEntity,
						*(unsigned short*) cut_CombatDefenderEntity
					);
					d2_ShowMessageBox(text_teil, 0);
					for (zeile_rec = gm_EntitySlotTable + 0x164; zeile_rec < gm_EntitySlotTable + 0x65564;
						 zeile_rec += 0x21c) {
						if (*(unsigned short*) (zeile_rec - 0x164) == 0xffff ||
							*(unsigned char*) (zeile_rec - 0x15c) == 0) {
							continue;
						}
						i = gm_MapEntityStatRange(*(unsigned char*) zeile_rec);
						if (i == 0xa || i == 0xb || i == 0xc) {
							cm_RequestCopyEntityData(
								*(int*) (cut_CombatDefenderEntity + 4),
								*(int*) (zeile_rec - 0x160),
								6,
								1
							);
						}
					}
				}
			}
		}
		else {
			io_FormatTextBuffer(text_teil, 0x11a4, *(unsigned short*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_teil, 0);
		}
	}
	goto done;
settle:
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) text_buf));
	aktuell = gm_GetEntityTableEntry(cut_CombatDefenderEntity);
	if (aktuell != 0) {
		*(int*) (aktuell + 0x1c) += beute_summe;
	}
	if (*(int*) (self + 0x10c) != -1) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		*(int*) (entity + 0x4d) += beute_summe;
	}
	goto sync;
done:
	io_ClearInputButtonFlags(0x10);
	d2_DestroyForm(screen);
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_772d14[392];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_772d54[4];
unsigned char _dpad_772d5c[252];
unsigned char _dpad_772e78[4];
unsigned char _dpad_772e90[4];
#endif
