/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
#include <string.h>
/* clang-format on */

struct VFS_DIR;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern int vfs_ReadData(char* buf, int size, int count, char* stream);
extern int vfs_fseek(char* stream, int offset, int origin);
extern int ReportClientMessage(char* text);

/* Loader of one text table set: finds the next free name slot, opens the
 * record file for it, then reads counts, pointer tables and record payloads
 * into the slot. Native body ends at 0x42dabe (extent 0x240). */
#if defined(REBREW_GOLDDETL)
#define TEXT_FILE_SLOTS ((int) txt_TextBanks)
#define TEXT_FILE_SLOTS_END 0x1445a80
#define TEXT_POINTERS ((int) txt_TextEntries)
#else
#define TEXT_FILE_SLOTS ((int) txt_TextBanks)
#define TEXT_FILE_SLOTS_END 0x14a0b20
#define TEXT_POINTERS ((int) txt_TextEntries)
#endif

/* ADDRESS: GOLDTL 0x0042d880 */
/* ADDRESS: GOLDDETL 0x00427820 */
unsigned int txt_loadTextFile(char* name)
{
	register int i;
	int a;
	int b;
	void* table;
	int* pcount;
	char path[0x104];
	char msg[0x100];
	char* rec;
	void* stream;
	int count;
	char* q;
	char ch;
	int* dst;
	int base;
	int limit;

	i = 0;
	count = 0;
	a = count;
	b = count;
	rec = (char*) TEXT_FILE_SLOTS;
	while (1) {
		if (*rec == 0) {
			break;
		}
		rec += 0x74;
		i++;
		if ((int) rec >= TEXT_FILE_SLOTS_END) {
			return 0;
		}
	}
	if (i >= 0x80) {
		return 0;
	}
	{
		sprintf(path, "textbin_%s\\%s.res", main_IniLanguage, name);
		stream = vfs_Tfopen(path, "rb", vfs_RootDir);
		if (!stream) {
			sprintf(msg, "Could not open textfile:%s", path);
			ReportClientMessage(msg);
			return 0;
		}
		vfs_fseek(stream, 0, 0);
		q = name;
		i *= 0x74;
		rec = (char*) (TEXT_FILE_SLOTS + i);
		do {
			ch = *q;
			rec[q - name] = ch;
			q++;
		} while (ch);
		vfs_ReadData((char*) &a, 4, 1, stream);
		rec = (char*) (TEXT_FILE_SLOTS + i + 0x60);
		vfs_ReadData((char*) rec, 4, 1, stream);
		pcount = (int*) (TEXT_FILE_SLOTS + i + 0x64);
		vfs_ReadData((char*) pcount, 4, 1, stream);
		table = m_alloc(a * 4, "txt_txt:txt_loadTextFile:PointerTable");
		vfs_ReadData(table, 4, a, stream);
		for (count = 0; count < a; count++) {
			vfs_ReadData((char*) &txt_TextRecords[*(volatile int*) rec + count], 0x50, 1, stream);
		}
		for (count = 0; count < a; count++) {
			vfs_ReadData((char*) &txt_EntryVariantKinds[*(volatile int*) rec + count], 1, 1, stream);
		}
		vfs_ReadData((char*) &b, 4, 1, stream);
		*(int*) (TEXT_FILE_SLOTS + i + 0x68) = (int) m_alloc(b, "txt_txt:txt_loadTextFile:Pointer");
		vfs_ReadData((char*) *(int*) (TEXT_FILE_SLOTS + i + 0x68), b, 1, stream);
		limit = a;
		count = 0;
		if (limit > 0) {
			dst = (int*) (txt_TextEntries + *(volatile int*) rec);
			base = *(volatile int*) (TEXT_FILE_SLOTS + i + 0x68);
			for (; limit > count; count++) {
				*dst = ((int*) table)[count] + base;
				dst++;
			}
		}
		if (*pcount > txt_EntryCount + 1) {
			txt_EntryCount = *pcount + 1;
		}
		CloseVfsStream(stream);
		m_FreeTracked(table);
		return 1;
	}
	return 0;
}
