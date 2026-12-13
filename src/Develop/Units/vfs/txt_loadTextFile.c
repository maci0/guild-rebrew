#include <string.h>

struct VFS_DIR;
struct TEXT_BANK_ENTRY {
	char name[0x60];
	int first;
	int count;
	char *text;
	char pad[8];
};
extern struct TEXT_BANK_ENTRY g_149d120[128];
extern char g_1053000[][0x50];
extern int g_11bb000[];
extern int g_14a5320[];
extern int g_6b7f98;
extern struct VFS_DIR *g_6b7fdc;
extern int sprintf(char *buffer, const char *format, ...);
extern void *vfs_Tfopen(char *path, char *mode, struct VFS_DIR *root);
extern void ReportClientMessage(const char *msg);
extern int vfs_fseek(char *s, int off, int whence);
extern int vfs_ReadData(char *buf, int size, int count, char *stream);
extern void *m_alloc(unsigned int size, const char *file_and_line);
extern int CloseVfsStream(void *stream);
extern void m_FreeTracked(void *ptr);
/* ADDRESS: GOLDTL 0x0042d880 */
/* ADDRESS: GOLDDE 0x00427820 */
unsigned int txt_loadTextFile(char *name)
{
	int a;
	int b;
	int *table;
	int *pcount;
	char path[260];
	char msg[256];
	int *pfirst;
	char *stream;
	char *p;
	int idx;
	int i;

	i = 0;
	idx = 0;
	a = 0;
	b = 0;
	p = (char *)g_149d120;
	do {
		if (*p == '\0')
			break;
		p += 0x74;
		idx++;
		if ((int)p >= (int)(g_149d120 + 128))
			return 0;
	} while ((int)p < (int)(g_149d120 + 128));
	if (idx >= 0x80)
		return 0;
	sprintf(path, "textbin_%s\\%s.res", "german", name);
	stream = vfs_Tfopen(path, "rb", g_6b7fdc);
	if (stream == 0) {
		sprintf(msg, "Could not open textfile:%s", path);
		ReportClientMessage(msg);
		return 0;
	}
	vfs_fseek(stream, 0, 0);
	strcpy(g_149d120[idx].name, name);
	vfs_ReadData((char *)&a, 4, 1, stream);
	pfirst = &g_149d120[idx].first;
	vfs_ReadData((char *)pfirst, 4, 1, stream);
	pcount = &g_149d120[idx].count;
	vfs_ReadData((char *)pcount, 4, 1, stream);
	table = (int *)m_alloc(a * 4, "txt_txt:txt_loadTextFile:PointerTable");
	vfs_ReadData((char *)table, 4, a, stream);
	for (i = 0; i < a; i++)
		vfs_ReadData(g_1053000[*pfirst + i], 0x50, 1, stream);
	for (i = 0; i < a; i++)
		vfs_ReadData((char *)&g_11bb000[*pfirst + i], 1, 1, stream);
	vfs_ReadData((char *)&b, 4, 1, stream);
	g_149d120[idx].text = (char *)m_alloc(b, "txt_txt:txt_loadTextFile:Pointer");
	vfs_ReadData(g_149d120[idx].text, b, 1, stream);
	for (i = 0; i < a; i++)
		g_14a5320[*pfirst + i] = (int)g_149d120[idx].text + table[i];
	if (*pcount > g_6b7f98 + 1)
		g_6b7f98 = *pcount + 1;
	CloseVfsStream(stream);
	m_FreeTracked(table);
	return 1;
}
