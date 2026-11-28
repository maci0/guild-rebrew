int __cdecl ls_SaveAvatarStates(int);

/* ADDRESS: GOLDTL 0x00520d80 */
/* ADDRESS: GOLDDE 0x0050a050 */
int __cdecl ls_SaveAvatarStatesThunk(int a1)
{
	return ls_SaveAvatarStates(a1);
}
