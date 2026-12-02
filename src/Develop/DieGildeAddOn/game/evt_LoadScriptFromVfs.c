

#include <string.h>

typedef struct {
	char name[0x100];
	int id;
	int f104;
	char pad108[8];
	int f110;
	int f114;
	char pad118[4];
	char *src;
	int srclen;
	char pad124[4];
	int vars[0x2c0];
	int fc28;
	int ndebug;
	int *debug;
	char *stack;
	char *sp;
	char padc3c[0x20];
	int fc5c;
	int fc60;
	char padc64[0x2c];
	int fc90;
	char padc94[4];
} Script;
// SIZE 0xc98

extern struct VFS_DIR* vfs_RootDir;
extern int g_14cb430;
extern int g_14c93a0[0x800];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int evt_ActiveContextId;
extern int g_6791cc;
extern char g_6790c8[];

void* __cdecl vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/vfs/vfs.h"
char *__cdecl m_alloc(int, char *);
int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream);
int __cdecl evt_NormalizeScriptSource(char *, char *, int *);
void __cdecl m_FreeTracked(void *);

#if defined(REBREW_GOLD)
/* Native Gold script table, scratch debug lines and script ID counter. */
#define g_14cb430 (*(int *)0x14602f0)
#define g_14c93a0 ((int *)0x145e260)
#define g_6791cc (*(int *)0x5f8434)
#define g_6790c8 ((char *)0x5f8330)
#define evt_NormalizeScriptSource ((int (__cdecl *)(char *, char *, int *))0x4282a0)
#endif

/* Inferred name: loads and normalizes a VFS script resource. */
Script *__cdecl evt_LoadScriptFromVfs(char *name)
{
	void *f;
	char *out;
	char msg[0x200];
	Script *sc;
	char *tmp;
	int len;
	int i;

	f = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (f == 0) {
		sprintf(msg, "evt_LoadScript: Could not open t_vfs_file: %s!", name);
		ReportClientMessage(msg);
		return 0;
	}
	for (i = 0; i < 0x80; i++) {
		if (((Script*)evt_ScriptSlots)[i].name[0] == 0) {
			break;
		}
	}
	if (i >= 0x80) {
		sprintf(msg, "evt_LoadScript: Could not load script %s, because too many scripts are currently in memory!", name);
		CloseVfsStream(f);
		return 0;
	}
	g_14cb430 = i;
	sc = &((Script*)evt_ScriptSlots)[i];
	tmp = m_alloc(0xfa01, "ect_LoadScript:tmp");
	out = m_alloc(0xfa01, "ect_LoadScript:output");
	memset(out, 0, 0xfa01);
	memset(tmp, 0, 0xfa01);
	vfs_ReadData(tmp, 0xfa00, 1, f);
	CloseVfsStream(f);
	len = evt_NormalizeScriptSource(tmp, out, g_14c93a0);
	for (sc->ndebug = 0; sc->ndebug < 0x800; sc->ndebug++) {
		if (g_14c93a0[sc->ndebug] == -1) {
			break;
		}
	}
	sc->debug = (int *) m_alloc(sc->ndebug * 4, "evt:debuginfo");
	memcpy(sc->debug, g_14c93a0, sc->ndebug * 4);
	sc->src = m_alloc(len + 1, "evt_LoadScript:sc->SourceCode");
	sc->srclen = len + 1;
	sc->f114 = 0;
	sc->f110 = 0;
	sc->fc28 = 0;
	strcpy(sc->src, out);
	strcpy(sc->name, name + strlen(g_6790c8));
	memset(sc->vars, 0, sizeof(sc->vars));
	if (tmp != 0) {
		m_FreeTracked(tmp);
	}
	if (out != 0) {
		m_FreeTracked(out);
	}
	sc->sp = sc->stack = m_alloc(0x400, "evt:stack");
	sc->fc90 = d3_CurrentContextIndex;
	sc->f104 = evt_ActiveContextId;
	sc->fc60 = 0;
	sc->fc5c = 0;
	sc->id = g_6791cc;
	g_6791cc++;
	return sc;
}
