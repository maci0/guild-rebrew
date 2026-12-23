
void evt_RegisterVariable(char*, void*, int);

void RegisterWorldStateVariables(void)
{
	evt_RegisterVariable("GILDE_SEASON", (void*) 0x6b6f58, 1);
	evt_RegisterVariable("GILDE_DISASTER", (void*) 0x6b6f5c, 1);
	evt_RegisterVariable("GILDE_DAYTIME", (void*) 0x6b6f60, 1);
}
