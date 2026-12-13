#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
extern int d3snd_WorkerOrderSampleBank;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_ARBEITER_KOMMENTARE_BEFEHL_HANDWERK_sbf[40];
extern char str_SCHLECHTE_GUNST[16];
extern char str_GUTE_GUNST[11];

double gm_RandomFloat01(void);
void d3snd_PlaySoundEffect(int, int, char*, int);
float gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);

/* Aggregates the city records by vote state, averages a weighted random score
 * over them and posts one of three localized messages for the winning side, or
 * -5 when that side has no identified representative. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4b10a0: addresses read from its body (D18) */
#define ADDR_68A958 0x634fa8 /* str_MITTLERE_GUNST */
#define WORKER_VOICE_TABLE 0x78c560
#define WORKER_VOICE_TABLE_END 0x78c5e0
#else
#define ADDR_68A958 0x68a958
#define WORKER_VOICE_TABLE 0x7e4260
#define WORKER_VOICE_TABLE_END 0x7e42e0
#endif
/* ADDRESS: GOLDTL 0x004c35f0 */
/* ADDRESS: GOLDDE 0x004b10a0 */
void d3snd_PlayWorkerOrderVoice(void)
{
	int* p;
	int average;
	int quiet;
	int loud;
	register int quietId;
	register int loudId;
	int bank;

	loud = 0;
	quiet = 0;
	loudId = 0xffff;
	quietId = 0xffff;
	average = 0;

	if (gm_RandomFloat01() > 0.4) {
		return;
	}
	if (*(volatile int*) &d3snd_WorkerOrderSampleBank == 0) {
		d3snd_WorkerOrderSampleBank = sb_LoadLocalizedSampleBank(str_ARBEITER_KOMMENTARE_BEFEHL_HANDWERK_sbf, 0);
	}
	for (p = (int*) WORKER_VOICE_TABLE; (int) p < WORKER_VOICE_TABLE_END; p++) {
		if (*p == 0) {
			continue;
		}
		if (*(char*) (*p + 0x188) == 0) {
			continue;
		}
		if (*(char*) (*p + 9) == 0) {
			quiet++;
			quietId = *(unsigned short*) *p;
			average = (gm_CalcEntityFavor(gm_LocalPlayerSlot, quietId, 1) + average);
		}
		else {
			loud++;
			loudId = *(unsigned short*) *p;
			average = (gm_CalcEntityFavor(gm_LocalPlayerSlot, loudId, 1) + average);
		}
	}
	if (quiet + loud != 0) {
		average /= quiet + loud;
	}
	if (average < 0x32) {
		average = 0;
	}
	else if (average < 0x4b) {
		average = 1;
	}
	else if (average > 0x4b) {
		average = 2;
	}
	if (quiet < loud) {
		if (loudId == 0xffff) {
			if (quietId == loudId) {
				goto no_representative;
			}
			return;
		}
		if (average == 0) {
			d3snd_PlaySoundEffect(loudId, *(volatile int*) &d3snd_WorkerOrderSampleBank, str_SCHLECHTE_GUNST, -1);
			return;
		}
		if (average == 1) {
			d3snd_PlaySoundEffect(loudId, *(volatile int*) &d3snd_WorkerOrderSampleBank, (char*) ADDR_68A958, -1);
			return;
		}
		if (average >= 2) {
			d3snd_PlaySoundEffect(loudId, *(volatile int*) &d3snd_WorkerOrderSampleBank, str_GUTE_GUNST, -1);
			return;
		}
		return;
	}
	if (quietId == 0xffff) {
	no_representative:
		bank = *(volatile int*) &d3snd_WorkerOrderSampleBank;
		quietId = -5;
		d3snd_PlaySoundEffect(quietId, bank, (char*) ADDR_68A958, -1);
		return;
	}
	if (average == 0) {
		bank = *(volatile int*) &d3snd_WorkerOrderSampleBank;
		d3snd_PlaySoundEffect(quietId, bank, str_SCHLECHTE_GUNST, -1);
		return;
	}
	if (average == 1) {
		d3snd_PlaySoundEffect(quietId, *(volatile int*) &d3snd_WorkerOrderSampleBank, (char*) ADDR_68A958, -1);
		return;
	}
	if (average >= 2) {
		d3snd_PlaySoundEffect(quietId, *(volatile int*) &d3snd_WorkerOrderSampleBank, str_GUTE_GUNST, -1);
		return;
	}
	return;
}
