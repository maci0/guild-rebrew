char* init_SpawnBuildingCharacter(int, int, int, int, int);

/* ADDRESS: GOLD 0x004c9d80 */
/* ADDRESS: GOLDTL 0x004ca930 */
/* ADDRESS: GOLDDETL 0x004b8110 */
/* ADDRESS: GOLDDE 0x004c9d80 */
int cm_ExSpawnBuildingCharacter(char* params, char* out)
{
	char* result;

	result =
		init_SpawnBuildingCharacter(*(int*) (params + 0x10), *(int*) (params + 0x14), *(int*) (params + 0x18), 0, 0);
	if (result == 0) {
		return 1;
	}
	if (out != 0) {
		out[0] = 2;
		out[1] = 7;
		*(char**) (out + 6) = result;
	}
	return 0;
}
