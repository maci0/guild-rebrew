extern char str_Keine_Methode[14];

/* ADDRESS: GOLDTL 0x004a43e0 */
char* __cdecl am_GetMethodName(int index)
{
	if (index != 0 && index < 0x49) {
		return (char*) (0x1008541 + index * 148);
	}
	return str_Keine_Methode;
}
