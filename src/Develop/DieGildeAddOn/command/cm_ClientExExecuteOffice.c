int amt_ApplyOfficeAssignment(void*);

/* ADDRESS: GOLD 0x004cb8d0 */
/* ADDRESS: GOLDTL 0x004cc450 */
/* ADDRESS: GOLDDETL 0x004b9c30 */
/* ADDRESS: GOLDDE 0x004cb8d0 */
int cm_ClientExExecuteOffice(char* a, char* b)
{
	int r;
	r = amt_ApplyOfficeAssignment(a + 0x10);
	if (b != 0) {
		b[1] = 0;
		b[0] = ((r == 0) + 1);
		*(int*) (b + 6) = 0;
	}
	return r == 0;
}
