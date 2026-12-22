#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_0_75;

char* gm_LookupTortureRecord(int);
int cut_RandMod(int);

/* ADDRESS: GOLDTL 0x00493920 */
/* ADDRESS: GOLDDETL 0x00482770 */
/* ADDRESS: GOLDDE 0x00494300 */
/* ADDRESS: GOLD 0x004942f0 */
int cut_EvaluateTortureStep(char* e)
{
	float delta;
	float t;
	float sum;
	float lim;
	float weight;
	float limit;
	int i;
	char* rec;

	*(int*) (e + 0x48) = 0;
	rec = gm_LookupTortureRecord(*(int*) (e + 0x38));
	limit = *(float*) (e + 0xc);
	lim = limit * 0.33f;
	i = 0;
	sum = 0.0f;
	if (*(int*) (e + 0x3c) <= 0) {
		goto done;
	}
	for (;;) {
		weight = 0.5f;
		if (*(int*) (e + 0x40) == 0) {
			weight = 1.0f;
		}
		delta = cut_RandFloat() * *(float*) (rec + 0xc) * weight + *(float*) (rec + 8);
		t = sum + delta;
		if (t >= limit) {
			sum = sum + delta;
			if (cut_RandMod(4) != 0) {
				sum = sum * dbl_0_75;
			}
			*(int*) (e + 0x48) = 1;
			goto done;
		}
		if (delta > lim) {
			sum = sum + lim;
			*(int*) (e + 0x48) = 1;
			goto done;
		}
		lim = lim * 0.8f;
		i++;
		sum = t;
		if (i >= *(int*) (e + 0x3c)) {
			break;
		}
	}
done:
	*(float*) (e + 0x4c) = -sum;
	return *(int*) (e + 0x48);
}
