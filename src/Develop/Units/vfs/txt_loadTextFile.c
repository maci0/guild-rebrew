#include <string.h>

struct VFS_DIR;
extern struct VFS_DIR* vfs_RootDir;
#include "Develop/DieGildeAddOn/game/game_data.h"

extern int __cdecl CloseVfsStream(void* stream);
extern int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream);
extern int __cdecl vfs_fseek(char* stream, int offset, int origin);
extern void* __cdecl vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root);
extern void* __cdecl m_alloc(unsigned int size, const char* tag);
extern void __cdecl m_FreeTracked(void* ptr);
extern int __cdecl ReportClientMessage(char* text);

/* Loader of one text table set: finds the next free name slot, opens the
 * record file for it, then reads counts, pointer tables and record payloads
 * into the slot. Native body ends at 0x42dabe (extent 0x240). */
#if defined(REBREW_GOLDDE)
#define TEXT_FILE_SLOTS 0x1442080
#define TEXT_FILE_SLOTS_END 0x1445a80
#define TEXT_RECORDS 0xff7f00
#define TEXT_POINTERS 0x144a280
#else
#define TEXT_FILE_SLOTS 0x149d120
#define TEXT_FILE_SLOTS_END 0x14a0b20
#define TEXT_RECORDS 0x1053000
#define TEXT_POINTERS 0x14a5320
#endif

/* ADDRESS: GOLDTL 0x0042d880 */
/* ADDRESS: GOLDDE 0x00427820 */
unsigned int __cdecl txt_loadTextFile(char* name)
{
	int a;
	int b;
	void* table;
	int* pcount;
	int* pc;
	char path[0x104];
	char msg[0x100];
	char* rec;
	void* stream;
	int count;
	int i; char* q; char ch; int* dst; int base;

	count = 0;
	i = 0; a = 0;
	b = 0;
	rec = (char*) TEXT_FILE_SLOTS;
	do {
		if (*rec == 0)
			goto found;
		rec += 0x74;
		count++;
	} while ((int) rec < TEXT_FILE_SLOTS_END);
	return 0;
found:
	if (count >= 0x80)
		return 0;
	sprintf(path, "textbin_%s\\%s.res", "german", name);
	stream = vfs_Tfopen(path, "rb", vfs_RootDir);
	if (!stream) {
		sprintf(msg, "Could not open textfile:%s", path);
		ReportClientMessage(msg);
		return 0;
	}
	vfs_fseek(stream, 0, 0);
	rec = (char*) (TEXT_FILE_SLOTS + count * 0x74);
	pc = (int*) (rec + 0x60);
	q = name; do { ch = *q; rec[q - name] = ch; q++; } while (ch);
	vfs_ReadData((char*) &a, 4, 1, stream);
	vfs_ReadData((char*) pc, 4, 1, stream);
	pcount = (int*) (rec + 0x64);
	vfs_ReadData((char*) pcount, 4, 1, stream);
	table = m_alloc(a * 4, "txt_txt:txt_loadTextFile:PointerTable");
	vfs_ReadData(table, 4, a, stream);
	for (i = 0; i < a; i++)
		vfs_ReadData((char*) ((*(int*) (rec + 0x60) + i) * 0x50 + TEXT_RECORDS),
		    0x50, 1, stream);
	for (i = 0; i < a; i++)
		vfs_ReadData((char*) &g_11bb000[*(int*) (rec + 0x60) + i],
		    1, 1, stream);
	vfs_ReadData((char*) &b, 4, 1, stream);
	*(int*) (rec + 0x68) = (int) m_alloc(b, "txt_txt:txt_loadTextFile:Pointer");
	vfs_ReadData((char*) *(int*) (rec + 0x68), b, 1, stream);
	if (a >= 1) { dst = (int*) ((*pc) * 4 + TEXT_POINTERS); base = *(int*) (rec + 0x68); for (i = 0; i < a; i++, dst++)
		*dst =
		    ((int*) table)[i] + base; }
	if (*pcount > txt_EntryCount + 1)
		txt_EntryCount = *pcount + 1;
	CloseVfsStream(stream);
	m_FreeTracked(table);
	return 1;
}
