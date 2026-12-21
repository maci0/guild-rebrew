/* ADDRESS: GOLD 0x00495ff0 */
/* ADDRESS: GOLDTL 0x004959c0 */
/* ADDRESS: GOLDDETL 0x00484470 */
/* ADDRESS: GOLDDE 0x00496000 */
int ai_StartDummyFortpflanzung(int action, int entity, int phase)
{
	if (action != 0) {
		return 0;
	}
	return (phase != 0) ? 0 : 8;
}
