extern char main_IniLanguage[];
extern char str_sprache_fmt_s_fmt_s[];
extern char str_sprache_fmt_s[];

int sprintf(char*, char*, ...);
int sb_LoadSampleBank(char*, int);

/* ADDRESS: GOLDDE 0x004b0bb0 */
/* ADDRESS: GOLD 0x004c2830 */
/* ADDRESS: GOLDTL 0x004c3100 */
int sb_LoadLocalizedSampleBank(char* name, int flags)
{
	char buf[0x104];
	int r;

	sprintf(buf, str_sprache_fmt_s_fmt_s, main_IniLanguage, name);
	r = sb_LoadSampleBank(buf, flags);
	if (r == 0) {
		sprintf(buf, str_sprache_fmt_s, name);
		r = sb_LoadSampleBank(buf, flags);
	}
	return r;
}
