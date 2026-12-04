extern char lb_LocalClientId[];
char* d3_LookupSceneEntry(int);

/* ADDRESS: GOLDTL 0x004ce1a0 */
/* ADDRESS: GOLDDE 0x004bb950 */
char* d3_GetLocalSceneEntry(void)
{
	return d3_LookupSceneEntry(*(int*) &lb_LocalClientId);
}
