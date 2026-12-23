extern char d2_AuxiliaryDialogSlots[16][56];
/* ADDRESS: GOLDTL 0x005bebc0 */
void d2_ResetAuxiliaryDialogSlots(void)
{
	int a;

	for (a = ((int) d2_AuxiliaryDialogSlots + 0x10); a < ((int) &d2_AuxiliaryDialogSlots + 0x390); a += 0x38) {
		*(int*) (a - 0x10) = 0;
		*(int*) a = -1;
		*(int*) (a + 0x10) = -1;
	}
}
