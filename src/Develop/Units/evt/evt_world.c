/* clang-format off */
/* clang-format on */

void evt_AllocSymbol(char*, void*, int);

int gm_ScriptSeason = 0;
int gm_ScriptDisaster = 0;
int gm_ScriptDaytime = 0;

void RegisterWorldStateVariables(void)
{
	evt_AllocSymbol("GILDE_SEASON", (void*) &gm_ScriptSeason, 1);
	evt_AllocSymbol("GILDE_DISASTER", (void*) &gm_ScriptDisaster, 1);
	evt_AllocSymbol("GILDE_DAYTIME", (void*) &gm_ScriptDaytime, 1);
}
