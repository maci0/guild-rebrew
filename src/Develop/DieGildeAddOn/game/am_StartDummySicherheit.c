/* ADDRESS: GOLD 0x00495fc0 */
/* ADDRESS: GOLDTL 0x00495990 */
/* ADDRESS: GOLDDETL 0x00484440 */
/* ADDRESS: GOLDDE 0x00495fd0 */
int am_StartDummySicherheit(int actorKind, int unused, int busy)
{
	if (actorKind != 0) {
		return 0;
	}
	return (busy != 0) ? 0 : 7;
}
