/* ADDRESS: GOLD 0x004fec10 */
int gm_UpdateCityMarketStock(void)
{
	int* arr_5d;
	int* arr_14;
	int* arr_10;
	unsigned short* entry;
	unsigned short* table;
	char* ptr_1bc8;
	int result;

	arr_5d = (int*) 0x6f1bc8;
	arr_14 = (int*) 0x6f1bc8;
	arr_10 = (int*) 0x6f1bc8;

	if (arr_5d[0x5d] == 0) {
		goto L_574;
	}

	entry = (unsigned short*) arr_5d[0x14];
	table = (unsigned short*) arr_5d[0x5d];

	if (*entry != 0) {
		while (*table != 0) {
			table++;
		}
		*table = *entry;
		arr_14[0x14] = *entry;
	}

	ptr_1bc8 = (char*) 0x6f1bc8;
	if (ptr_1bc8 != 0) {
		result = arr_5d[0x14];
		if (result != 0) {
			arr_10[0x10] = result;
		}
	}

L_574:
	return 0;
}
