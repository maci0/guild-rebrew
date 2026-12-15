void* sbs_FindSet(int);
int sbs_CountSetEntries(int);

/* ADDRESS: GOLDTL 0x00423ce0 */
int sbs_CalcSetDataSize(int set_id)
{
	int* entry;
	int result;

	result = 0;
	entry = sbs_FindSet(set_id);
	if (entry != 0) {
		result = entry[0xd] + sbs_CountSetEntries(set_id) * 12;
	}
	return result;
}
