/* ADDRESS: GOLDTL 0x004f1840 */
/* ADDRESS: GOLDDETL 0x004dd930 */
int gv_IsGraveSlotFree(int unused, char* slot)
{
	return *(int*) (slot + 4) == -1;
}
