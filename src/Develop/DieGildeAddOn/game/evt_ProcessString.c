extern char str_evt_ProcessString_Missing[29];
char* strchr(const char* s, int c);
char* strncpy(char* dst, const char* src, unsigned int n);
void evt_LogScriptError(char* s, int a, char* fmt);

/* ADDRESS: GOLDTL 0x00427000 */
int evt_ProcessString(char* msg, char* src, char* dst)
{
	char* quote;
	char* semi;
	unsigned int n;

	quote = strchr(src, 0x22);
	semi = strchr(src, 0x3b);
	if (quote != 0) {
		if ((unsigned int) semi < (unsigned int) quote) {
			evt_LogScriptError(msg, 0, str_evt_ProcessString_Missing);
			return 0;
		}
	}
	n = (quote - src);
	strncpy(dst, src, n);
	dst[n] = 0;
	return (int) (quote + 1);
}
