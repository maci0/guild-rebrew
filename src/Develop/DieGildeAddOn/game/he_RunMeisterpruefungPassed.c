#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_CityDisplayNames[];
extern char gm_EntitySlotTableEnd[];
extern char gm_GameTime[];
extern int he_ActivePromptActorId;
extern char d2_UiActionModalActive;
extern unsigned char** tp_d2_ActiveHudSlot;
#include "Develop/DieGildeAddOn/game/game_player.h"

#include <stdio.h>
extern char gm_InWorldHud;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"

int gm_CompareGameTime(void* first_time, void* second_time);
int gm_LookupEntityRecordById(int);
void d2_CreateActionPopupSlot(char*, int, int, char*, int);
void he_FreeAction(char*);
void d2_SetForm(int, int);
void d2_CenterDialogWindows(int);
int io_AppendText(char*, ...);
void cm_RequestSetEntityLevel(int, int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void d3snd_QueueSound(int, int, char*, int, int);
void d2_CloseActionPopup(int);

#if defined(REBREW_GOLD)
#define PASSED_ACCEPT_ACTION 0
#else
#define PASSED_ACCEPT_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x00565350 */
/* ADDRESS: GOLDDETL 0x0054b4a0 */
void he_RunMeisterpruefungPassed(int action)
{
	ENTITY_SLOT* ent;
	char* p;
	int* slot;
	char buf[1024];
	char name[64];
	int x;
	int y;
	int z;
	char kind;
	int profession_names_bank;
	int statIndex;
	int exam_passed_bank;
	int building_names_bank;
	int guild_signature_bank;

	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) action)->house) {
		return;
	}
	if (!gm_InWorldHud) {
		return;
	}
	if (0 < gm_CompareGameTime((void*) (action + 0x44), (void*) &gm_GameTime)) {
		return;
	}
	if (!*(unsigned char*) (action + 0xb1)) {
		profession_names_bank = gm_LookupEntityRecordById(*(unsigned int*) (action + 0xac));
		if (profession_names_bank) {
			*(unsigned char*) (action + 0xb0) = *(char*) (profession_names_bank + 0x164);
			*(unsigned char*) (action + 0xb1) = *(char*) (profession_names_bank + 0x164) - 1;
		}
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		d2_CreateActionPopupSlot((char*) action, 0, 0, "Berufe\\Meisterpruefung_BESTANDEN", 0x5ec);
		if (!*(int*) (action + 0x74)) {
			he_FreeAction((char*) action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
		d2_CenterDialogWindows(*(int*) (*(int*) (action + 0x74) + 8));
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(unsigned int*) (action + 0xac));
		y = ent->gender.u8 ? 0x18f : 0x130;
		x = gm_MapEntityStatRange(*(unsigned char*) (action + 0xb0));
		z = gm_GetOppositeStatIndex(*(unsigned char*) (action + 0xb0)) + 1;
		d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 1);
		io_AppendText(
			(char*) (0x15c3),
			gm_ActiveTownIndex * 0x2f4 + (int) &gm_CityDisplayNames,
			(int) &gm_GameTime,
			*(unsigned char*) (action + 0xb1) + y,
			(int) ((float) ((z - 1) * 0.5) + (3 * x + 0x155a)),
			x + 0x158a
		);
		cm_RequestSetEntityLevel(ent->entity_id.s32, *(unsigned char*) (action + 0xb1));
		kind = ent->entity_state.c;
		if (kind == 6 || kind == 7 || kind == 5) {
			io_FormatTextBuffer(
				buf,
				0x1c1f,
				ent->entity_index.u16,
				*(unsigned char*) (action + 0xb0) + y,
				*(unsigned char*) (action + 0xb1) + y
			);
			p = (char*) &gm_EntityIdField;
			do {
				kind = *(p - 2);
				if ((kind == 6 || kind == 7) && *(int*) p != ent->entity_id.s32) {
					he_PostEntityMessage(*(int*) p, -1, buf, 0, 0x5fe, 0);
				}
			} while (p += 0x21c, (int) p < (int) &gm_EntitySlotTableEnd);
			ent->f_1c8.u32 &= 0x7fffffff;
		}
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 1:
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(unsigned int*) (action + 0xac));
		x = gm_MapEntityStatRange(*(unsigned char*) (action + 0xb0));
		statIndex = gm_GetOppositeStatIndex(*(unsigned char*) (action + 0xb0)) + 1;
		sprintf(name, "brk_%02i", x);
		exam_passed_bank = (int) sb_FindBankByName((int) "BERUF_BESTANDEN");
		if (x > 12) {
			if (!ent->gender.c) {
				profession_names_bank = (int) sb_FindBankByName((int) "ADDON_BERUF_LISTE_MAENNLICH");
			}
			else {
				profession_names_bank = (int) sb_FindBankByName((int) "ADDON_BERUF_LISTE_WEIBLICH");
			}
			building_names_bank = (int) sb_FindBankByName((int) "ADDON_GEBAEUDE_LISTE");
			guild_signature_bank = (int) sb_FindBankByName((int) "ADDON_BERUFE_VEREINIGUNG_UNTERSCHRIFT");
		}
		else {
			if (!ent->gender.c) {
				profession_names_bank = (int) sb_FindBankByName((int) "BERUF_LISTE_MAENNLICH");
			}
			else {
				profession_names_bank = (int) sb_FindBankByName((int) "BERUF_LISTE_WEIBLICH");
			}
			building_names_bank = (int) sb_FindBankByName((int) "GEBAEUDE_LISTE");
			guild_signature_bank = (int) sb_FindBankByName((int) "BERUFE_VEREINIGUNG_UNTERSCHRIFT");
		}
		if (statIndex < 3) {
			d3snd_QueueSound(-7, 0, "FanfarePositivKurz", -1, 0);
		}
		else if (statIndex < 5) {
			d3snd_QueueSound(-7, 0, "FanfarePositivMittel", -1, 0);
		}
		else {
			d3snd_QueueSound(-7, 0, "FanfarePositivLang", -1, 0);
		}
		d3snd_QueueSound(-6, exam_passed_bank, "SELBST", 1, 0);
		d3snd_QueueSound(-8, profession_names_bank, name, statIndex - 2, 0);
		d3snd_QueueSound(-6, exam_passed_bank, "SELBST", 0, 0);
		statIndex--;
		d3snd_QueueSound(-8, building_names_bank, name, (3.0 - ((double) statIndex + 1.0) * 0.5), 0);
		d3snd_QueueSound(-6, exam_passed_bank, "GEZEICHNET", -1, 0);
		d3snd_QueueSound(-8, guild_signature_bank, "_BERUFE_VEREINIGUNG_UNTERSCHRIFT", x > 12 ? x - 13 : x - 1, 0);
		d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
		((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
		return;
	case 2:
		break;
	case 0xfffffffe:
	case 0xffffffff:
		d2_CloseActionPopup(action);
		he_FreeAction((char*) action);
		return;
	default:
		return;
	}
	slot = (int*) *(int*) (action + 0x74);
	if (!slot) {
		*(unsigned int*) (action + 0x70) = 0;
		return;
	}
	if (he_ActivePromptActorId != slot[2]) {
		if (!d2_UiActionModalActive) {
			return;
		}
		if ((int) tp_d2_ActiveHudSlot != (int) slot) {
			return;
		}
	}
	if (d2_DialogButtonAction == -1) {
		if (!d2_UiActionModalActive) {
			return;
		}
		if ((int) tp_d2_ActiveHudSlot != (int) slot) {
			return;
		}
	}
	else {
		if (d2_DialogButtonAction == PASSED_ACCEPT_ACTION) {
			d2_CloseActionPopup(action);
			he_FreeAction((char*) action);
			return;
		}
		if (d2_DialogButtonAction == 1) {
			d2_CloseActionPopup(action);
			he_FreeAction((char*) action);
			d2_UiActionModalActive = 0;
			return;
		}
	}
	if (!d2_UiActionModalActive) {
		return;
	}
	d2_CloseActionPopup(action);
	he_FreeAction((char*) action);
	d2_UiActionModalActive = 0;
}
