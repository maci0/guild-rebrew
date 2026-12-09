/* ADDRESS: GOLD 0x004d0f80 */
/* ADDRESS: GOLDTL 0x004d1fd0 */
/* ADDRESS: GOLDDE 0x004bf2c0 */
char cut_ClearBuildingPickMask(char *a1)
{
	if (*(int *) (a1 + 0x220) == 3) {
		*(int *) (a1 + 0x224) = 0;
	}
	return 1;
}
