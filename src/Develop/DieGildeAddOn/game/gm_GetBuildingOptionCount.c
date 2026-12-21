void* gm_QueryEntities(int, int, int, ...);

/* ADDRESS: GOLDDETL 0x004fb220 */
/* ADDRESS: GOLDDE 0x0050d0b0 */
int gm_GetBuildingOptionCount(char* building)
{
	int n;

	n = 4;
	if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x284)) {
		n = 7;
	}
	if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x289)) {
		n += 3;
	}
	return n;
}
