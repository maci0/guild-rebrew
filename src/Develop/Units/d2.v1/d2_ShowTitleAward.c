#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
extern int gm_GameTime;
extern char d2_UiActionModalActive;
extern int tp_d2_ActiveHudSlot;

int d2_CreateActionPopupSlot(char*, short, short, char*, int);
void d2_CloseActionPopup(char*);
void he_FreeAction(char*);
char* gm_LookupEntityRecordById(int);
int* d3snd_QueueSound(int, int, char*, int, int);
void d2_CenterTopLevelWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int gm_CompareGameTime(void* first_time, void* second_time);
/* ADDRESS: GOLD 0x00552ef0 */
void d2_ShowTitleAward(char* o)
{
	unsigned short* slot;
	char* g;
	char buf[0x200];
	int state;
	int st;
	int code;
	int kind;
	int end;
	int id;
	char sex;

	slot = (unsigned short*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) o)->house]);
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) o)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_CompareGameTime(o + 0x52, &gm_GameTime) == 1) {
		return;
	}
	g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_bc);
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state == -2 || state == -1 || *slot == 0xffff || g == 0) {
		if (*(int*) (o + 0x74)) {
			d2_CloseActionPopup(o);
		}
		he_FreeAction(o);
		return;
	}
	switch (state) {
	case 0:
		break;
	case 1:
		id = *(int*) (o + 0x74);
		if (id == 0) {
			((HE_ACTION_RECORD*) o)->action_state = 0;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (id + 8) && d2_UiActionModalActive == 0) {
			return;
		}
		if (d2_DialogButtonAction == 0) {
			d2_CloseActionPopup(o);
			he_FreeAction(o);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != id) {
			return;
		}
		d2_UiActionModalActive = 0;
		d2_CloseActionPopup(o);
		he_FreeAction(o);
		return;
	default:
		return;
	}
	if (*(int*) (o + 0x74) == 0) {
		if (g == (char*) slot) {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL", 0x5fd);
		}
		else {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL_ANDERE", 0x5fe);
		}
	}
	if (*(int*) (o + 0x74) == 0) {
		he_FreeAction(o);
		return;
	}
	d2_CenterTopLevelWindows(*(int*) (*(int*) (o + 0x74) + 8));
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 1);
	if (g == (char*) slot) {
		kind = 0;
		if (g[0xd] == 9) {
			sex = g[9];
			code = 0x42a9;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_02");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_02");
			}
		}
		else if (g[0xd] == 8) {
			sex = g[9];
			code = 0x42a7;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_01");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_01");
			}
		}
		else {
			sex = g[9];
			code = 0x42a5;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_00");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_00");
			}
		}
		if (sex == 1) {
			code += 1;
		}
		d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftLang", 0, 100);
		d3snd_QueueSound(-7, 0, buf, 0, 100);
		if (((HE_ACTION_RECORD*) o)->f_c0 == 0x25) {
			kind = 0x42ab;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_00");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_00");
			}
		}
		else if (((HE_ACTION_RECORD*) o)->f_c0 == 0x24) {
			kind = 0x42af;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_02");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_02");
			}
		}
		else if (((HE_ACTION_RECORD*) o)->f_c0 == 0x23) {
			kind = 0x42ad;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_01");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_01");
			}
		}
		d3snd_QueueSound(-7, 0, buf, 0, 100);
		d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
		if (g[9] == 0) {
			end = 0x253;
		}
		else {
			end = ((HE_ACTION_RECORD*) o)->f_c0 + 0x27b;
		}
		io_AppendText((char*) (kind), code, (int) (o + 0xac), end);
	}
	else {
		st = ((HE_ACTION_RECORD*) o)->f_c0;
		kind = 0;
		if (st == 0x25) {
			kind = 0x42ac;
		}
		else if (st == 0x24) {
			kind = 0x42b0;
		}
		else if (st == 0x23) {
			kind = 0x42ae;
		}
		if (g[9] == 0) {
			end = 0x253;
		}
		else {
			end = st + 0x27b;
		}
		io_AppendText((char*) (kind), ((ENTITY_SLOT*) g)->entity_index.u16, end);
	}
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
	io_AppendText((char*) (0x161c));
	((HE_ACTION_RECORD*) o)->action_state = 1;
}
#else
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
extern int gm_GameTime;
extern char d2_UiActionModalActive;
extern int tp_d2_ActiveHudSlot;

int d2_CreateActionPopupSlot(char*, short, short, char*, int);
void he_FreeAction(char*);
char* gm_LookupEntityRecordById(int);
int* d3snd_QueueSound(int, int, char*, int, int);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int gm_CompareGameTime(void* first_time, void* second_time);

