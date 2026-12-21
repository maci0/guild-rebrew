extern void* tp_d2_GoldSelectedControl;
extern char* d2_GoldControlTable;
extern int d2_GoldSelectionHoverAnchorY;
extern int d2_GoldSavedMouseBottomBound;
extern int d2_GoldSavedMouseTopBound;
extern int io_GoldMouseBottomBound;
extern int io_GoldMouseTopBound;
/* ADDRESS: GOLD 0x00477520 */
/* ADDRESS: GOLDDE 0x00477530 */
void d2_ResetSelectedControl(void)
{
	int control_index;

	if (tp_d2_GoldSelectedControl != 0) {
		control_index = *(int*) ((char*) tp_d2_GoldSelectedControl + 0x134);
		*(int*) (d2_GoldControlTable + control_index * 187 * 4 + 0x2c) = 0;
		tp_d2_GoldSelectedControl = 0;
		if (d2_GoldSelectionHoverAnchorY != -1) {
			d2_GoldSelectionHoverAnchorY = -1;
			io_GoldMouseBottomBound = d2_GoldSavedMouseBottomBound;
			io_GoldMouseTopBound = d2_GoldSavedMouseTopBound;
		}
	}
}
