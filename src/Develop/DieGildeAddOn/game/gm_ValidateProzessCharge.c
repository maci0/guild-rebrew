/* ADDRESS: GOLD 0x004f4420 */
/* ADDRESS: GOLDTL 0x004f6810 */
/* ADDRESS: GOLDDETL 0x004e25f0 */
/* ADDRESS: GOLDDE 0x004f4420 */
int gm_ValidateProzessCharge(char* a1, unsigned int kind)
{
	int result;

	result = 0;
	if (a1 == 0) {
		return -1;
	}
	if (kind >= 10) {
		return -3;
	}
	if (kind == 5) {
		if (a1[0x166] == 0) {
			result = -4;
		}
	}
	else if (kind == 7) {
		if (a1[0xd] == 0) {
			result = -4;
		}
	}
	return result;
}
