extern int d2_EntityStatusPopupWinIds[0x20];

void d2_CloseWindow(int);

/* ADDRESS: GOLDDETL 0x004bcf60 */
void d2_CloseAllEntityStatusPopups(void)
{
	int a;
	int v;

	for (a = (int) &d2_EntityStatusPopupWinIds; a < ((int) &d2_EntityStatusPopupWinIds + 0x80); a += 4) {
		v = *(int*) a;
		if (v != -1) {
			d2_CloseWindow(v);
			*(int*) a = -1;
		}
	}
}
