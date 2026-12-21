/* clang-format off */
extern char* txt_TextEntries[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

extern int ReportClientMessage(char* text);
int vfs_ReadData(char* buffer, int size, int count, char* file);
struct VFS_DIR;
void* vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root);
int vfs_fseek(char* stream, int offset, int origin);
int CloseVfsStream(void* stream);
extern struct VFS_DIR* vfs_RootDir;
extern char txt_TextRecords[][0x50];

typedef struct TEXT_BANK_ENTRY {
	char name[0x60];
	int first;
	int count;
	char* text;
	char pad[8];
} TEXT_BANK_ENTRY;

/* Gold txt_loadTextFile (GOLDTL 0x42d880): loads one text table set into the
 * next free 0x74-byte name slot at 0x1431fc0. The VFS root 0x6333fc and the
 * highest id (txt_EntryCount, 0x6333b8) has no Gold data row yet (DATA TODO). */
/* ADDRESS: GOLD 0x0042e530 */
/* ADDRESS: GOLDDE 0x0042e530 */
unsigned int txt_LoadTextPointerTable(char* name)
{
	int i;
	int idx;
	int n;
	int size;
	char* f;
	int* ofs;
	char path[0x104];
	char msg[0x100];

	i = 0;
	idx = 0;
	n = 0;
	size = 0;
	for (idx = 0; idx < 0x80; idx++) {
		if (((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].name[0] == 0) {
			break;
		}
	}
	if (idx >= 0x80) {
		return 0;
	}
	sprintf(path, "textbin_%s\\%s.res", "german", name);
	f = vfs_Tfopen(path, "rb", vfs_RootDir);
	if (f == 0) {
		sprintf(msg, "Could not open textfile:%s", path);
		ReportClientMessage(msg);
		return 0;
	}
	vfs_fseek(f, i, i);
	strcpy(((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].name, name);
	vfs_ReadData((char*) &n, 4, 1, f);
	vfs_ReadData((char*) &((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first, 4, 1, f);
	vfs_ReadData((char*) &((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].count, 4, 1, f);
	ofs = m_alloc(n * 4, "txt_txt:txt_loadTextFile:PointerTable");
	vfs_ReadData((char*) ofs, 4, n, f);
	for (i = 0; i < n; i++) {
		vfs_ReadData(txt_TextRecords[((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first + i], 0x50, 1, f);
	}
	for (i = 0; i < n; i++) {
		vfs_ReadData((char*) &txt_EntryVariantKinds[((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first + i], 1, 1, f);
	}
	vfs_ReadData((char*) &size, 4, 1, f);
	((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].text = (char*) m_alloc(size, "txt_txt:txt_loadTextFile:Pointer");
	vfs_ReadData(((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].text, size, 1, f);
	for (i = 0; i < n; i++) {
		txt_TextEntries[((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].first + i] =
			((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].text + ofs[i];
	}
	if (((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].count > txt_EntryCount + 1) {
		txt_EntryCount = ((TEXT_BANK_ENTRY*) txt_TextBanks)[idx].count + 1;
	}
	CloseVfsStream(f);
	m_FreeTracked(ofs);
	return 1;
}
