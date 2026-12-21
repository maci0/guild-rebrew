/* ADDRESS: GOLD 0x00496070 */
/* ADDRESS: GOLDTL 0x00495a50 */
/* ADDRESS: GOLDDETL 0x004844f0 */
/* ADDRESS: GOLDDE 0x00496080 */
int ai_StartDummyVergnuegen(int mode, int unused, int flag)
{
	if (mode != 0) {
		return 0;
	}
	return (flag != 0) ? 0 : 3;
}
