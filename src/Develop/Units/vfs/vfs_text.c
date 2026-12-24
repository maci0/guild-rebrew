/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
/* clang-format on */

#ifdef REBREW_GOLD
#define VA_42D630 ((int) txt_FindTextBank)
#else
#define VA_42D630 ((int) txt_FindTextBank)
#endif

typedef struct {
	char name[0x60];
	int first;
	int count;
	char* text;
	char pad6c[8];
} TEXT_BANK_ENTRY;

extern char txt_TextRecords[][0x50];
/* clang-format off */
#include "Develop/Units/vfs/txt_text_entries.h"
extern int txt_FindTextBank(const char* name);
extern int txt_FindTextBank(const char* name);
/* clang-format on */
typedef struct VFS_DIR VFS_DIR;
extern VFS_DIR* vfs_RootDir;

int txt_FindTextBank(const char* name);
void* vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
void vfs_fseek(void* f, int off, int whence);
int vfs_ReadData(char* buf, int size, int count, char* f);
void CloseVfsStream(void* f);
int* m_alloc(int size, const char* tag);
void m_FreeTracked(void* p);

/* ADDRESS: GOLD 0x0042e2e0 */
/* ADDRESS: GOLDTL 0x0042d630 */
/* ADDRESS: GOLDDETL 0x004275d0 */
/* ADDRESS: GOLDDE 0x0042e2e0 */
int txt_FindTextBank(const char* name)
{
	int i;

	for (i = 0; i < 128; i++) {
		if (strcmpi(txt_TextBanks[i], name) == 0 && txt_TextBanks[i][0] != 0) {
			return i;
		}
	}
	return -1;
}

/* Reloads a text bank from its language resource file. */
/* ADDRESS: GOLD 0x0042e360 */
/* ADDRESS: GOLDTL 0x0042d6b0 */
/* ADDRESS: GOLDDETL 0x00427650 */
/* ADDRESS: GOLDDE 0x0042e360 */
int txt_ReloadTextFile(const char* name)
{
	int idx;
	void* f;
	int i;
	int n;
	int size;
	int* ofs;
	char path[0x100];

	idx = txt_FindTextBank(name);
	if (idx == -1) {
		return 0;
	}
	sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, ((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].name);
	f = vfs_Tfopen(path, "rb", vfs_RootDir);
	if (f == 0) {
		return 0;
	}
	vfs_fseek(f, 0, 0);
	vfs_ReadData((char*) &n, 4, 1, f);
	vfs_ReadData((char*) &((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first, 4, 1, f);
	vfs_ReadData((char*) &((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].count, 4, 1, f);
	ofs = m_alloc(n * 4, "txt_txt:txt_ReloadTextFile:PointerTable");
	vfs_ReadData((char*) ofs, n * 4, 1, f);
	for (i = 0; i < n; i++) {
		vfs_ReadData(txt_TextRecords[((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first + i], 0x50, 1, f);
	}
	for (i = 0; i < n; i++) {
		vfs_ReadData((char*) &txt_EntryVariantKinds[((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first + i], 1, 1, f);
	}
	vfs_ReadData((char*) &size, 4, 1, f);
	((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].text = (char*) m_alloc(size, "txt_txt:txt_ReloadTextFile:Pointer");
	vfs_ReadData(((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].text, size, 1, f);
	for (i = 0; i < n; i++) {
		txt_TextEntries[((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first + i] =
			((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].text + ofs[i];
	}
	CloseVfsStream(f);
	m_FreeTracked(ofs);
	return 1;
}
