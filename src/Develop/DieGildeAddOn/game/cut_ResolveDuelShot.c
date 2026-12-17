extern int cut_DuelHudFormId;
extern char* cut_DuelFighterB;
extern char* cut_DuelFighterA;
extern char cut_DuelAccuracyBoostA;
extern char cut_DuelAccuracyBoostB;
extern char cut_DuelDamageReductionA;
extern char cut_DuelDamageReductionB;
extern unsigned char cut_DuelHitPointsDeltaB;
extern unsigned char cut_DuelHitPointsDeltaA;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_Schuss[7];
extern char str_kampf_taumeln[14];
extern char str_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN_TREFFER[42];
extern char str_kampf_stich_ausweichen[23];
extern char str_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN_DANEBEN[42];
extern double dbl_0_8;
extern double dbl_0_66;

void d2_SetForm(int, int);
int gm_HasActiveSpecialObject(void*, int);
int cut_RandMod(int);
void sb_PlayVoice(char*, char*, int, int, int, int, int);
int gm_CheckDuelKnockout(char*, int);
void d3_SpawnBlutEffect(char*, int, float, float, float, float);
int ch_QueuePlayAnimation(char*, char*, int);
int io_AppendText(char*, ...);
int d3snd_PlaySoundEffect(int, int, char*, int);
void d3_ScheduleActionTimer(char*, int, int);

/* Resolves the shot of a duel action: the challenger's skill decides whether
 * the bullet hits, the victim takes damage and the matching gesture and log
 * message are played. */
/* ADDRESS: GOLDTL 0x004dff50 */
/* ADDRESS: GOLD 0x004de640 */
/* ADDRESS: GOLDDETL 0x004cc970 */
void cut_ResolveDuelShot(char* task)
{
	char* e;
	char* foe;
	float a;
	int n;
	int hit;

	d2_SetForm(cut_DuelHudFormId, 0);
	e = *(char**) (task + 0x180);
	foe = *(char**) (task + 0x17c);
	a = gm_GetEntitySkill(e, 3);
	gm_GetEntitySkill(foe, 3);
	a = a * dbl_0_8;
	if (gm_HasActiveSpecialObject(e, 0x16f) != 0) {
		a = a * dbl_1_5;
	}
	if ((e == cut_DuelFighterB && cut_DuelAccuracyBoostB) || (e == cut_DuelFighterA && cut_DuelAccuracyBoostA)) {
		a = a * dbl_0_66;
	}
	hit = cut_RandFloat() < a;
	if (hit) {
		if ((e == cut_DuelFighterB && cut_DuelDamageReductionB) ||
			(e == cut_DuelFighterA && cut_DuelDamageReductionA)) {
			n = cut_RandMod(0xf) + 5;
		}
		else {
			n = cut_RandMod(0x1e) + 0xf;
		}
		if (gm_HasActiveSpecialObject(foe, 0x2b5) != 0) {
			n = ((float) n * flt_0_75);
		}
		if (foe == cut_DuelFighterB) {
			cut_DuelHitPointsDeltaB = cut_DuelHitPointsDeltaB + n;
		}
		else {
			cut_DuelHitPointsDeltaA = cut_DuelHitPointsDeltaA + n;
		}
		{
			double d = *(float*) (foe + 0x1c) * dbl_0_01;
			d3_ScheduleActionTimer(foe, (int) (d * n), 0);
		}
	}
	else {
		n = 0;
	}

	sb_PlayVoice(0, str_Schuss, 1, 0x3f, 0x7f, 0, 0);
	if (gm_CheckDuelKnockout(foe, n) == 0) {
		if (hit) {
			d3_SpawnBlutEffect(*(char**) (*(char**) (foe + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
			if (*(int*) (*(char**) (foe + 0x184) + 0x128) == 0) {
				ch_QueuePlayAnimation(*(char**) (foe + 0x184), str_kampf_taumeln, 1);
			}
			d2_SetForm(cut_DuelHudFormId, 0);
			task = (char*) gm_NextCyclicShuffledIndex(6);
			io_AppendText((char*) ((int) task + 0x1102), *(unsigned short*) foe);
			d3snd_PlaySoundEffect(*(unsigned short*) foe, 0, str_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN_TREFFER, (int) task);
			{
				float x;
				float y;

				{
					float foeStat = *(float*) (foe + 0x1c);
					y = foeStat * n * dbl_0_01;
				}
				x = (float) *(int*) (foe + 0x24) - y;
				*(int*) (foe + 0x24) = x;
				gm_ApplyEntityHealthDelta(*(unsigned short*) foe, -y);
			}
		}
		else {
			if (*(int*) (*(char**) (foe + 0x184) + 0x128) == 0) {
				ch_QueuePlayAnimation(*(char**) (foe + 0x184), str_kampf_stich_ausweichen, 1);
			}
			task = (char*) gm_NextCyclicShuffledIndex(9);
			io_AppendText((char*) ((int) task + 0x1109), *(unsigned short*) foe);
			d3snd_PlaySoundEffect(*(unsigned short*) foe, 0, str_DUELL_INTRO_C2_AUSWAHL_SCHIESSEN_DANEBEN, (int) task);
		}
	}
	else {
		cut_DuelFinishedFlag = 1;
	}
}
