#if defined(REBREW_GOLD)
#define NETWORK_SAVE_READ_MODE 0x5f1084
#elif defined(REBREW_GOLDDE)
#define NETWORK_SAVE_READ_MODE 0x620094
#else
#define NETWORK_SAVE_READ_MODE 0x6750e8
#endif

/* Loads the network savegame header and publishes the net slot record. */

#include <stdio.h>
#include <string.h>

/* SIZE 0x6a */
struct netinfo {
	short a;
	short b;
	short size;
	char name[0x20];
	char mode;
	char pad;
	short port;
	char rest[0x40];
};

/* SIZE 0x70 */
struct netslot {
	struct netinfo info;
	int x;
};

extern struct netinfo nt_LocalSessionInfo;
extern struct netslot g_9baa70;

extern char g_7e21a0[];
extern char g_7e2000[];
extern char g_6a1ea4[];
extern char g_6a3a1c[];
extern char g_9bada0[];
extern char g_9badb0[];
extern int vfs_RootDir;
extern int gm_ClientModeFlags;
extern unsigned char gm_PlayerCount;
extern short nt_ServerPort;
extern int g_9badc0;
extern int g_9badc4;
extern int g_9badc8;
extern int g_9badcc;

void* __cdecl vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
int __cdecl d2_RunLoadNetworkGameDialog(void);
int __cdecl ls_LoadSavegameHeader(void* stream, char* dest);
int __cdecl CloseVfsStream(void* stream);

#if defined(REBREW_GOLD)
#define nt_LocalSessionInfo (*(struct netinfo*)0x75e6e0)
#define g_9baa70 (*(struct netslot*)0x936470)
#define g_7e21a0 ((char*)0x75e360)
#define g_7e2000 ((char*)0x75e1c0)
#define g_6a1ea4 ((char*)0x623168)
#define g_6a3a1c ((char*)0x624b44)
#define g_9bada0 ((char*)0x9367a0)
#define g_9badb0 ((char*)0x9367b0)
#define vfs_RootDir (*(int*)0x6333fc)
#define gm_ClientModeFlags (*(int*)0x6f23f8)
#define gm_PlayerCount (*(unsigned char*)0x6248a4)
#define nt_ServerPort (*(short*)0x75e6c4)
#define g_9badc0 (*(int*)0x9367c0)
#define g_9badc4 (*(int*)0x9367c4)
#define g_9badc8 (*(int*)0x9367c8)
#define g_9badcc (*(int*)0x9367cc)
#endif
/* ADDRESS: GOLDTL 0x00539600 */
/* ADDRESS: GOLDDE 0x00520e00 */
/* ADDRESS: GOLD 0x00532ae0 */
int __cdecl ls_LoadNetworkSaveHeader(void)
{
	char hdr[0xfc];
	char path[0x104];
	void* f;
	unsigned int i;
	char c;

	if (d2_RunLoadNetworkGameDialog()) {
		sprintf(path, g_6a1ea4, g_7e21a0);
		f = vfs_Tfopen(path, (char*) NETWORK_SAVE_READ_MODE, (struct VFS_DIR*) vfs_RootDir);
		if (f != 0) {
			ls_LoadSavegameHeader(f, hdr);
			gm_PlayerCount = hdr[0x31];
			memcpy(g_7e2000, g_6a3a1c, 10);
			gm_ClientModeFlags |= 0x50;
			nt_LocalSessionInfo.mode = gm_PlayerCount;
			nt_LocalSessionInfo.size = 0x6a;
			nt_LocalSessionInfo.a = 1;
			nt_LocalSessionInfo.b = 4;
			nt_LocalSessionInfo.port = nt_ServerPort;
			i = 0;
			do {
				c = hdr[5 + i];
				nt_LocalSessionInfo.name[i] = c;
				i++;
			} while (c != 0);
			i = 0;
			do {
				c = g_7e21a0[i];
				nt_LocalSessionInfo.rest[i] = c;
				i++;
			} while (c != 0);
			memcpy(nt_LocalSessionInfo.rest + 0x20, hdr + 0x78, 0x20);
			g_9baa70.info = nt_LocalSessionInfo;
			memset(g_9bada0, 0, 0x30);
			g_9baa70.x = 0x7f;
			g_9badc0 = *(int*) (hdr + 0x60) & 0xff;
			g_9badc4 = *(int*) (hdr + 0x6c) & 0xff;
			i = 0;
			do {
				c = hdr[0x40 + i];
				g_9bada0[i] = c;
				i++;
			} while (c != 0);
			if (*(int*) hdr >= 0x10054) {
				i = 0;
				do {
					c = hdr[0x50 + i];
					g_9badb0[i] = c;
					i++;
				} while (c != 0);
				g_9badc8 = *(int*) (hdr + 0x63) & 0xff;
				g_9badcc = *(int*) (hdr + 0x64);
			}
			CloseVfsStream(f);
			return 1;
		}
	}
	return 0;
}
#if !defined(REBREW_GOLD)
unsigned char _dpad_7e2520[480];
#endif
