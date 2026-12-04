


int d3_ApplyLobbySceneUpdate(char* rec, char* out);

/* ADDRESS: GOLDDE 0x004bb160 */
int lb_DispatchLobbyCommand(char* rec, char* out)
{
	return d3_ApplyLobbySceneUpdate(rec, out);
}
