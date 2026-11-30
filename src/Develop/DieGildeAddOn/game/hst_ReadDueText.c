extern int g_67fca8;
extern int g_67fca4;
extern unsigned char hst_HistoryTextActive;
extern int gm_GameTime;

int __cdecl hst_ParseDate(int pos, int n, int* out, int a1);
void __cdecl hst_ParseText_Real(char* out, int pos);

/* ADDRESS: GOLDTL 0x004b33c0 */
/* ADDRESS: GOLDDE 0x004a16e0 */
int __cdecl hst_ReadDueText(int a0, char* textOut)
{
	int v5;
	int v4[4];
	int diff;

	do {
		if (hst_HistoryTextActive != 0) {
			if (hst_ParseDate(g_67fca8, 3, v4, a0) != 0) {
				diff = gm_GameTime - v4[0];
				if (diff == 1) {
					v5 = 1;
					hst_ParseText_Real(textOut, g_67fca8 + 1);
					if (*textOut == 0)
						v5 = 6;
				} else if (diff > 1) {
					v5 = 0;
				} else {
					v5 = 2;
					break;
				}
				g_67fca8 += 3;
				if (g_67fca4 < g_67fca8)
					hst_HistoryTextActive = 0;
			} else {
				hst_HistoryTextActive = 0;
				return 4;
			}
		} else {
			return 3;
		}
	} while (v5 == 0 || v5 == 6);
	return v5;
}
