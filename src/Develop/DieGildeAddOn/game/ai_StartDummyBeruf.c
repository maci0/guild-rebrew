/* ADDRESS: GOLD 0x00496040 */
/* ADDRESS: GOLDTL 0x00495a20 */
/* ADDRESS: GOLDDETL 0x004844c0 */
/* ADDRESS: GOLDDE 0x00496050 */
int ai_StartDummyBeruf(int action_kind, int unused_entity, int busy)
{
	if (action_kind != 0) {
		return 0;
	}
	return (busy != 0) ? 0 : 2;
}
