/* ADDRESS: GOLD 0x00475fe0 */
/* ADDRESS: GOLDDE 0x00475ff0 */
int d2_GetWindowChildByIndex(int form_id, int window_index)
{
	if (window_index > *(int*) (0xfb11a4 + form_id * 171 * 4) || window_index < 0) {
		return -1;
	}
	return *(int*) (0xfb1024 + (window_index + form_id * 171) * 4);
}
