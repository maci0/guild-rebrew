/* ADDRESS: GOLD 0x004bda60 */
/* ADDRESS: GOLDTL 0x004be300 */
/* ADDRESS: GOLDDETL 0x004abe80 */
/* ADDRESS: GOLDDE 0x004bda60 */
int d2_FindLinkedRecordIndex(char* p, char* target)
{
	int n;

	for (n = 0; p != 0; n++) {
		if (target == p) {
			return n;
		}
		p = *(char**) (p + 0x3c);
	}
	return n;
}
