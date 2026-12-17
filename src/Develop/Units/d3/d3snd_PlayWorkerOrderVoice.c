#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
extern int d3snd_WorkerOrderSampleBank;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_ARBEITER_KOMMENTARE_BEFEHL_HANDWERK_sbf[40];
extern char str_SCHLECHTE_GUNST[16];
extern char str_GUTE_GUNST[11];

double gm_RandomFloat01(void);
void d3snd_PlaySoundEffect(int, int, char*, int);
float gm_CalcEntityFavor(unsigned int entity_id, unsigned int target_id, unsigned int flags);

extern char str_MITTLERE_GUNST[15];
extern char* ch_ContextCharacters[32];
extern float d3_DaylightCloudFactor;
/* ADDRESS: GOLDTL 0x004c35f0 */
/* ADDRESS: GOLDDETL 0x004b10a0 */
void d3snd_PlayWorkerOrderVoice(void)
{
	int* context_character_slot;
	int favor_sum_or_tier;
	int male_count;
	int female_count;
	register int male_speaker_id;
	register int female_speaker_id;
	int sample_bank;

	female_count = 0;
	male_count = 0;
	female_speaker_id = 0xffff;
	male_speaker_id = 0xffff;
	favor_sum_or_tier = 0;

	if (gm_RandomFloat01() > 0.4) {
		return;
	}
	if (*(volatile int*) &d3snd_WorkerOrderSampleBank == 0) {
		d3snd_WorkerOrderSampleBank = sb_LoadLocalizedSampleBank(str_ARBEITER_KOMMENTARE_BEFEHL_HANDWERK_sbf, 0);
	}
	for (context_character_slot = (int*) ch_ContextCharacters;
		 (int) context_character_slot < (int) &d3_DaylightCloudFactor;
		 context_character_slot++) {
		if (*context_character_slot == 0) {
			continue;
		}
		if (*(char*) (*context_character_slot + 0x188) == 0) {
			continue;
		}
		if (*(char*) (*context_character_slot + 9) == 0) {
			male_count++;
			male_speaker_id = *(unsigned short*) *context_character_slot;
			favor_sum_or_tier = (gm_CalcEntityFavor(gm_LocalPlayerSlot, male_speaker_id, 1) + favor_sum_or_tier);
		}
		else {
			female_count++;
			female_speaker_id = *(unsigned short*) *context_character_slot;
			favor_sum_or_tier = (gm_CalcEntityFavor(gm_LocalPlayerSlot, female_speaker_id, 1) + favor_sum_or_tier);
		}
	}
	if (male_count + female_count != 0) {
		favor_sum_or_tier /= male_count + female_count;
	}
	if (favor_sum_or_tier < 0x32) {
		favor_sum_or_tier = 0;
	}
	else if (favor_sum_or_tier < 0x4b) {
		favor_sum_or_tier = 1;
	}
	else if (favor_sum_or_tier > 0x4b) {
		favor_sum_or_tier = 2;
	}
	if (male_count < female_count) {
		if (female_speaker_id == 0xffff) {
			if (male_speaker_id == female_speaker_id) {
				goto no_representative;
			}
			return;
		}
		if (favor_sum_or_tier == 0) {
			d3snd_PlaySoundEffect(
				female_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				str_SCHLECHTE_GUNST,
				-1
			);
			return;
		}
		if (favor_sum_or_tier == 1) {
			d3snd_PlaySoundEffect(
				female_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				str_MITTLERE_GUNST,
				-1
			);
			return;
		}
		if (favor_sum_or_tier >= 2) {
			d3snd_PlaySoundEffect(female_speaker_id, *(volatile int*) &d3snd_WorkerOrderSampleBank, str_GUTE_GUNST, -1);
		}
	}
	else {
		if (male_speaker_id == 0xffff) {
		no_representative:
			sample_bank = *(volatile int*) &d3snd_WorkerOrderSampleBank;
			d3snd_PlaySoundEffect(male_speaker_id = -5, sample_bank, str_MITTLERE_GUNST, -1);
			return;
		}
		if (favor_sum_or_tier == 0) {
			d3snd_PlaySoundEffect(
				male_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				str_SCHLECHTE_GUNST,
				-1
			);
			return;
		}
		if (favor_sum_or_tier == 1) {
			d3snd_PlaySoundEffect(
				male_speaker_id,
				*(volatile int*) &d3snd_WorkerOrderSampleBank,
				str_MITTLERE_GUNST,
				-1
			);
			return;
		}
		if (favor_sum_or_tier >= 2) {
			d3snd_PlaySoundEffect(male_speaker_id, *(volatile int*) &d3snd_WorkerOrderSampleBank, str_GUTE_GUNST, -1);
		}
	}
	return;
}
