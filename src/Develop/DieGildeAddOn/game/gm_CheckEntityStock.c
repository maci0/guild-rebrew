int gm_QueryEntitySum(int, int);
void io_FormatTextBuffer(void*, int, ...);
int d2_ShowModalMessageBox(void*, int);

/* ADDRESS: GOLDDETL 0x0050f2d0 */
/* ADDRESS: GOLDDE 0x00521040 */
int gm_CheckEntityStock(void* entity, int amount, int item_id)
{
	char buf[0x40];

	if (gm_QueryEntitySum(*(int*) ((char*) entity + 0x178), item_id) < amount && amount != 0) {
		io_FormatTextBuffer(buf, 0x75, (unsigned char) item_id);
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	return 1;
}
