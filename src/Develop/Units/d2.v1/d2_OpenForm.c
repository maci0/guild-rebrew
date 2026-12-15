int d2_LoadForm(int x, int y, int form_name);
void d2_CenterForm(int form_handle, int mode);

/* ADDRESS: GOLDTL 0x00471130 */
int d2_OpenForm(short x, short y, int form_name)
{
	int form_handle;

	form_handle = d2_LoadForm(x, y, form_name);
	if (form_handle != -1) {
		d2_CenterForm(form_handle, 3);
	}
	return form_handle;
}
