extern char* txt_TextEntries[];
int main_RunFrameLoop(int, int);
int RegisterStatusText(int, int, int);
void d2_RunSeanceAction(int);

extern int sv_ClickedObjekt;
/* ADDRESS: GOLD 0x00587960 */
/* ADDRESS: GOLDDE 0x005876a0 */
void d2_RunSeanceContactDialog(int a)
{
	int r;
	int g;

	if (main_RunFrameLoop((int) d2_RunSeanceContactDialog, 0x67fff) == 0) {
		return;
	}
	do {
		r = RegisterStatusText(0x62a83c, *(int*) ((char*) txt_TextEntries + 0x105a4), 0x16);
		g = sv_ClickedObjekt;
		if (g != 0 && g == r) {
			d2_RunSeanceAction(a);
		}
	} while (main_RunFrameLoop((int) d2_RunSeanceContactDialog, 0x67fff) != 0);
}
