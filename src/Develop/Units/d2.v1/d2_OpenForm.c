int d2_LoadForm(int a, int b, int c);
void d2_CenterForm(int r, int n);

/* ADDRESS: GOLDTL 0x00471130 */
int d2_OpenForm(short a, short b, int c)
{
	int r;

	r = d2_LoadForm(a, b, c);
	if (r != -1) {
		d2_CenterForm(r, 3);
	}
	return r;
}
