typedef struct SCORED_RECORD {
	int id;
	char pad[0x20];
	unsigned char score_components[5];
	char tail[0x1b];
} SCORED_RECORD;

/* ADDRESS: GOLDTL 0x004f14c0 */
int gm_CompareRecordArraysMaxSum(SCORED_RECORD* a, int na, SCORED_RECORD* b, int nb)
{
	SCORED_RECORD* best_a;
	SCORED_RECORD* best_b;
	int sum_a;
	int sum_b;
	int sum;
	int j;
	int i;

	sum_a = 0;
	sum_b = 0;
	best_a = 0;
	best_b = 0;
	for (i = 0; i < na; i++) {
		if (a[i].id == -1) {
			continue;
		}
		if (best_a == 0) {
			best_a = a + i;
			for (j = 0; j < 5; j++) {
				sum_a += a[i].score_components[j];
			}
		}
		else {
			sum = 0;
			for (j = 0; j < 5; j++) {
				sum += a[i].score_components[j];
			}
			if (sum > sum_a) {
				best_a = a + i;
				sum_a = sum;
			}
		}
	}
	for (i = 0; i < nb; i++) {
		if (b[i].id == -1) {
			continue;
		}
		if (best_b == 0) {
			best_b = b + i;
			for (j = 0; j < 5; j++) {
				sum_b += b[i].score_components[j];
			}
		}
		else {
			sum = 0;
			for (j = 0; j < 5; j++) {
				sum += b[i].score_components[j];
			}
			if (sum > sum_b) {
				best_b = b + i;
				sum_b = sum;
			}
		}
	}
	if (best_a == 0) {
		if (best_b != 0) {
			goto fail_1;
		}
		return -2;
	}
	if (best_b == 0) {
		return -1;
	}
	if (sum_b > sum_a) {
		goto fail_1;
	}
	return (sum_b >= sum_a) - 1;
fail_1:
	return 1;
}
