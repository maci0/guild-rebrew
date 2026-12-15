#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <stdio.h>
#include <string.h>

/* Writes the sample bank as text, blanks in names replaced by '~'. */
/* ADDRESS: GOLDTL 0x00425310 */
int sbs_WriteSampleBank(const char* file)
{
	int r;
	FILE* fp;
	char* p;
	char* s;
	char* v;

	r = 0;
	if (sbs_BankManager != 0 && (fp = fopen(file, "wt")) != 0) {
		for (p = strstr(sbs_BankManager, " "); p != 0; p = strstr(p, " ")) {
			*p++ = '~';
		}
		fprintf(fp, "%s\n", sbs_BankManager);
		for (s = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p; s != 0;
			 s = ((SBS_SAMPLE_ENTRY*) s)->next_sample) {
			for (p = strstr(s, " "); p != 0; p = strstr(p, " ")) {
				*p++ = '~';
			}
			fprintf(fp, "%s\n", s);
		}
		fprintf(fp, "{EndOfSamples}");
		for (v = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p; v != 0; v = ((SBS_SET_RECORD*) v)->next_set.p) {
			for (p = strstr(v, " "); p != 0; p = strstr(p, " ")) {
				*p++ = '~';
			}
			fprintf(fp, "%s\n", v);
			for (s = ((SBS_SET_RECORD*) v)->first_sample.p; s != 0; s = ((SBS_SAMPLE_ENTRY*) s)->next_sample) {
				for (p = strstr(s, " "); p != 0; p = strstr(p, " ")) {
					*p++ = '~';
				}
				fprintf(fp, "%s\n", s);
			}
			fprintf(fp, "{EndOfVariation}");
		}
		fprintf(fp, "{EndOfSampleBank}");
		fclose(fp);
		sbs_BankCount = 0;
	}
	else {
		r = -1;
	}
	return r;
}
