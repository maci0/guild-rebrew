extern char str_GILDE_SEASON[13];
extern char str_GILDE_DISASTER[15];
extern char str_GILDE_DAYTIME[14];


void __cdecl evt_RegisterVariable(char*, void*, int);

void __cdecl RegisterWorldStateVariables(void)
{
	evt_RegisterVariable(str_GILDE_SEASON, (void*) 0x6b6f58, 1);
	evt_RegisterVariable(str_GILDE_DISASTER, (void*) 0x6b6f5c, 1);
	evt_RegisterVariable(str_GILDE_DAYTIME, (void*) 0x6b6f60, 1);
}
