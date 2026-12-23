#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"

#include <stdio.h>
#include <string.h>

/* entry of the 0x21c-stride table at 0x7f4ca0 */
typedef struct {
	int slot_header_word;
	unsigned int entity_id;
	char health;
	char gender;
	char remaining_slot_fields[0x21c - 10];
} VOICE_ENTITY_RECORD;

extern char str_empty;
extern char str_voice_suffix_HS[];                 /* "_HS" */
extern char str_voice_suffix_M3[];                 /* "_M3" */
extern char str_voice_suffix_M2[];                 /* "_M2" */
extern char str_voice_suffix_M1[];                 /* "_M1" */
extern char str_voice_suffix_W2[];                 /* "_W2" */
extern char str_voice_suffix_W1[];                 /* "_W1" */
extern char str_voice_suffix_M_fmt[];              /* "_M%i" */
extern char str_voice_suffix_W_fmt[];              /* "_W%i" */
extern char str_fmt_02i[];                         /* "%02i" */
extern char str_s_s_2[];                           /* "%s%s" */
extern char str_Voicesample_not_found[];           /* "Voicesample not found:\n%s" */
extern char str_Voicesample_not_found_variation[]; /* "Voicesample not found in variation:\n%s %i" */

int sb_PreparePrioritizedVoice(int bank, char* sample_name, int priority);
int sb_PrepareVoice(int bank, char* sample_name);

extern char gm_EntitySlotTable[];

/* ADDRESS: GOLDTL 0x004c2de0 */
/* ADDRESS: GOLD 0x004c2510 */
/* ADDRESS: GOLDDETL 0x004b0890 */
/* ADDRESS: GOLDDE 0x004c2510 */
int d3snd_PrepareVoiceSample(int speaker_code, int bank, char* sample_name, int variation)
{
	int result;
	int speaker_code_local = speaker_code;
	if (d3snd_SoundEnabled == 0) {
		return 0;
	}
	{
		char voice_suffix[0x10];
		char variation_digits[0x10];
		char sample_name_buffer[0x104];
		char* base_sample_name;
		int sample_type_or_voice;

		if (speaker_code != -7) {
			if (speaker_code >= 0x300 || speaker_code < 0) {
				if (speaker_code == -2) {
					memcpy(voice_suffix, str_voice_suffix_W1, 4);
				}
				else if (speaker_code == -1) {
					memcpy(voice_suffix, str_voice_suffix_W2, 4);
				}
				else if (speaker_code == -5) {
					memcpy(voice_suffix, str_voice_suffix_M1, 4);
				}
				else if (speaker_code == -4) {
					memcpy(voice_suffix, str_voice_suffix_M2, 4);
				}
				else if (speaker_code == -3) {
					memcpy(voice_suffix, str_voice_suffix_M3, 4);
				}
				else if (speaker_code == -6) {
					memcpy(voice_suffix, str_voice_suffix_HS, 4);
				}
				else if (speaker_code == -8) {
					voice_suffix[0] = str_empty;
				}
			}
			else {
				VOICE_ENTITY_RECORD* speaker_slot;

				speaker_slot = &((VOICE_ENTITY_RECORD*) gm_EntitySlotTable)[speaker_code];
				if (speaker_slot->gender == 1) {
					sprintf(voice_suffix, str_voice_suffix_W_fmt, (speaker_slot->entity_id & 1) + 1);
				}
				else if (speaker_slot->gender == 0) {
					sprintf(voice_suffix, str_voice_suffix_M_fmt, speaker_slot->entity_id % 3 + 1);
				}
			}
			base_sample_name = sample_name;
			sprintf(sample_name_buffer, str_s_s_2, base_sample_name, voice_suffix);
			sample_type_or_voice = sb_IsSampleType2(bank, (int) sample_name_buffer);
			if (variation >= 0 && sample_type_or_voice == 0) {
				sprintf(variation_digits, str_fmt_02i, variation);
				strcat(voice_suffix, variation_digits);
			}
			sprintf(sample_name_buffer, str_s_s_2, base_sample_name, voice_suffix);
			if (sample_type_or_voice != 0 && variation >= 0) {
				if (sample_type_or_voice == 0) {
					sprintf(sample_name_buffer, str_Voicesample_not_found_variation, base_sample_name, variation);
				}
			}
		}
		else {
			sprintf(sample_name_buffer, sample_name);
			base_sample_name = sample_name;
		}
		if (speaker_code_local != -7 && (unsigned) sample_type_or_voice != 0 && variation >= 0) {
			sample_type_or_voice = sb_PreparePrioritizedVoice(bank, sample_name_buffer, variation);
			if (sample_type_or_voice == 0) {
				sprintf(sample_name_buffer, str_Voicesample_not_found_variation, base_sample_name, variation);
			}
			{
				result = sample_type_or_voice;
				goto done;
			}
		}
		sample_type_or_voice = sb_PrepareVoice(bank, sample_name_buffer);
		if (sample_type_or_voice == 0) {
			sprintf(sample_name_buffer, str_Voicesample_not_found, base_sample_name);
		}
		{
			result = sample_type_or_voice;
			goto done;
		}
	}
done:
	return result;
}
