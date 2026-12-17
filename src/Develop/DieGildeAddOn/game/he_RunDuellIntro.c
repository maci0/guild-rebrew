#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct {
	char* e;
	int tile;
	int bar;
	char pad0c[0x2c];
} DUELL_PERSON_SLOT;

typedef struct {
	char pad0[0x5c];
	int f5c;
	char pad60[0x1d0 - 0x60];
	int f1d0;
	char pad1d4[0x2f0 - 0x1d4];
	char* owner;
} DUELL_TILE_VIEW;

extern pos14_7f4c00 gm_GameTime;
extern char* d2_CurrentWindow;
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char* d3snd_SystemSampleBank;

int he_StartHandlungSearch(int, int, int);
char* gm_LookupEntityRecordById(int);
int gm_CompareGameTime(void* first_time, void* second_time);
void he_DeclineDuell(char*, char*, unsigned char*);
void he_AcceptDuell(char*, char*, char*);
void d2_CloseActionPopup(char*);
void he_FreeAction(char*);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void sb_PlayVoice(char*, char*, int, int, int, int, int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
void gm_AddTime(char*, int, int, int);
int d2_BuildPersonStatusDesc(DUELL_PERSON_SLOT*);
void cm_SendSetHE(int, void*);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(                                                                                                           \
	REBREW_GOLD                                                                                                        \
) /* Gold twin GOLD 0x547680: D2_CONTROL stride 0x2ec, offsets 0x4c/0x1c0/0x2e8 at 0x54784e..0x547898 */
typedef struct {
	unsigned char pad_000[0x4c];
	int value_05c;
	unsigned char pad_050[0x1c0 - 0x50];
	int flags_1d0;
	unsigned char pad_1c4[0x2e8 - 0x1c4];
	void* associated_object;
} D2_CONTROL_TL;
#endif
#if defined(REBREW_GOLD)
#define DUELL_ACCEPT_BUTTON 0
#define DUELL_WINDOW_WIDTH (*(short*) (d2_CurrentWindow + 8))
#else
#define DUELL_ACCEPT_BUTTON 2
#define DUELL_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#endif
/* ADDRESS: GOLDTL 0x0054f600 */
/* ADDRESS: GOLDDETL 0x00535aa0 */
void he_RunDuellIntro(char* o)
{
	char* duel_action;
	char* first_duelist;
	char* second_duelist;
	DUELL_PERSON_SLOT s;
	int state;

	second_duelist = 0;
	first_duelist = 0;
	duel_action = (char*) he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (duel_action != 0) {
		second_duelist = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
		first_duelist = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_ac.s32);
	}
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state != -1 && state != -2 && duel_action != 0 && second_duelist != 0 && first_duelist != 0) {
		switch (state) {
		case 1:
			if (gm_CompareGameTime(&gm_GameTime, o + 0x52) > 0) {
				he_DeclineDuell(duel_action, first_duelist, (unsigned char*) second_duelist);
				d2_CloseActionPopup(o);
				he_FreeAction(o);
				return;
			}
			if (he_ActivePromptActorId != *(int*) (*(int*) (o + 0x74) + 8)) {
				return;
			}
			if (d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == DUELL_ACCEPT_BUTTON) {
				he_AcceptDuell(duel_action, first_duelist, second_duelist);
			}
			else if (d2_DialogButtonAction == 1) {
				he_DeclineDuell(duel_action, first_duelist, (unsigned char*) second_duelist);
			}
			d2_CloseActionPopup(o);
			he_FreeAction(o);
			return;
		case 0:
			d2_CreateActionPopupSlot(o, 0, 0, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00", 0x5ec);
			if (*(int*) (o + 0x74) != 0) {
				if (gm_InWorldHud != 2) {
					sb_PlayVoice(d3snd_SystemSampleBank, "NeueMessage_s_01", 1, 0x3f, 0x7f, 0, 0);
				}
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 1);
				io_AppendText((char*) (0x1d6c));
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
				s.e = first_duelist;
				if (d2_BuildPersonStatusDesc(&s) != 0) {
					d2_DrawPersonTile(DUELL_WINDOW_WIDTH / 2 - 0x28, 0, d2_CurrentWindowId, &s);
					((D2_CONTROL_TL*) d2_Controls)[s.tile].value_05c = 1;
					((D2_CONTROL_TL*) d2_Controls)[s.tile].flags_1d0 = 3;
					((D2_CONTROL_TL*) d2_Controls)[s.tile].associated_object = s.e;
				}
				d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 3);
				io_AppendText(
					(char*) (0x1d6b),
					(int) ((HE_ACTION_RECORD*) duel_action)->f_b4.u16,
					(int) ((ENTITY_SLOT*) first_duelist)->entity_index.u16,
					(int) *(unsigned short*) (duel_action + 0xb6),
					(int) ((ENTITY_SLOT*) first_duelist)->entity_index.u16
				);
				*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
				*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
				gm_AddTime(o + 0x52, 2, 0, 0);
				(((HE_ACTION_RECORD*) o)->action_state)++;
				return;
			}
			break;
		default:
			return;
		}
	}
	else {
		if (*(int*) (o + 0x74) != 0) {
			d2_CloseActionPopup(o);
		}
		if (duel_action != 0) {
			*(pos14_7f4c00*) (duel_action + 0x52) = gm_GameTime;
			cm_SendSetHE(-1, duel_action);
		}
	}
	he_FreeAction(o);
}
