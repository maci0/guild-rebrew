/* Dice value and stage that go together. */
const int gm_ValidDiceStageTable[9][2] = {
	{0, 1},
	{1, 2},
	{1, 3},
	{1, 4},
	{2, 2},
	{2, 3},
	{2, 4},
	{3, 3},
	{3, 4},
};
#define gm_ValidDiceStages (&gm_ValidDiceStageTable[0][1])

/* ADDRESS: GOLD 0x00493380 */
/* ADDRESS: GOLDTL 0x00492950 */
/* ADDRESS: GOLDDETL 0x00481800 */
/* ADDRESS: GOLDDE 0x00493390 */
int gm_IsDiceStageValid(char* p, int entity, int stage)
{
	int value;
	int e;

	if (entity == *(int*) (p + 0xc)) {
		value = *(int*) (p + 0x28);
	}
	else if (entity == *(int*) (p + 0x30)) {
		value = *(int*) (p + 0x4c);
	}
	else {
		return 0;
	}
	for (e = (int) gm_ValidDiceStages; e < (int) gm_ValidDiceStages + 0x48; e += 8) {
		if (*(int*) (e - 4) == value && *(int*) e == stage) {
			return 1;
		}
	}
	return 0;
}
