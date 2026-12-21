extern unsigned short io_KeyTranslateTable[];

/* ADDRESS: GOLDDETL 0x00410270 */
/* ADDRESS: GOLDDE 0x00410560 */
char io_TranslateKeyCode(int shift, int ctrl, int alt, char key)
{
	int k;
	int i;

	k = key;
	if (k == 'R') {
		return '0';
	}
	if (k == 'O') {
		return '1';
	}
	if (k == 'P') {
		return '2';
	}
	if (k == 'Q') {
		return '3';
	}
	if (k == 'K') {
		return '4';
	}
	if (k == 'L') {
		return '5';
	}
	if (k == 'M') {
		return '6';
	}
	if (k == 'G') {
		return '7';
	}
	if (k == 'H') {
		return '8';
	}
	if (k == 'I') {
		return '9';
	}
	if (k == 'J') {
		return '-';
	}
	if (k == 'N') {
		return '+';
	}
	if (shift != 0) {
		k |= 0x100;
	}
	if (ctrl != 0) {
		k |= 0x200;
	}
	if (alt != 0) {
		k |= 0x400;
	}
	for (i = 0; i < 0x100; i++) {
		if (io_KeyTranslateTable[i] == k) {
			return i;
		}
	}
	return 0;
}
