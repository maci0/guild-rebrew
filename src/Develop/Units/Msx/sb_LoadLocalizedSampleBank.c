extern char main_IniLanguage[];
extern char str_sprache_fmt_s_fmt_s[];
extern char str_sprache_fmt_s[];

int sprintf(char*, char*, ...);
int sb_LoadSampleBank(char*, int);

/* ADDRESS: GOLDDETL 0x004b0bb0 */
/* ADDRESS: GOLD 0x004c2830 */
/* ADDRESS: GOLDTL 0x004c3100 */
/* ADDRESS: GOLDDE 0x004c2830 */
int sb_LoadLocalizedSampleBank(char* name, int flags)
{
	char localized_path[0x104];
	int bank_handle;

	sprintf(localized_path, str_sprache_fmt_s_fmt_s, main_IniLanguage, name);
	bank_handle = sb_LoadSampleBank(localized_path, flags);
	if (bank_handle == 0) {
		sprintf(localized_path, str_sprache_fmt_s, name);
		bank_handle = sb_LoadSampleBank(localized_path, flags);
	}
	return bank_handle;
}
