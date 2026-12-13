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
/* ADDRESS: GOLDDE 0x004c30c0 */
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG* ctx)
{
	int mode;
	char* side;
	OBJECT_INSTANCE* rec;
	int pay;
	int pay2;
	int screen;
	int qlo;
	int qhi;
	int flo;
	int fhi;
	char small[0x100];
	char buf[0x400];
	char cat[0x400];
	char msg[0x400];
	char pad[0x400];
	int* id;
	int n;
	int tally;
	char* ent;
	char* cur;
	unsigned char flags;
	unsigned char kind;
	char* row;
	int sum;
	int col;
	int line;
	int bonus;
	int i;
	int choice;
	char* p;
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
		ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (ent + 0x5d), 2, 6, 0, 0x116);
		if (rec == 0) {
			rec = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (ent + 0x5d), 2, 6, 0, 0x2a);
		}
	}
	if (cut_CombatActive == ((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87]) {
		for (id = (int*) (self + 0x80), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				ent = gm_LookupEntityRecordById(*id);
				if (ent != 0) {
					gm_CheckCombatGearWear(ent);
				}
			}
		}
		for (id = (int*) (self + 0xc0), n = 16; n != 0; n--, id++) {
			if (*id != -1) {
				ent = gm_LookupEntityRecordById(*id);
				if (ent != 0) {
					gm_CheckCombatGearWear(ent);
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
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->f_184.s32 + 0x34) + 0x218) != 1) {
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
					*(int*) (*(int*) (((ENTITY_SLOT*) looked)->f_184.s32 + 0x34) + 0x218) != 1) {
					n++;
				}
			}
		}
		p = n > tally ? cut_CombatDefenderEntity : (char*) cut_CombatAttackerEntity;
	}
	else {
		p = (char*) cut_CombatCancelledEntity == cut_CombatDefenderEntity ? (char*) cut_CombatAttackerEntity
																		  : cut_CombatDefenderEntity;
	}
	side = p;
	screen = d2_LoadForm(0, 0, "cutscenes\\combat_end");
	d2_CenterForm(screen, 3);
	d2_SetForm(screen, 2);
	io_AppendText((char*) (0x7d));
	d2_SetForm(screen, 1);
	if (((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87] == *(int*) (side + 4)) {
		flags = self[0x7c];
		if (side == (char*) cut_CombatAttackerEntity) {
			if (flags & 1) {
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
			ent = gm_QueryEntities(0, 2, 7, 1, *(int*) (self + 0x100));
			if (*(int*) (ent + 0x24) != 0 && gm_SearchTable67(*(int*) (*(int*) (ent + 0x24) + 0xb4)) != 0) {
				io_AppendText((char*) (0x118d));
			}
		}
	}
	else {
		io_AppendText((char*) (0x118f), *(unsigned short*) cut_CombatDefenderEntity, *cut_CombatAttackerEntity);
	}
	n = 1;
	if (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		do {
			i = 2;
			if (io_RightButtonReleased != 0 || d2_DialogButtonAction == i) {
				d2_DialogCloseRequested = n;
			}
		} while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0);
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1191));
	ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
	row = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *ent];
	kind = *row;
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
	ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
	id = (int*) &mode;
	if (ent != 0) {
		row = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *ent];
		kind = *row;
	}
	if (ent == 0 || kind == 0x13) {
		*id = 0;
	}
	else if (kind == 0x10) {
		*id = 1;
	}
	else if (kind == 4) {
		*id = 2;
	}
	io_AppendText((char*) ((int) "$7A"));
	io_AppendText((char*) (0x1193), *cut_CombatAttackerEntity, mode + 0x1125);
	d2_DrawCombatParticipants(self + 0x80, 0, 0x12c);
	while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 2) {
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
				pay2 = d2_DrawPartyStoreItems(0x24, 0x32, 0);
			}
			else {
				pay2 = d2_DrawPartyStoreItems(0x24, 0x32, 1);
			}
			cur = gm_GetEntityTableEntry(cut_CombatDefenderEntity);
			if (cur != 0) {
				*(int*) (cur + 0x1c) += pay2;
			}
			if (*(int*) (self + 0x10c) != -1) {
				ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (ent + 0x4d) += pay2;
			}
		}
		for (id = (int*) (self + 0x100), i = 3; i != 0; i--, id++) {
			if (*id == -1) {
				continue;
			}
			cur = gm_QueryEntities(0, 2, 7, 1, *id);
			cur = gm_QueryEntities(*(int*) (cur + 0x14), 1, 0, 0x1dd);
			cur = gm_QueryEntities(*(int*) (cur + 0x14), 1, 5);
			while (cur != 0) {
				if (side == cut_CombatDefenderEntity) {
					*(int*) (cur + 0xa) = *(unsigned short*) cut_CombatDefenderEntity;
				}
				if (*(int*) (cur + 0xa) == *(unsigned short*) cut_CombatDefenderEntity) {
					if (rec != 0 && cut_CombatActive == ((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87]) {
						gm_ResolveParentEntity(cur);
						((void (*)(int, int, int, int, unsigned char, int)) cm_SendSellObjekt)(
							rec->entity_id.s32,
							*(int*) (cur + 6),
							*(unsigned short*) cur,
							*(int*) (cur + 0xe),
							gm_ActiveTownIndex,
							0
						);
					}
					gm_GetSeasonPrice(*(unsigned short*) cur, gm_ActiveTownIndex);
				}
				cur = gm_NextEntityQueryMatch();
			}
		}
	sync:
		n = 2;
		i = 1;
		for (;;) {
			if (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) == 0) {
				break;
			}
			if (io_RightButtonReleased != 0 || d2_DialogButtonAction == n) {
				d2_DialogCloseRequested = i;
			}
		}
	}
	else if ((flags & 2) && side == cut_CombatDefenderEntity && *(unsigned short*) side == gm_LocalPlayerSlot) {
		ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x14));
		io_FormatTextBuffer(msg, 0x119f, ent, *(unsigned short*) cut_CombatDefenderEntity, ent);
		if (*ent != 0x1e && *ent != 0x20 && *ent != 0x1f) {
			io_FormatTextBuffer(cat, 0x11a0, (unsigned char) *ent * 14 + 0x48e);
			strcat(msg, cat);
		}
		io_FormatTextBuffer(cat, 0x11a1);
		strcat(msg, cat);
		io_FormatTextBuffer(cat, 0x11a2);
		strcat(msg, cat);
		io_FormatTextBuffer(cat, 0x11a3);
		strcat(msg, cat);
		choice = d2_ShowMessageBox(msg, 0x11);
		if (*ent == 0x1e || *ent == 0x20 || *ent == 0x1f) {
			choice++;
		}
		if (choice == 1) {
			kind = ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *ent].category;
			if (kind == 4 || kind == 0x10) {
				gm_IncrementMissionActionCount(cut_CombatDefenderEntity, 0x1c);
			}
			cm_SendSetGebBesitzer(
				*(int*) (ent + 1),
				*(int*) (cut_CombatDefenderEntity + 4),
				*(int*) (cut_CombatDefenderEntity + 4)
			);
			io_FormatTextBuffer(msg, 0x11a4, *(unsigned short*) cut_CombatDefenderEntity, ent);
			d2_ShowMessageBox(msg, 0);
		}
		else if (choice == 2) {
			buf[0] = str_empty[0];
			memset(buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(buf, 0x11a5, *(unsigned short*) cut_CombatDefenderEntity, ent);
			d2_ShowMessageBox(buf, 0);
			cur = gm_QueryEntities(*(int*) (ent + 0x5d), 2, 6, 0, 0x2a);
			if (cur == 0) {
				cur = gm_QueryEntities(*(int*) (ent + 0x5d), 2, 6, 0, 0x116);
			}
			sum = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (sum >= 0x9c400) {
				sum = 0x9c400;
			}
			qlo = cut_RandMod(0x32);
			qhi = 0;
			sum = (((double) *(__int64*) &qlo * 0.001 + 0.07) * (sum < 0 ? 0 : sum));
			io_FormatTextBuffer(buf, (int) "$Z%T$A", sum);
			mode = sum;
			((void (*)(int, int, unsigned char, int)) cm_RequestMoveCredits)(
				*(int*) (cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				sum
			);
			if (cur != 0 && rec != 0) {
				ent = gm_QueryEntities(*(int*) (cur + 0x14), 1, 5);
				while (ent != 0) {
					qlo = cut_RandMod(0x14) + 0x50;
					qhi = 0;
					n = (*(int*) (ent + 0xe) * ((double) *(__int64*) &qlo * 0.01));
					if (n < 1) {
						n = 1;
					}
					sprintf(small, "%i %s$A", n, d2_ObjektNameTable[*(unsigned short*) ent * 2]);
					strcat(buf, small);
					if (((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87] == cut_CombatActive) {
						((void (*)(int, int, int, int, unsigned char, int)) cm_SendSellObjekt)(
							rec->entity_id.s32,
							*(int*) (cur + 2),
							*(unsigned short*) ent,
							n,
							gm_ActiveTownIndex,
							0
						);
					}
					mode = (gm_GetSeasonPrice(*(unsigned short*) ent, gm_ActiveTownIndex) * (double) n + (double) mode);
					ent = gm_NextEntityQueryMatch();
				}
			}
			goto settle;
		}
		else if (choice == 3) {
		reduce:
			buf[0] = str_empty[0];
			memset(buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(buf, 0x11a6, *(unsigned short*) cut_CombatDefenderEntity, ent);
			d2_ShowMessageBox(buf, 0);
			if (((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87] == cut_CombatActive) {
				gm_AdjustGebaeudeCondition(ent, 0x14 - cut_RandMod(0x14));
			}
		}
		else if (choice == 0) {
			io_FormatTextBuffer(
				msg,
				0x11a7,
				*(unsigned short*) cut_CombatDefenderEntity,
				*(unsigned short*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(msg, 0);
			for (row = gm_EntitySlotTable + 0x164; row < gm_EntitySlotTable + 0x65564; row += 0x21c) {
				if (*(unsigned short*) (row - 0x164) == 0xffff || *(unsigned char*) (row - 0x15c) == 0) {
					continue;
				}
				i = gm_MapEntityStatRange(*(unsigned char*) row);
				if (i == 0xa || i == 0xb || i == 0xc) {
					cm_RequestCopyEntityData(*(int*) (cut_CombatDefenderEntity + 4), *(int*) (row - 0x160), 6, 1);
				}
			}
		}
	}
	else if (flags & 4) {
		ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *ent].category == 0x13) {
			sum = 0;
			for (id = (int*) (self + 0x80), i = 0; i < 16; i++, id++) {
				if (*id == -1) {
					continue;
				}
				cur = gm_LookupEntityRecordIn32SlotTable(*id);
				col = (i % 4) * 80 + 0x30;
				line = (i / 4 + 1) * 100;
				d2_AddElementToWindow(col, line, 0x5db, d2_CurrentWindowId);
				d2_AddElementToWindow(col + 2, line, *(int*) (cur + 0x18c), d2_CurrentWindowId);
				d2_DrawSegmentedBar(col, line + 0x3c, *(unsigned char*) (cur + 0x83), 0x4eb);
				bonus = 0;
				if (cur[8] == 0) {
					bonus = (*(unsigned char*) (cur + 0x83) * (1.0f / 42.0f) + 1.0f);
					d2_AddElementToWindow(col + 6, line + 6, 0x3b, d2_CurrentWindowId);
					bonus = ((int (*)(int, unsigned char)) gm_ConvertUnitsToAmount)(bonus * 40, gm_ActiveTownIndex);
				}
				if (side == cut_CombatDefenderEntity) {
					if ((unsigned char) cur[8] > 0) {
						cm_BeginPacketFieldDelta(cur, *(int*) (cur + 4));
						pay = 0;
						cm_AppendCommandSyncField(4, 1, (int) cur - cm_PacketDeltaBase + 0x16c, &pay);
						cm_RequestChangeAttribute();
					}
					io_FormatTextBuffer(small, (int) "%T", bonus);
					if (bonus != 0) {
						d2_ShowTxt(col, line + 0x50, small, d2_CurrentWindowId);
					}
					sum += bonus;
				}
			}
			if (sum != 0) {
				((void (*)(int, int, unsigned char, int)
				) cm_RequestMoveCredits)(*(int*) (cut_CombatDefenderEntity + 4), -1, gm_ActiveTownIndex, sum);
			}
			else if (gm_LocalPlayerSlot == *(unsigned short*) cut_CombatDefenderEntity) {
				io_AppendText((char*) (0x11b6));
			}
			if (*(int*) (self + 0x10c) != -1) {
				ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (ent + 0x4d) += sum;
			}
			goto sync;
		}
	}
	else if ((flags & 2) && side == cut_CombatDefenderEntity && cut_CombatDefenderEntity[2] != 6 &&
			 cut_CombatDefenderEntity[2] != 7) {
		i = gm_MapBuildingCatToGuildSlot((unsigned char) *row);
		choice = 0;
		if (gm_CheckStatLevel(*(unsigned short*) cut_CombatDefenderEntity, i) == 0 || *row == 0xd || *row == 0xc ||
			*row == 0xb) {
			mask = 0xffff;
			choice = (gm_RandomMod(3) & mask) + 1;
		}
		if (choice == 2) {
			buf[0] = str_empty[0];
			memset(buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(buf, 0x11a5, *(unsigned short*) cut_CombatDefenderEntity, ent);
			d2_ShowMessageBox(buf, 0);
			cur = gm_QueryEntities(*(int*) (ent + 0x5d), 2, 6, 0, 0x2a);
			if (cur == 0) {
				cur = gm_QueryEntities(*(int*) (ent + 0x5d), 2, 6, 0, 0x116);
			}
			sum = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (sum >= 0x9c400) {
				sum = 0x9c400;
			}
			flo = cut_RandMod(0x32);
			fhi = 0;
			sum = (((double) *(__int64*) &flo * 0.001 + 0.07) * (sum < 0 ? 0 : sum));
			io_FormatTextBuffer(buf, (int) "$Z%T$A", sum);
			mode = sum;
			((void (*)(int, int, unsigned char, int)) cm_RequestMoveCredits)(
				*(int*) (cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				sum
			);
			if (cur != 0 && rec != 0) {
				p = gm_QueryEntities(*(int*) (cur + 0x14), 1, 5);
				while (p != 0) {
					qlo = cut_RandMod(0x14) + 0x50;
					qhi = 0;
					n = (*(int*) (p + 0xe) * ((double) *(__int64*) &qlo * 0.01));
					if (n < 1) {
						n = 1;
					}
					sprintf(small, "%i %s$A", n, d2_ObjektNameTable[*(unsigned short*) p * 2]);
					strcat(buf, small);
					if (((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87] == cut_CombatActive) {
						((void (*)(int, int, int, int, unsigned char, int)) cm_SendSellObjekt)(
							rec->entity_id.s32,
							*(int*) (cur + 2),
							*(unsigned short*) p,
							n,
							gm_ActiveTownIndex,
							0
						);
					}
					mode = (gm_GetSeasonPrice(*(unsigned short*) p, gm_ActiveTownIndex) * (double) n + (double) mode);
					p = gm_NextEntityQueryMatch();
				}
			}
			goto settle;
		}
		else if (choice == 3) {
			goto reduce;
		}
		else if (choice == 1) {
			io_FormatTextBuffer(
				cat,
				0x11a7,
				*(unsigned short*) cut_CombatDefenderEntity,
				*(unsigned short*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(cat, 0);
			for (row = gm_EntitySlotTable + 0x164; row < gm_EntitySlotTable + 0x65564; row += 0x21c) {
				if (*(unsigned short*) (row - 0x164) == 0xffff || *(unsigned char*) (row - 0x15c) == 0) {
					continue;
				}
				i = gm_MapEntityStatRange(*(unsigned char*) row);
				if (i == 0xa || i == 0xb || i == 0xc) {
					cm_RequestCopyEntityData(*(int*) (cut_CombatDefenderEntity + 4), *(int*) (row - 0x160), 6, 1);
				}
			}
		}
		else if (choice == 0) {
			io_FormatTextBuffer(cat, 0x11a4, *(unsigned short*) cut_CombatDefenderEntity, ent);
			d2_ShowMessageBox(cat, 0);
		}
	}
	goto done;
settle:
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) buf));
	cur = gm_GetEntityTableEntry(cut_CombatDefenderEntity);
	if (cur != 0) {
		*(int*) (cur + 0x1c) += mode;
	}
	if (*(int*) (self + 0x10c) != -1) {
		ent = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		*(int*) (ent + 0x4d) += mode;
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
