#include <stdio.h>
#include <string.h>

extern char str_rb[3];

char* m_alloc(int size, const char* tag);

/* ADDRESS: GOLDTL 0x00479f70 */
char* d2_LoadShapeBank(const char* bank_path)
{
	FILE* bank_file;
	int bank_size;
	char* bank_bytes;

	bank_file = fopen(bank_path, str_rb);
	if (!bank_file) {
		return 0;
	}
	fseek(bank_file, 0, SEEK_END);
	bank_size = ftell(bank_file);
	fseek(bank_file, 0, SEEK_SET);
	bank_bytes = m_alloc(bank_size, "d2:shp:GrabShape:Bank");
	memset(bank_bytes, 0, bank_size);
	fread(bank_bytes, bank_size, 1, bank_file);
	fclose(bank_file);
	return bank_bytes;
}
