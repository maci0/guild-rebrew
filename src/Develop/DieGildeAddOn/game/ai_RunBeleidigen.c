int ai_DispatchPrivilege(unsigned short* actor, char* request, char* context);

/* ADDRESS: GOLD 0x0049d5d0 */
/* ADDRESS: GOLDTL 0x0049d010 */
/* ADDRESS: GOLDDETL 0x0048ba50 */
/* ADDRESS: GOLDDE 0x0049d5e0 */
int ai_RunBeleidigen(int actor, int request, int context)
{
	return ai_DispatchPrivilege(actor, request, context) ? 0x2b : 0;
}
