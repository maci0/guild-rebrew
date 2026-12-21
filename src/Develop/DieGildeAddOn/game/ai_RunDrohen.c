int aip_ExecDrohen(int actor, int unused_request, int target_request);

/* ADDRESS: GOLD 0x0049d020 */
/* ADDRESS: GOLDTL 0x0049ca60 */
/* ADDRESS: GOLDDETL 0x0048b4a0 */
/* ADDRESS: GOLDDE 0x0049d030 */
int ai_RunDrohen(int actor, int unused_request, int target_request)
{
	return aip_ExecDrohen(actor, unused_request, target_request) ? 0x28 : 0;
}
