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
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern unsigned char* lpGebaeudePROT;
extern unsigned char gm_ActiveTownIndex;
extern int cm_PacketDeltaBase;
#include "Develop/Units/vfs/txt_text_ids.h"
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
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
float gm_GetSeasonPrice(int, unsigned char);
char* gm_NextEntityQueryMatch(void);
void gm_IncrementMissionActionCount(char*, int);
void cm_SendSetGebBesitzer(int, int, int);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowMessageBox(char*, unsigned int);
void io_ClearInputButtonFlags(int);
unsigned int cut_RandMod(unsigned int);
int gm_AccumulateTyped2(char*);
void cm_RequestMoveCredits(int, int, char, int);
int gm_MapEntityStatRange(int);
void cm_RequestCopyEntityData(int, int, int, int);
void d2_AddElementToWindow(int, int, int, int);
void d2_DrawSegmentedBar(int, int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendCommandSyncField(int, int, int, int*);
void cm_RequestChangeAttribute(void);
#include "Develop/Units/d2.v1/d2_gui.h"
int gm_MapBuildingCatToGuildSlot(int);
int gm_CheckStatLevel(int, int);
int gm_RandomMod(unsigned short);
void gm_AdjustGebaeudeCondition(char*, int);

typedef struct COMBAT_CUTSCENE_DLG COMBAT_CUTSCENE_DLG;

#if defined(REBREW_GOLD)
#define COMBAT_END_CLOSE_ACTION 0
#else
#define COMBAT_END_CLOSE_ACTION 2
#endif

#if defined(REBREW_GOLD)
void io_ClearInputAxes(int);
#define io_ClearInputButtonFlags io_ClearInputAxes
#endif

/* ADDRESS: GOLD 0x004d4d70 */
/* ADDRESS: GOLDTL 0x004d6170 */
/* ADDRESS: GOLDDETL 0x004c30c0 */
/* ADDRESS: GOLDDE 0x004d4d70 */
void d2_ShowCombatEndCutscene(COMBAT_CUTSCENE_DLG* ctx)
{
	int mode;
	char* winner;
	char* side;
	OBJECT_INSTANCE* rec;
	int screen;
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
	int beruf;
	int i;
	int bonus;
	int choice;
	int warten;
	BUILDING_PROTOTYPE* proto;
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
			winner = cut_CombatDefenderEntity;
		}
		else {
			winner = (char*) cut_CombatAttackerEntity;
		}
	}
	else {
		winner = (char*) cut_CombatCancelledEntity == cut_CombatDefenderEntity ? (char*) cut_CombatAttackerEntity
																			   : cut_CombatDefenderEntity;
	}
	side = winner;
	screen = d2_LoadForm(0, 0, "cutscenes\\combat_end");
	d2_CenterForm(screen, 3);
	d2_SetForm(screen, 2);
	io_AppendText((char*) (0x7d));
	d2_SetForm(screen, 1);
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
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (self[0x7c] & 1) {
				io_AppendText((char*) (0x118e), *(unsigned short*) cut_CombatDefenderEntity, *cut_CombatAttackerEntity);
			}
			else {
				io_AppendText((char*) (0x118e), *(unsigned short*) cut_CombatDefenderEntity, *cut_CombatAttackerEntity);
			}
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
	while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased || d2_DialogButtonAction == COMBAT_END_CLOSE_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1191));
	entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
	proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT + (unsigned char) *entity;
	kind = proto->category;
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
	if (entity != 0 && (proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT + (unsigned char) *entity)->category != 0x13) {
		if (proto->category == 0x10) {
			mode = 1;
		}
		else if (proto->category == 4) {
			mode = 2;
		}
	}
	else {
		mode = 0;
	}
	io_AppendText((char*) ((int) "$7A"));
	io_AppendText((char*) (0x1193), *cut_CombatAttackerEntity, mode + 0x1125);
	d2_DrawCombatParticipants(zeile_rec = self + 0x80, 0, 0x12c);
	while (main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased || d2_DialogButtonAction == COMBAT_END_CLOSE_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_SetForm(screen, 1);
	io_AppendText((char*) ((int) "$C"));
	io_AppendText((char*) (0x1197));
	warten = 0;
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
		warten = 1;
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
			proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT + (unsigned char) *entity;
			if (proto->category == 4 || proto->category == 0x10) {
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
			char* item;
			int vermoegen;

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
			mode = (cut_RandMod(0x32) * 0.001 + 0.07) * (float) (vermoegen < 0 ? 0 : vermoegen);
			io_FormatTextBuffer(text_buf, (int) "$Z%T$A", mode);
			cm_RequestMoveCredits(
				*(int*) (cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				mode
			);
			if (aktuell != 0 && rec != 0) {
				item = gm_QueryEntities(*(int*) (aktuell + 0x14), 1, 5);
				while (item != 0) {
					n = *(int*) (item + 0xe) * ((cut_RandMod(0x14) + 0x50) * 0.01);
					if (n < 1) {
						n = 1;
					}
					sprintf(small, "%i %s$A", n, txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) item * 2]);
					strcat(text_buf, small);
					if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == cut_CombatActive) {
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (aktuell + 2),
							*(unsigned short*) item,
							n,
							gm_ActiveTownIndex,
							0
						);
					}
					mode = gm_GetSeasonPrice(*(unsigned short*) item, gm_ActiveTownIndex) * n + mode;
					item = gm_NextEntityQueryMatch();
				}
			}
			d2_SetForm(screen, 1);
			io_AppendText(text_buf);
			aktuell = gm_GetEntityTableEntry(cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += mode;
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += mode;
			}
			warten = 1;
		}
		else if (choice == 3) {
			goto reduce;
		}
		else if (choice == 0) {
			io_FormatTextBuffer(
				nachricht,
				0x11a7,
				*(unsigned short*) cut_CombatDefenderEntity,
				*(unsigned short*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(nachricht, 0);
			for (i = 0; i < 768; i++) {
				ENTITY_SLOT* person;

				person = &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
				if (person->entity_index.u16 != 0xffff && person->health.u8 != 0) {
					beruf = gm_MapEntityStatRange(person->occupation_code.u8);
					if (beruf == 0xa || beruf == 0xb || beruf == 0xc) {
						cm_RequestCopyEntityData(*(int*) (cut_CombatDefenderEntity + 4), person->entity_id.s32, 6, 1);
					}
				}
			}
		}
	}
	else if (flags & 4) {
		aktuell = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *aktuell].category == 0x13) {
			int summe;
			int spalte;
			int line;

			summe = 0;
			for (id = (int*) zeile_rec, i = 0; i < 16; i++, id++) {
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
						if (((unsigned char*) aktuell)[8] > 0) {
							int null_wert = 0;

							cm_BeginPacketFieldDelta(aktuell, *(int*) (aktuell + 4));
							cm_AppendCommandSyncField(4, 1, (int) aktuell - cm_PacketDeltaBase + 0x16c, &null_wert);
							cm_RequestChangeAttribute();
						}
						io_FormatTextBuffer(small, (int) "%T", bonus);
						if (bonus != 0) {
							d2_ShowTxt(spalte, line + 0x50, small, d2_CurrentWindowId);
						}
						summe += bonus;
					}
				}
			}
			if (summe != 0) {
				cm_RequestMoveCredits(*(int*) (cut_CombatDefenderEntity + 4), -1, gm_ActiveTownIndex, summe);
			}
			else if (gm_LocalPlayerSlot == *(unsigned short*) cut_CombatDefenderEntity) {
				io_AppendText((char*) (0x11b6));
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += summe;
			}
			warten = 1;
		}
	}
	else if (
		(flags & 2) && side == cut_CombatDefenderEntity && cut_CombatDefenderEntity[2] != 6 &&
		cut_CombatDefenderEntity[2] != 7
	) {
		if ((gm_CheckStatLevel(
				 *(unsigned short*) cut_CombatDefenderEntity,
				 gm_MapBuildingCatToGuildSlot(proto->category)
			 ) != 0 &&
			 proto->category != 0xd && proto->category != 0xc && proto->category != 0xb) ||
			(choice = (gm_RandomMod(3) & 0xffff) + 1) == 0) {
			io_FormatTextBuffer(text_teil, 0x11a4, *(unsigned short*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_teil, 0);
		}
		else if (choice == 2) {
			char* lager;
			char* item;
			int vermoegen;
			int menge;

			text_buf[0] = str_empty[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, 0x11a5, *(unsigned short*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			lager = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x2a);
			if (lager == 0) {
				lager = gm_QueryEntities(*(int*) (entity + 0x5d), 2, 6, 0, 0x116);
			}
			vermoegen = gm_AccumulateTyped2((char*) cut_CombatAttackerEntity);
			if (vermoegen >= 0x9c400) {
				vermoegen = 0x9c400;
			}
			mode = (cut_RandMod(0x32) * 0.001 + 0.07) * (float) (vermoegen < 0 ? 0 : vermoegen);
			io_FormatTextBuffer(text_buf, (int) "$Z%T$A", mode);
			cm_RequestMoveCredits(
				*(int*) (cut_CombatDefenderEntity + 4),
				*(int*) ((char*) cut_CombatAttackerEntity + 4),
				gm_ActiveTownIndex,
				mode
			);
			if (lager != 0 && rec != 0) {
				item = gm_QueryEntities(*(int*) (lager + 0x14), 1, 5);
				while (item != 0) {
					menge = *(int*) (item + 0xe) * ((cut_RandMod(0x14) + 0x50) * 0.01);
					if (menge < 1) {
						menge = 1;
					}
					sprintf(small, "%i %s$A", menge, txt_TextEntries[TXT_OBJEKT_NAMES + *(unsigned short*) item * 2]);
					strcat(text_buf, small);
					if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == cut_CombatActive) {
						cm_SendSellObjekt(
							rec->entity_id.s32,
							*(int*) (lager + 2),
							*(unsigned short*) item,
							menge,
							gm_ActiveTownIndex,
							0
						);
					}
					mode = gm_GetSeasonPrice(*(unsigned short*) item, gm_ActiveTownIndex) * menge + mode;
					item = gm_NextEntityQueryMatch();
				}
			}
			d2_SetForm(screen, 1);
			io_AppendText(text_buf);
			aktuell = gm_GetEntityTableEntry(cut_CombatDefenderEntity);
			if (aktuell != 0) {
				*(int*) (aktuell + 0x1c) += mode;
			}
			if (*(int*) (self + 0x10c) != -1) {
				aktuell = gm_StartFilteredEntitySearch(1, 1, *(int*) (self + 0x10c));
				*(int*) (aktuell + 0x4d) += mode;
			}
			warten = 1;
		}
		else if (choice == 3) {
		reduce:
			text_buf[0] = str_empty[0];
			memset(text_buf + 1, 0, 0x3ff);
			io_FormatTextBuffer(text_buf, 0x11a6, *(unsigned short*) cut_CombatDefenderEntity, entity);
			d2_ShowMessageBox(text_buf, 0);
			if (*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c) == cut_CombatActive) {
				gm_AdjustGebaeudeCondition(entity, 0x14 - cut_RandMod(0x14));
			}
		}
		else if (choice == 1) {
			io_FormatTextBuffer(
				text_teil,
				0x11a7,
				*(unsigned short*) cut_CombatDefenderEntity,
				*(unsigned short*) cut_CombatDefenderEntity
			);
			d2_ShowMessageBox(text_teil, 0);
			for (i = 0; i < 768; i++) {
				ENTITY_SLOT* person;

				person = &((ENTITY_SLOT*) gm_EntitySlotTable)[i];
				if (person->entity_index.u16 != 0xffff && person->health.u8 != 0) {
					beruf = gm_MapEntityStatRange(person->occupation_code.u8);
					if (beruf == 0xa || beruf == 0xb || beruf == 0xc) {
						cm_RequestCopyEntityData(*(int*) (cut_CombatDefenderEntity + 4), person->entity_id.s32, 6, 1);
					}
				}
			}
		}
	}
	while (warten != 0 && main_RunFrameLoop(d2_ShowCombatEndCutscene, 0x7d6c6) != 0) {
		if (io_RightButtonReleased || d2_DialogButtonAction == COMBAT_END_CLOSE_ACTION) {
			d2_DialogCloseRequested = 1;
		}
	}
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
