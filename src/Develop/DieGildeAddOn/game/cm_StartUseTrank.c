/* ADDRESS: GOLD 0x0049c3b0 */
/* ADDRESS: GOLDTL 0x0049bdf0 */
/* ADDRESS: GOLDDETL 0x0048a830 */
/* ADDRESS: GOLDDE 0x0049c3c0 */
int cm_StartUseTrank(int unused1, int unused2, int action_type, unsigned char* state)
{
	if (*state == 1 && action_type == 4) {
		return 36;
	}
	return 0;
}
