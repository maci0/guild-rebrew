


extern char g_679888[];
extern char g_68a500[];
extern char g_68a4f4[];

int __cdecl sprintf(char*, char*, ...);
int __cdecl sb_LoadSampleBank(char*, int);

/* ADDRESS: GOLDDE 0x004b0bb0 */
int __cdecl sb_LoadLocalizedSampleBank(char* name, int flags)
{
	char buf[0x104];
	int r;

	sprintf(buf, g_68a500, g_679888, name);
	r = sb_LoadSampleBank(buf, flags);
	if (r == 0) {
		sprintf(buf, g_68a4f4, name);
		r = sb_LoadSampleBank(buf, flags);
	}
	return r;
}
