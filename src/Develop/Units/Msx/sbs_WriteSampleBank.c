#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <stdio.h>
#include <string.h>

/* Writes the sample bank as text, blanks in names replaced by '~'. */
/* ADDRESS: GOLDTL 0x00425310 */
int sbs_WriteSampleBank(const char* output_path)
{
	int result;
	FILE* output_file;
	char* space;
	char* sample_entry;
	char* variation_set;

	result = 0;
	if (sbs_BankManager != 0 && (output_file = fopen(output_path, "wt")) != 0) {
		for (space = strstr(sbs_BankManager, " "); space != 0; space = strstr(space, " ")) {
			*space++ = '~';
		}
		fprintf(output_file, "%s\n", sbs_BankManager);
		for (sample_entry = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p; sample_entry != 0;
			 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
			for (space = strstr(sample_entry, " "); space != 0; space = strstr(space, " ")) {
				*space++ = '~';
			}
			fprintf(output_file, "%s\n", sample_entry);
		}
		fprintf(output_file, "{EndOfSamples}\n");
		for (variation_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p; variation_set != 0;
			 variation_set = ((SBS_SET_RECORD*) variation_set)->next_set.p) {
			for (space = strstr(variation_set, " "); space != 0; space = strstr(space, " ")) {
				*space++ = '~';
			}
			fprintf(output_file, "%s\n", variation_set);
			for (sample_entry = ((SBS_SET_RECORD*) variation_set)->first_sample.p; sample_entry != 0;
				 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
				for (space = strstr(sample_entry, " "); space != 0; space = strstr(space, " ")) {
					*space++ = '~';
				}
				fprintf(output_file, "%s\n", sample_entry);
			}
			fprintf(output_file, "{EndOfVariation}\n");
		}
		fprintf(output_file, "{EndOfSampleBank}\n");
		fclose(output_file);
		sbs_BankCount = 0;
	}
	else {
		result = -1;
	}
	return result;
}
