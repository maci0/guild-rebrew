struct EVT_VARIABLE;
struct EVT_VARIABLE* evt_AllocSymbol(char* name, void* storage, int type);

int gm_ScriptSeason = 0;
int gm_ScriptDisaster = 0;
int gm_ScriptDaytime = 0;

void RegisterWorldStateVariables(void)
{
	evt_AllocSymbol("GILDE_SEASON", &gm_ScriptSeason, 1);
	evt_AllocSymbol("GILDE_DISASTER", &gm_ScriptDisaster, 1);
	evt_AllocSymbol("GILDE_DAYTIME", &gm_ScriptDaytime, 1);
}
