#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char gm_CityDisplayNames[];
extern char gm_GameTime[];
extern char str_SPECIAL_TITEL[];
extern char str_SPECIAL_TITEL_ANDERE[];
extern char str_FanfarePositivHeldenhaftKurz[];
extern char str_VERLEIHUNG_BUERGERRECHT[];
extern char str_TITEL_MAENNLICH[];
extern char str_TITEL_WEIBLICH[];
extern char str_FanfarePositivHeldenhaftLang[];
extern char str_FanfarePositivHeldenhaftMittel[];
extern char str_VERLEIHUNG_TITEL[];
extern char str_VERLEIHUNG_TITEL_ERHALTEN_HS_02[];
extern char str_VERLEIHUNG_BUERGERRECHT_KONKURENT[];
extern char str_VERLEIHUNG_TITEL_KONKURENT[];
extern char str_VERLEIHUNG_TITEL_FB_HS_02[];
extern char str_VERLEIHUNG_TITEL_FB_HS_03[];
extern char str_VERLEIHUNG_TITEL_FB_HS_04[];
extern char str_MausclickLinks_s_01[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char d2_UiActionModalActive;
#ifdef REBREW_GOLD
extern char gm_InWorldHud;
#endif
extern int tp_d2_ActiveHudSlot;
#include "Develop/DieGildeAddOn/game/entity_record.h"
int gm_CompareGameTime(char* first_time, char* second_time);
char* gm_LookupEntityRecordById(int);
void d2_CreateActionPopupSlot(char*, int, int, char*, int);
void he_FreeAction(char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, char*);
void cm_RequestChangeAttribute(void);
void d3snd_QueueSound(int, int, char*, int, int);
int io_AppendText(char*, ...);
/* ADDRESS: GOLDTL 0x00554f00 */
/* ADDRESS: GOLDDETL 0x0053b2b0 */
/* ADDRESS: GOLDDE 0x0054cc50 */
/* ADDRESS: GOLD 0x0054cea0 */
void he_RunTitleGrantEvent(char* obj)
{
	ENTITY_RECORD_VIEW* p;
	char* h;
	ENTITY_RECORD_VIEW* rec;
	char* name;
	int title;

	rec = &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) obj)->house];
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) obj)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	name = obj + 0x52;
	if (gm_CompareGameTime(name, gm_GameTime) == 1) {
		return;
	}
	p = (ENTITY_RECORD_VIEW*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b0);
	if (((HE_ACTION_RECORD*) obj)->action_state == -2 || ((HE_ACTION_RECORD*) obj)->action_state == -1 ||
		rec->entity_index == 0xffff || p == 0) {
		if (*(int*) (obj + 0x74) != 0) {
			d2_CloseActionPopup(obj);
		}
		he_FreeAction(obj);
		return;
	}
	switch (((HE_ACTION_RECORD*) obj)->action_state) {
	case 0:
		if (*(char**) (obj + 0x74) == 0) {
			if (p == rec) {
				d2_CreateActionPopupSlot(obj, 0, 0, str_SPECIAL_TITEL, 0x5fd);
			}
			else {
				d2_CreateActionPopupSlot(obj, 0, 0, str_SPECIAL_TITEL_ANDERE, 0x5fe);
			}
		}

		h = *(char**) (obj + 0x74);
		if (h == 0) {
			he_FreeAction(obj);
			return;
		}
		d2_CenterDialogWindows(*(int*) (h + 8));
		d2_SetForm(*(int*) (*(char**) (obj + 0x74) + 8), 1);
		if (p == rec) {
			if (((HE_ACTION_RECORD*) obj)->f_b4.s32 == 0) {
				cm_BeginPacketFieldDelta((char*) p, p->entity_id);
				cm_AppendPacketFieldDelta(1, 1, 0xd, obj + 0xac);
				cm_RequestChangeAttribute();
				((HE_ACTION_RECORD*) obj)->f_b4.s32 = 1;
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
				io_AppendText((char*) (0x42a3), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				io_AppendText((char*) (0x42a1), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				io_AppendText((char*) (0x429f), name);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] != 2) {
				io_AppendText(
					(char*) (0x1617),
					&gm_CityDisplayNames[gm_ActiveTownIndex * 0x2f4],
					name,
					p->entity_index,
					(p->gender == 0) ? (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x114)
									 : (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x11e)
				);
			}
			else {
				if (p->gender == 0) {
					title = 0x116;
				}
				else {
					title = 0x120;
				}
				io_AppendText(
					(char*) (0x1618),
					&gm_CityDisplayNames[gm_ActiveTownIndex * 0x2f4],
					name,
					p->entity_index,
					title
				);
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 2) {
				d3snd_QueueSound(-7, 0, str_FanfarePositivHeldenhaftKurz, 0, 0x64);
				d3snd_QueueSound(-8, 0, str_VERLEIHUNG_BUERGERRECHT, 0, 0xfa);
				d3snd_QueueSound(
					-8,
					0,
					(p->gender == 0) ? str_TITEL_MAENNLICH : str_TITEL_WEIBLICH,
					((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
					0x64
				);
				d3snd_QueueSound(-7, 0, str_MausclickLinks_s_01, -1, 0);
			}
			else {
				if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] <= 3) {
					d3snd_QueueSound(-7, 0, str_FanfarePositivHeldenhaftKurz, 0, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 6) {
					d3snd_QueueSound(-7, 0, str_FanfarePositivHeldenhaftMittel, 0, 0x64);
				}
				else {
					d3snd_QueueSound(-7, 0, str_FanfarePositivHeldenhaftLang, 0, 0x64);
				}
				if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 7) {
					d3snd_QueueSound(-8, 0, str_VERLEIHUNG_TITEL, 0, 0xfa);
					d3snd_QueueSound(
						-8,
						0,
						(p->gender == 0) ? str_TITEL_MAENNLICH : str_TITEL_WEIBLICH,
						((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
						0x64
					);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
					d3snd_QueueSound(-7, 0, str_VERLEIHUNG_TITEL_ERHALTEN_HS_02, -1, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
					d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_03", -1, 0x64);
				}
				else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
					d3snd_QueueSound(-7, 0, "_VERLEIHUNG_TITEL_ERHALTEN_HS_04", -1, 0x64);
				}
				d3snd_QueueSound(-7, 0, str_MausclickLinks_s_01, -1, 0);
			}
		}
		else {
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
				if (p->gender == 0) {
					title = 0x11d;
				}
				else {
					title = 0x127;
				}
				io_AppendText((char*) (0x42a4), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				if (p->gender == 0) {
					title = 0x11c;
				}
				else {
					title = 0x126;
				}
				io_AppendText((char*) (0x42a2), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				if (p->gender == 0) {
					title = 0x11b;
				}
				else {
					title = 0x125;
				}
				io_AppendText((char*) (0x42a0), p->entity_index, title, p->entity_index);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] != 2) {
				io_AppendText(
					(char*) (0x161a),
					p->entity_index,
					p->entity_index,
					(p->gender == 0) ? (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x114)
									 : (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] + 0x11e),
					p->entity_index
				);
			}
			else {
				io_AppendText((char*) (0x161b), p->entity_index);
			}
			if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 2) {
				d3snd_QueueSound(-8, 0, str_VERLEIHUNG_BUERGERRECHT_KONKURENT, 0, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] < 7) {
				d3snd_QueueSound(-8, 0, str_VERLEIHUNG_TITEL_KONKURENT, 0, 0x64);
				d3snd_QueueSound(
					-8,
					0,
					(p->gender == 0) ? str_TITEL_MAENNLICH : str_TITEL_WEIBLICH,
					((HE_ACTION_RECORD*) obj)->f_ac.u8[0],
					0x64
				);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 7) {
				d3snd_QueueSound(-7, 0, str_VERLEIHUNG_TITEL_FB_HS_02, -1, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 8) {
				d3snd_QueueSound(-7, 0, str_VERLEIHUNG_TITEL_FB_HS_03, -1, 0x64);
			}
			else if (((HE_ACTION_RECORD*) obj)->f_ac.u8[0] == 9) {
				d3snd_QueueSound(-7, 0, str_VERLEIHUNG_TITEL_FB_HS_04, -1, 0x64);
			}
		}

		d2_SetForm(*(int*) (*(char**) (obj + 0x74) + 8), 2);
		io_AppendText((char*) (0x161c));
		((HE_ACTION_RECORD*) obj)->action_state = 1;
		break;
	case 1:
		h = *(char**) (obj + 0x74);
		if (h == 0) {
			((HE_ACTION_RECORD*) obj)->action_state = 0;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (h + 8) && d2_UiActionModalActive == 0) {
			return;
		}
#if defined(REBREW_GOLD)
		if (d2_DialogButtonAction == 0) {
#else
		if (d2_DialogButtonAction == 2) {
#endif
			d2_CloseActionPopup(obj);
			he_FreeAction(obj);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != (int) h) {
			return;
		}
		d2_UiActionModalActive = 0;
		d2_CloseActionPopup(obj);
		he_FreeAction(obj);
		break;
	}
}
