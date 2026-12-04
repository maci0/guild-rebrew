

#include <string.h>

// SIZE 0x2c
typedef struct Rec {
	int id;
	int x4;
	int x8;
	char name[0x10];
	char text[0x10];
} Rec;

// SIZE 0x10
typedef struct Table {
	int n_first;
	int n_second;
	Rec* first;
	Rec* second;
} Table;

extern struct VFS_DIR* vfs_RootDir;
extern char str_hmt_CreateBinaryFile[];

void* __cdecl vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
unsigned int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream);
#include "Develop/Units/vfs/vfs.h"
void* __cdecl m_alloc(int size, char* tag);
void __cdecl m_FreeTracked(void* p);

#define HISTORICAL_MAGIC 0x68466153

/* Loads /gamedata/ai/historical.dfn into the two record tables; on any
 * failure both tables are freed and emptied and -1 is returned. */
/* ADDRESS: GOLDDE 0x0049af40 */
int __cdecl ai_LoadHistoricalDfn(Table* t)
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
	if (vfs_ReadData((char*) &t->n_first, 4, 1, f) <= 0) {
		goto fail_close;
	}
	if (vfs_ReadData((char*) &t->n_second, 4, 1, f) <= 0) {
		goto fail_close;
	}
	if (t->n_first <= 0 || t->n_second <= 0) {
		goto fail_close;
	}
	if (t->second != 0) {
		m_FreeTracked(t->second);
		t->second = 0;
	}
	if (t->first != 0) {
		m_FreeTracked(t->first);
		t->first = 0;
	}
	t->second = m_alloc(t->n_second * sizeof(Rec), str_hmt_CreateBinaryFile);
	if (t->second == 0) {
		goto fail_close;
	}
	t->first = m_alloc(t->n_first * sizeof(Rec), str_hmt_CreateBinaryFile);
	if (t->first == 0) {
		goto fail_close;
	}
	memset(t->second, 0, t->n_second * sizeof(Rec));
	memset(t->first, 0, t->n_first * sizeof(Rec));
	for (i = 0; i < t->n_first; i++) {
		if (vfs_ReadData((char*) &t->first[i].id, 4, 1, f) <= 0
			|| vfs_ReadData((char*) &t->first[i].x4, 4, 1, f) <= 0
			|| vfs_ReadData((char*) &t->first[i].x8, 4, 1, f) <= 0
			|| vfs_ReadData(t->first[i].name, 0x10, 1, f) <= 0
			|| vfs_ReadData(t->first[i].text, 0x10, 1, f) <= 0) {
			goto fail_close;
		}
	}
	for (i = 0; i < t->n_second; i++) {
		if (vfs_ReadData((char*) &t->second[i].id, 4, 1, f) <= 0
			|| vfs_ReadData((char*) &t->second[i].x4, 4, 1, f) <= 0
			|| vfs_ReadData((char*) &t->second[i].x8, 4, 1, f) <= 0
			|| vfs_ReadData(t->second[i].name, 0x10, 1, f) <= 0
			|| vfs_ReadData(t->second[i].text, 0x10, 1, f) <= 0) {
			goto fail_close;
		}
	}
	CloseVfsStream(f);
	return 0;
fail_close:
	CloseVfsStream(f);
fail:
	if (t->second != 0) {
		m_FreeTracked(t->second);
		t->second = 0;
	}
	if (t->first != 0) {
		m_FreeTracked(t->first);
		t->first = 0;
	}
	t->n_first = 0;
	t->n_second = 0;
	return -1;
}