/* ADDRESS: GOLDTL 0x0055b020 */
/* ADDRESS: GOLDDETL 0x005412d0 */
void d2_ShowTitleAward(char* o)
{
	unsigned short* slot;
	char* g;
	char buf[0x200];
	int state;
	int st;
	int code;
	int kind;
	int end;
	int id;
	char sex;

	slot = (unsigned short*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) o)->house]);
	if (gm_LocalPlayerSlot != ((HE_ACTION_RECORD*) o)->house) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_CompareGameTime(o + 0x52, &gm_GameTime) == 1) {
		return;
	}
	g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_bc);
	state = ((HE_ACTION_RECORD*) o)->action_state;
	if (state == -2 || state == -1 || *slot == 0xffff || g == 0) {
		if (*(int*) (o + 0x74)) {
			d2_CloseActionPopup(o);
		}
		he_FreeAction(o);
		return;
	}
	switch (state) {
	case 0:
		break;
	case 1:
		id = *(int*) (o + 0x74);
		if (id == 0) {
			((HE_ACTION_RECORD*) o)->action_state = 0;
			return;
		}
		if (he_ActivePromptActorId != *(int*) (id + 8) && d2_UiActionModalActive == 0) {
			return;
		}
		if (d2_DialogButtonAction == 2) {
			d2_CloseActionPopup(o);
			he_FreeAction(o);
			return;
		}
		if (d2_UiActionModalActive == 0) {
			return;
		}
		if (tp_d2_ActiveHudSlot != id) {
			return;
		}
		d2_UiActionModalActive = 0;
		d2_CloseActionPopup(o);
		he_FreeAction(o);
		return;
	default:
		return;
	}
	if (*(int*) (o + 0x74) == 0) {
		if (g == (char*) slot) {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL", 0x5fd);
		}
		else {
			d2_CreateActionPopupSlot(o, 0, 0, "SPECIAL\\TITEL_ANDERE", 0x5fe);
		}
	}
	if (*(int*) (o + 0x74) == 0) {
		he_FreeAction(o);
		return;
	}
	d2_CenterDialogWindows(*(int*) (*(int*) (o + 0x74) + 8));
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 1);
	if (g == (char*) slot) {
		kind = 0;
		if (g[0xd] == 9) {
			sex = g[9];
			code = 0x42a9;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_02");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_02");
			}
		}
		else if (g[0xd] == 8) {
			sex = g[9];
			code = 0x42a7;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_01");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_01");
			}
		}
		else {
			sex = g[9];
			code = 0x42a5;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_W_00");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_ANREDE_HS_M_00");
			}
		}
		if (sex == 1) {
			code += 1;
		}
		d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftLang", 0, 100);
		d3snd_QueueSound(-7, 0, buf, 0, 100);
		if (((HE_ACTION_RECORD*) o)->f_c0 == 0x25) {
			kind = 0x42ab;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_00");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_00");
			}
		}
		else if (((HE_ACTION_RECORD*) o)->f_c0 == 0x24) {
			kind = 0x42af;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_02");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_02");
			}
		}
		else if (((HE_ACTION_RECORD*) o)->f_c0 == 0x23) {
			kind = 0x42ad;
			if (g[9] == 1) {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_WEIBLICH_HS_01");
			}
			else {
				strcpy(buf, "_VERLEIHUNG_REICHSAMT_MAENNLICH_HS_01");
			}
		}
		d3snd_QueueSound(-7, 0, buf, 0, 100);
		d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
		if (g[9] == 0) {
			end = 0x253;
		}
		else {
			end = ((HE_ACTION_RECORD*) o)->f_c0 + 0x27b;
		}
		io_AppendText((char*) (kind), code, (int) (o + 0xac), end);
	}
	else {
		st = ((HE_ACTION_RECORD*) o)->f_c0;
		kind = 0;
		if (st == 0x25) {
			kind = 0x42ac;
		}
		else if (st == 0x24) {
			kind = 0x42b0;
		}
		else if (st == 0x23) {
			kind = 0x42ae;
		}
		if (g[9] == 0) {
			end = 0x253;
		}
		else {
			end = st + 0x27b;
		}
		io_AppendText((char*) (kind), ((ENTITY_SLOT*) g)->entity_index.u16, end);
	}
	d2_SetForm(*(int*) (*(int*) (o + 0x74) + 8), 2);
	io_AppendText((char*) (0x161c));
	((HE_ACTION_RECORD*) o)->action_state = 1;
}
#endif
