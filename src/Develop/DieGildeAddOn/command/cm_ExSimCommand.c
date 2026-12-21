int amt_SwapOfficeOccupants(unsigned char*);

/* ADDRESS: GOLD 0x004ccbd0 */
/* ADDRESS: GOLDTL 0x004cd750 */
/* ADDRESS: GOLDDETL 0x004baf30 */
/* ADDRESS: GOLDDE 0x004ccbd0 */
int cm_ExSimCommand(char* input, char* response)
{
	int r;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	r = amt_SwapOfficeOccupants(input + 0x10);
	if (response != 0 && r != 0) {
		*response = 1;
	}
	if (r != 0) {
		return 0;
	}
	return 1;
}
