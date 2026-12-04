extern int g_67fca8;
extern int g_67fca4;
extern unsigned char hst_HistoryTextActive;
extern int gm_GameTime;
extern int gm_CurrentYear;
extern int hst_HistoryTextCursor;
extern int hst_HistoryTextSize;

int __cdecl hst_ParseDate(int pos, int n, int* out, int a1);
void __cdecl hst_ParseText_Real(char* out, int pos);

#if defined(REBREW_GOLD)
#define g_67fca8 hst_HistoryTextCursor
#define g_67fca4 hst_HistoryTextSize
#define gm_GameTime gm_CurrentYear
#endif

/* ADDRESS: GOLDTL 0x004b33c0 */
/* ADDRESS: GOLDDE 0x004a16e0 */
int __cdecl hst_ReadDueText(int a0, char* textOut)
{
	int v5;
	int v4[4];
	int diff;

	do {
		if (hst_HistoryTextActive == 0)
			goto inactive;
		if (hst_ParseDate(g_67fca8, 3, v4, a0) == 0)
			goto parse_err;
		diff = gm_GameTime - v4[0];
		if (diff == 1) {
			v5 = 1;
			hst_ParseText_Real(textOut, g_67fca8 + 1);
			if (*textOut == 0)
				v5 = 6;
		} else {
			if (diff <= 1) {
				v5 = 2;
				return v5;
			}
			v5 = 0;
		}
		g_67fca8 += 3;
		if (g_67fca4 < g_67fca8)
			hst_HistoryTextActive = 0;
	} while (v5 == 0 || v5 == 6);
	return v5;
inactive:
	return 3;
parse_err:
	hst_HistoryTextActive = 0;
	return 4;
}
