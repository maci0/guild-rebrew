
extern int gm_ScriptDaytime;
extern int gm_ScriptDisaster;
extern int gm_ScriptSeason;
void evt_RegisterVariable(char*, void*, int);

void RegisterWorldStateVariables(void)
{
	evt_RegisterVariable("GILDE_SEASON", (void*) &gm_ScriptSeason, 1);
	evt_RegisterVariable("GILDE_DISASTER", (void*) &gm_ScriptDisaster, 1);
	evt_RegisterVariable("GILDE_DAYTIME", (void*) &gm_ScriptDaytime, 1);
}
