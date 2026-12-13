#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"

#include <stdio.h>
#include <string.h>

/* entry of the 0x21c-stride table at 0x7f4ca0 */
typedef struct {
	int unused0;
	unsigned int value;
	char unused8;
	char type;
	char pad[0x21c - 10];
} VOICE_ENTITY_RECORD;

extern VOICE_ENTITY_RECORD gm_EntitySlotTable[];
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

int sb_PreparePrioritizedVoice(int a0, char* text, int n);
int sb_PrepareVoice(int a0, char* text);

/* ADDRESS: GOLDTL 0x004c2de0 */
/* ADDRESS: GOLD 0x004c2510 */
/* ADDRESS: GOLDDE 0x004b0890 */
int d3snd_PrepareVoiceSample(int code, int bank, char* text, int variation)
{
	if (d3snd_SoundEnabled == 0) {
		return 0;
	}
	{
		char num[0x10];
		char tmp[0x10];
		char buf[0x104];
		char* s;
		int res;

		if (code != -7) {
			if (code >= 0x300 || code < 0) {
				if (code == -2) {
					memcpy(num, str_voice_suffix_W1, 4);
				}
				else if (code == -1) {
					memcpy(num, str_voice_suffix_W2, 4);
				}
				else if (code == -5) {
					memcpy(num, str_voice_suffix_M1, 4);
				}
				else if (code == -4) {
					memcpy(num, str_voice_suffix_M2, 4);
				}
				else if (code == -3) {
					memcpy(num, str_voice_suffix_M3, 4);
				}
				else if (code == -6) {
					memcpy(num, str_voice_suffix_HS, 4);
				}
				else if (code == -8) {
					num[0] = str_empty;
				}
			}
			else {
				VOICE_ENTITY_RECORD* rec;

				rec = &((VOICE_ENTITY_RECORD*) 0x7f4ca0)[code];
				if (rec->type == 1) {
					sprintf(num, str_voice_suffix_W_fmt, (rec->value & 1) + 1);
				}
				else if (rec->type == 0) {
					sprintf(num, str_voice_suffix_M_fmt, rec->value % 3 + 1);
				}
			}
			s = text;
			sprintf(buf, str_s_s_2, s, num);
			res = sb_IsSampleType2(bank, buf);
			if (variation >= 0 && res == 0) {
				sprintf(tmp, str_fmt_02i, variation);
				strcat(num, tmp);
			}
			sprintf(buf, str_s_s_2, s, num);
			if (res != 0 && variation >= 0) {
				res = sb_PreparePrioritizedVoice(bank, buf, variation);
				if (res == 0) {
					sprintf(buf, str_Voicesample_not_found_variation, s, variation);
				}
				return res;
			}
		}
		else {
			sprintf(buf, text);
			s = text;
		}
		res = sb_PrepareVoice(bank, buf);
		if (res == 0) {
			sprintf(buf, str_Voicesample_not_found, s);
		}
		return res;
	}
}
