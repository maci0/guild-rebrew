#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
extern char gm_GameTime[];
/* panel/slot record edited by this handler */
typedef struct {
	char p0[8];
	unsigned short id;
	char pa[0x48];
	char name[0x1a];
	char p6c[4];
	int state;
	char* handle;
	char p78[0x34];
	unsigned char kind;
	char paf[1];
	int sub;
	int base;
} Panel;

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char d2_UiActionModalActive;
extern int tp_d2_ActiveHudSlot;

int gm_CompareGameTime(char* first_time, char* second_time);
void d2_CloseActionPopup(Panel* p);
void he_FreeAction(Panel* p);
void d2_CreateActionPopupSlot(Panel* p, int a1, int a2, char* fmt, int a4);
void d2_CenterDialogWindows(int dlg);
void d2_SetForm(int dlg, int window_index);
int io_AppendText(char*, ...);
void d3snd_QueueSound(int code, int bank, char* fmt, int variation, int delay);

#ifdef REBREW_GOLD
#define TALENT_DLG_CLOSE_ACTION 0
#else
#define TALENT_DLG_CLOSE_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x00555a80 */
/* ADDRESS: GOLDDETL 0x0053be30 */
/* ADDRESS: GOLDDE 0x0054d7d0 */
void d2_HandleTalentLevelDialog(Panel* p)
{
	ENTITY_RECORD* rec;
	int id;
	int v;

	id = p->id;
	rec = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[id]);
	if (gm_LocalPlayerSlot != p->id) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (gm_CompareGameTime(p->name, (char*) &gm_GameTime) == 1) {
		return;
	}
	if (p->state == -2 || p->state == -1) {
		goto update;
	}
	if (rec->entity_index == 0xffff) {
		goto update;
	}
	switch (p->state) {
	case 0:
		goto open;
	case 1:
		break;
	default:
		return;
	}
	if (p->handle == 0) {
		p->state = 0;
		return;
	}
	if ((he_ActivePromptActorId != *(int*) (p->handle + 8) && d2_UiActionModalActive == 0) &&
		d2_DialogButtonAction == -1) {
		return;
	}
	if (d2_DialogButtonAction == TALENT_DLG_CLOSE_ACTION) {
		d2_CloseActionPopup(p);
		he_FreeAction(p);
		return;
	}
	if (d2_UiActionModalActive == 0) {
		return;
	}
	if (tp_d2_ActiveHudSlot != (int) p->handle) {
		return;
	}
	d2_UiActionModalActive = 0;
	d2_CloseActionPopup(p);
	he_FreeAction(p);
	return;
open:
	if (p->handle == 0) {
		d2_CreateActionPopupSlot(p, 0, 0, "SPECIAL\\TALENT_STUFE", 0x5ec);
	}
	if (p->handle == 0) {
		he_FreeAction(p);
		return;
	}
	d2_CenterDialogWindows(*(int*) (p->handle + 8));
	d2_SetForm(*(int*) (p->handle + 8), 1);
	io_AppendText((char*) (0x16c8));
	v = p->base + (int) p->kind * 6 + 0x16c9;
	io_AppendText((char*) (v));
	d3snd_QueueSound(-7, 0, "FanfarePositivHeldenhaftKurz", 0, 0x64);
	d3snd_QueueSound(-8, 0, "_TALENT_MAIN", p->base + (int) p->kind * 6, 0xfa);
	if (p->sub < 6) {
		io_AppendText((char*) (p->sub + 0x16e6));
		d3snd_QueueSound(-8, 0, "_TALENT_STUFE", p->sub - 1, 0x64);
	}
	else {
		io_AppendText((char*) ((int) p->kind + 0x16ec));
		d3snd_QueueSound(-8, 0, "_TALENT_MAX", p->kind, 0x64);
	}
	d3snd_QueueSound(-7, 0, "MausclickLinks_s_01", -1, 0);
	d2_SetForm(*(int*) (p->handle + 8), 2);
	io_AppendText((char*) (0x16f1));
	p->state = 1;
	return;
update:
	if (p->handle != 0) {
		d2_CloseActionPopup(p);
	}
	he_FreeAction(p);
}
