int gm_DispatchDisasterCommand(void *);

/* ADDRESS: GOLD 0x004cc8e0 */
/* ADDRESS: GOLDTL 0x004cd460 */
/* ADDRESS: GOLDDE 0x004bac40 */
int cm_ExDisasterCommand(void *a1, char *result)
{
	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int *) (result + 6) = 0;
	}
	if (gm_DispatchDisasterCommand(((char *) a1 + 0x10)) == 0) {
		return 1;
	}
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
