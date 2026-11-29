


int __cdecl d3_ApplyLobbySceneUpdate(char* rec, char* out);

/* ADDRESS: GOLDDE 0x004bb160 */
int __cdecl lb_DispatchLobbyCommand(char* rec, char* out)
{
	return d3_ApplyLobbySceneUpdate(rec, out);
}
