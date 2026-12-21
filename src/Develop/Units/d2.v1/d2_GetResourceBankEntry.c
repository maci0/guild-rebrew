/* ADDRESS: GOLD 0x0047cb60 */
/* ADDRESS: GOLDDE 0x0047cb70 */
int d2_GetResourceBankEntry(int obj, unsigned int idx)
{
	if (obj == 0) {
		return 0;
	}
	return *(int*) (obj + 0x45 + (idx & 0xffff) * 4) + obj;
}
