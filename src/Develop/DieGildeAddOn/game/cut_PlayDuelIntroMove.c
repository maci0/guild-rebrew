/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
/* clang-format on */
typedef struct {
	char c[0x18];
} DuelActionAnim;
/* SIZE 0x18 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int cut_DuelHudFormId;
extern char* cut_DuelFighterB;
extern char cut_DuelAccuracyBoostA;
extern char cut_DuelAccuracyBoostB;
extern char cut_DuelDamageReductionA;
extern char cut_DuelDamageReductionB;
extern DuelActionAnim str_kampf_schiessen_pistole;

unsigned char* gm_FindPlayerById(int);
int d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d3snd_PlaySoundEffect(int, int, char*, int);
CH_ACTION_RECORD* ch_CreateQueuedAction(char*, void*, int, int, int);
void cut_ResolveDuelShot(char* task);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int ch_QueuePlayAnimation(char*, const char*, int);

/* Duel intro: plays the challenger's opening move chosen by the duel kind. */
/* ADDRESS: GOLD 0x004de900 */
/* ADDRESS: GOLDTL 0x004e0210 */
/* ADDRESS: GOLDDETL 0x004ccc30 */
void cut_PlayDuelIntroMove(char* e, char* foe)
{
	unsigned char* d;
	int t;
	CH_ACTION_RECORD* o;
	float a;
	float b;

	if (cut_DuelFinishedFlag == 0) {
		d = gm_FindPlayerById(*(int*) (e + 4));
		d2_SetForm(cut_DuelHudFormId, 0);
		io_AppendText((char*) ((int) "$C"));
		switch (d[0x94]) {
		case 4:
			d2_SetForm(cut_DuelHudFormId, 0);
			t = gm_NextCyclicShuffledIndex(7);
			io_AppendText((char*) (t + 0x10fa), *(unsigned short*) e);
			d3snd_PlaySoundEffect(*(unsigned short*) e, 0, "_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN", t);
			cut_WaitTicks(2);
			io_AppendText((char*) ((int) "$N"));
			o = ch_CreateQueuedAction(*(char**) (e + 0x184), (void*) cut_ResolveDuelShot, 6, 0x2e, 1);
			o->f_17c.p = foe;
			o->f_180.p = e;
			*(DuelActionAnim*) (((char*) o) + 0xf0) = str_kampf_schiessen_pistole;
			break;
		case 3:
			d2_SetForm(cut_DuelHudFormId, 0);
			a = gm_GetEntitySkill(e, 2);
			if (cut_RandFloat() < a) {
				if (e[2] == 6 || e[2] == 7) {
					io_AppendText((char*) (0x10f6), *(unsigned short*) e);
				}
				else {
					io_AppendText((char*) (0x10f7), *(unsigned short*) e);
				}
				if (e == cut_DuelFighterB) {
					cut_DuelDamageReductionA = 1;
				}
				else {
					cut_DuelDamageReductionB = 1;
				}
			}
			else {
				if (e[2] == 6 || e[2] == 7) {
					io_AppendText((char*) (0x10f8), *(unsigned short*) e);
				}
				else {
					io_AppendText((char*) (0x10f9), *(unsigned short*) e);
				}
			}
			io_AppendText((char*) ((int) "$N"));
			break;
		case 2:
			d2_SetForm(cut_DuelHudFormId, 0);
			io_AppendText((char*) (0x10e8), *(unsigned short*) e);
			t = gm_NextCyclicShuffledIndex(8);
			io_AppendText((char*) (t + 0x10e9));
			d3snd_PlaySoundEffect(*(unsigned short*) e, 0, "_DUELL_INTRO_C2_AUSWAHL_LAESTERN", t);
			io_AppendText((char*) ((int) "$N"));
			ch_QueuePlayAnimation(*(char**) (e + 0x184), "gestik/abfaellig", 1);
			cut_WaitTicks(2);
			a = gm_GetEntitySkill(e, 4);
			b = gm_GetEntitySkill(foe, 4);
			a += cut_RandFloat();
			if (cut_RandFloat() + b < a) {
				d2_SetForm(cut_DuelHudFormId, 0);
				if (foe[2] == 6 || foe[2] == 7) {
					io_AppendText((char*) (0x10f2), *(unsigned short*) foe);
				}
				else {
					io_AppendText((char*) (0x10f3), *(unsigned short*) foe);
				}
				if (e == cut_DuelFighterB) {
					cut_DuelAccuracyBoostA = 1;
				}
				else {
					cut_DuelAccuracyBoostB = 1;
				}
			}
			else {
				d2_SetForm(cut_DuelHudFormId, 0);
				if (foe[2] == 6 || foe[2] == 7) {
					io_AppendText((char*) (0x10f4), *(unsigned short*) foe);
				}
				else {
					io_AppendText((char*) (0x10f5), *(unsigned short*) foe);
				}
			}
			io_AppendText((char*) ((int) "$N"));
			break;
		}
		cut_WaitTicks(4);
	}
}
