extern const int gm_ValidDiceStageTable[9][2];

/* ADDRESS: GOLDDETL 0x00481840 */
/* ADDRESS: GOLDDE 0x004933d0 */
int gm_AdvanceDiceStage(char* p, int entity, int stage)
{
	int* slot;
	int i;

	if (entity == *(int*) (p + 0xc)) {
		slot = (int*) (p + 0x28);
	}
	else if (entity == *(int*) (p + 0x30)) {
		slot = (int*) (p + 0x4c);
	}
	else {
		return 0;
	}
	for (i = 0; i < 9; i++) {
		if (gm_ValidDiceStageTable[i][0] == *slot && gm_ValidDiceStageTable[i][1] == stage) {
			*slot = gm_ValidDiceStageTable[i][1];
			return 1;
		}
	}
	return 0;
}
