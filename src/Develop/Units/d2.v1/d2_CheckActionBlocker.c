void io_FormatTextBuffer(void*, int, ...);
int d2_ShowModalMessageBox(void*, int);

/* ADDRESS: GOLDDETL 0x0050f220 */
/* ADDRESS: GOLDDE 0x00520f90 */
int d2_CheckActionBlocker(void* obj, int value)
{
	char buf[0x80];

	if (*(int*) ((char*) obj + 0x194) < value && value != 0) {
		io_FormatTextBuffer(buf, 0x74, value);
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	return 1;
}
