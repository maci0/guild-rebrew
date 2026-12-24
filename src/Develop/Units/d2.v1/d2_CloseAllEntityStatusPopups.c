extern int d2_EntityStatusPopupWinIds[0x20];

void d2_CloseWindow(int);

/* ADDRESS: GOLDDETL 0x004bcf60 */
/* ADDRESS: GOLDDE 0x004cec00 */
void d2_CloseAllEntityStatusPopups(void)
{
	int slot;
	int window;

	for (slot = (int) &d2_EntityStatusPopupWinIds; slot < ((int) &d2_EntityStatusPopupWinIds + 0x80); slot += 4) {
		window = *(int*) slot;
		if (window != -1) {
			d2_CloseWindow(window);
			*(int*) slot = -1;
		}
	}
}
