/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct Ent {
	unsigned short id;
	unsigned char kind;
} Ent;

typedef struct Party {
	char pad0[0x30];
	unsigned char count;
	char pad31[3];
	int ids[1];
} Party;

typedef struct Obj {
	char pad0[0x88];
	int owner;
} Obj;

typedef struct Unit {
	char pad0[0x184];
	Obj* obj;
} Unit;

typedef struct Slot {
	char pad0[0x35c];
} Slot;
/* SIZE 0x35c */

typedef struct Game {
	int pad0;
	int player;
} Game;

/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"
/* clang-format on */
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */
extern char str_empty[];
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
extern int cut_CombatCancelledEntity;
extern int cut_CombatResolved;
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(int n);
void d2_InitCombatHud(int);
/* clang-format off */
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
/* clang-format on */
int main_RunFrameLoop(void*, int);
void ch_SetAnimationPaused(Obj*, int);
void d2_ShowStatusBanner(char*);
void d2_UpdateCombatFrame(int);
Ent* gm_LookupEntityRecordById(int);
void gm_UpdateTaskProgress(Slot*);

/* ADDRESS: GOLD 0x004d88c0 */
/* ADDRESS: GOLDDETL 0x004c6c10 */
/* ADDRESS: GOLDDE 0x004d88c0 */
void cut_RunTacticalCombat(int arg)
{
	unsigned int last;
	int r;
	Ent* e;
	int id;
	int i;

	last = (unsigned int) tb_TimerTicks - 0x15e;
	r = gm_RandomMod(100);
	cut_RefreshCombatContextCharacters();
	d2_InitCombatHud(arg);
	tp_cut_CombatAmbientTrack = 0;
	if (r < 0x32) {
		tp_cut_CombatAmbientTrack = msx_StartAmbientTrack("Athmos\\Kampfathmo_1.mp3", 0xb);
	}
	else {
		tp_cut_CombatAmbientTrack = msx_StartAmbientTrack("Athmos\\Kampfathmo_2.mp3", 0xb);
	}
	cut_TacticalCombatPaused = 0;
	while (main_RunFrameLoop(cut_RunTacticalCombat, 0xfd6c6) != 0) {
		if (cut_CombatResolved != 0) {
			break;
		}
		if (((*(int*) &gm_ClientModeFlags) & 4) == 0 && io_LastKeyScancode == 0x39) {
			cut_TacticalCombatPaused = cut_TacticalCombatPaused == 0;
			for (i = 0; i < 0x20; i++) {
				if (((Unit**) ch_ContextCharacters)[i] != 0 &&
					((Unit**) ch_ContextCharacters)[i]->obj->owner == d3_ActiveScene) {
					ch_SetAnimationPaused(((Unit**) ch_ContextCharacters)[i]->obj, cut_TacticalCombatPaused);
				}
			}
			d2_ShowStatusBanner(&(*str_empty));
		}
		if (cut_TacticalCombatPaused != 0) {
			d2_ShowStatusBanner(txt_TextEntries[4397]);
		}
		else {
			d2_UpdateCombatFrame(arg);
		}
		if (cut_CombatCancelledEntity != 0 || cut_CombatResolved != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (cut_TacticalCombatPaused == 0) {
			if ((unsigned int) tb_TimerTicks > last + 0x1a4) {
				for (i = 0; i < ((Party*) cut_ActiveBattleContext)->count; i++) {
					id = ((Party*) cut_ActiveBattleContext)->ids[i];
					if (id != -1) {
						e = gm_LookupEntityRecordById(id);
						if (e != 0 && e->kind != 6 && e->kind != 7) {
							cut_AssignCombatTeamOrders((char*) e);
						}
					}
				}
				last = tb_TimerTicks;
			}
			if (((Game*) cut_ActivePlayerEntity)->player == cut_CombatActive) {
				cut_ResolveCombatWinner((struct COMBAT_WORLD*) ((Party*) cut_ActiveBattleContext));
				for (i = 0; i < ((Party*) cut_ActiveBattleContext)->count; i++) {
					if (((Party*) cut_ActiveBattleContext)->ids[i] != -1) {
						gm_UpdateTaskProgress(&((Slot*) cut_ParticipantSlots)[i]);
					}
				}
			}
			if (cut_CombatCancelledEntity != 0 || cut_CombatResolved != 0) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d2_DestroyCombatHud();
}
