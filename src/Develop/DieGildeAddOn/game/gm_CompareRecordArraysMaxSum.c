typedef struct SCORED_RECORD {
	int id;
	char pad[0x20];
	unsigned char score_components[5];
	char tail[0x1b];
} SCORED_RECORD;

/* ADDRESS: GOLDTL 0x004f14c0 */
int gm_CompareRecordArraysMaxSum(
	SCORED_RECORD* first_records,
	int first_record_count,
	SCORED_RECORD* second_records,
	int second_record_count
)
{
	SCORED_RECORD* best_first_record;
	SCORED_RECORD* best_second_record;
	int best_first_score_sum;
	int best_second_score_sum;
	int candidate_score_sum;
	int score_component_index;
	int record_index;

	best_first_score_sum = 0;
	best_second_score_sum = 0;
	best_first_record = 0;
	best_second_record = 0;
	for (record_index = 0; record_index < first_record_count; record_index++) {
		if (first_records[record_index].id == -1) {
			continue;
		}
		if (best_first_record == 0) {
			best_first_record = first_records + record_index;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				best_first_score_sum += first_records[record_index].score_components[score_component_index];
			}
		}
		else {
			candidate_score_sum = 0;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				candidate_score_sum += first_records[record_index].score_components[score_component_index];
			}
			if (candidate_score_sum > best_first_score_sum) {
				best_first_record = first_records + record_index;
				best_first_score_sum = candidate_score_sum;
			}
		}
	}
	for (record_index = 0; record_index < second_record_count; record_index++) {
		if (second_records[record_index].id == -1) {
			continue;
		}
		if (best_second_record == 0) {
			best_second_record = second_records + record_index;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				best_second_score_sum += second_records[record_index].score_components[score_component_index];
			}
		}
		else {
			candidate_score_sum = 0;
			for (score_component_index = 0; score_component_index < 5; score_component_index++) {
				candidate_score_sum += second_records[record_index].score_components[score_component_index];
			}
			if (candidate_score_sum > best_second_score_sum) {
				best_second_record = second_records + record_index;
				best_second_score_sum = candidate_score_sum;
			}
		}
	}
	if (best_first_record == 0) {
		if (best_second_record != 0) {
			goto second_records_preferred;
		}
		return -2;
	}
	if (best_second_record == 0) {
		return -1;
	}
	if (best_second_score_sum > best_first_score_sum) {
		goto second_records_preferred;
	}
	return (best_second_score_sum >= best_first_score_sum) - 1;
second_records_preferred:
	return 1;
}
