int ls_LoadAvatarStates(void);

/* ADDRESS: GOLDTL 0x00524b40 */
/* ADDRESS: GOLDDE 0x0050de10 */
int ls_ReloadAvatarStatesWrapper(void)
{
	return ls_LoadAvatarStates();
}
