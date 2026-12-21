#include <string.h>

/* SIZE 0x2c */
typedef struct Rec {
	int id;
	int begin;
	int end;
	char nname[0x10];
	char vname[0x10];
} Rec;

/* SIZE 0x10 */
typedef struct Table {
	int n_first;
	int n_second;
	Rec* first;
	Rec* second;
} Table;

extern char str_hmt_CreateBinaryFile[];

unsigned int vfs_ReadData(char* buf, int size, int count, char* stream);
#include "Develop/Units/vfs/vfs.h"
void* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);

#define HISTORICAL_MAGIC 0x68466153

/* Loads /gamedata/ai/historical.dfn into the two record tables; on any
 * failure both tables are freed and emptied and -1 is returned. */
/* ADDRESS: GOLD 0x004acae0 */
/* ADDRESS: GOLDDE 0x004acae0 */
int ai_LoadHistoricalDfn(void* tArg)
{
	int magic;
	void* f;
	int i;

	magic = HISTORICAL_MAGIC;
	f = vfs_Tfopen("/gamedata/ai/historical.dfn", "rb", vfs_RootDir);
	if (f == 0) {
		goto fail;
	}
	if (vfs_ReadData((char*) &magic, 4, 1, f) <= 0 || magic != HISTORICAL_MAGIC) {
		goto fail_close;
	}
	if (vfs_ReadData((char*) &((Table*) tArg)->n_first, 4, 1, f) <= 0) {
		goto fail_close;
	}
	if (vfs_ReadData((char*) &((Table*) tArg)->n_second, 4, 1, f) <= 0) {
		goto fail_close;
	}
	if (((Table*) tArg)->n_first <= 0 || ((Table*) tArg)->n_second <= 0) {
		goto fail_close;
	}
	if (((Table*) tArg)->second != 0) {
		m_FreeTracked(((Table*) tArg)->second);
		((Table*) tArg)->second = 0;
	}
	if (((Table*) tArg)->first != 0) {
		m_FreeTracked(((Table*) tArg)->first);
		((Table*) tArg)->first = 0;
	}
	((Table*) tArg)->second = m_alloc(((Table*) tArg)->n_second * sizeof(Rec), str_hmt_CreateBinaryFile);
	if (((Table*) tArg)->second == 0) {
		goto fail_close;
	}
	((Table*) tArg)->first = m_alloc(((Table*) tArg)->n_first * sizeof(Rec), str_hmt_CreateBinaryFile);
	if (((Table*) tArg)->first == 0) {
		goto fail_close;
	}
	memset(((Table*) tArg)->second, 0, ((Table*) tArg)->n_second * sizeof(Rec));
	memset(((Table*) tArg)->first, 0, ((Table*) tArg)->n_first * sizeof(Rec));
	for (i = 0; i < ((Table*) tArg)->n_first; i++) {
		if (vfs_ReadData((char*) &((Table*) tArg)->first[i].id, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &((Table*) tArg)->first[i].begin, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &((Table*) tArg)->first[i].end, 4, 1, f) <= 0 ||
			vfs_ReadData(((Table*) tArg)->first[i].nname, 0x10, 1, f) <= 0 ||
			vfs_ReadData(((Table*) tArg)->first[i].vname, 0x10, 1, f) <= 0) {
			goto fail_close;
		}
	}
	for (i = 0; i < ((Table*) tArg)->n_second; i++) {
		if (vfs_ReadData((char*) &((Table*) tArg)->second[i].id, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &((Table*) tArg)->second[i].begin, 4, 1, f) <= 0 ||
			vfs_ReadData((char*) &((Table*) tArg)->second[i].end, 4, 1, f) <= 0 ||
			vfs_ReadData(((Table*) tArg)->second[i].nname, 0x10, 1, f) <= 0 ||
			vfs_ReadData(((Table*) tArg)->second[i].vname, 0x10, 1, f) <= 0) {
			goto fail_close;
		}
	}
	CloseVfsStream(f);
	return 0;
fail_close:
	CloseVfsStream(f);
fail:
	if (((Table*) tArg)->second != 0) {
		m_FreeTracked(((Table*) tArg)->second);
		((Table*) tArg)->second = 0;
	}
	if (((Table*) tArg)->first != 0) {
		m_FreeTracked(((Table*) tArg)->first);
		((Table*) tArg)->first = 0;
	}
	((Table*) tArg)->n_first = 0;
	((Table*) tArg)->n_second = 0;
	return -1;
}
