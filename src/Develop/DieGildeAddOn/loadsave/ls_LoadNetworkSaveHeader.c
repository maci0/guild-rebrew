#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_rb[3];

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
extern struct netslot nt_PublishedSessionSlot;

extern char ls_NetworkSavePath[];
extern char nt_IniHostName[];
extern char str_gamedata_network_s_SAV[];
extern char str_127_0_0_1[];
extern char lb_SavedPlayerFirstName[];
extern char lb_SavedPlayerLastName[];
extern int vfs_RootDir;
extern int gm_ClientModeFlags;
extern unsigned char gm_PlayerCount;
extern short nt_ServerPort;
extern int lb_NetSessionFlags;
extern int lb_NetSessionDifficulty;
extern int lb_NetSessionMapOrSpeed;
extern int lb_NetSessionStartYear;

void* __cdecl vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
int __cdecl CloseVfsStream(void* stream);

#if defined(REBREW_GOLD)
#define nt_LocalSessionInfo (*(struct netinfo*)0x75e6e0)
#define nt_PublishedSessionSlot (*(struct netslot*)0x936470)
#define ls_NetworkSavePath ((char*)0x75e360)
#define nt_IniHostName ((char*)0x75e1c0)
#define str_gamedata_network_s_SAV ((char*)0x623168)
#define str_127_0_0_1 ((char*)0x624b44)
#define lb_SavedPlayerFirstName ((char*)0x9367a0)
#define lb_SavedPlayerLastName ((char*)0x9367b0)
#define vfs_RootDir (*(int*)0x6333fc)
#define gm_ClientModeFlags (*(int*)0x6f23f8)
#define gm_PlayerCount (*(unsigned char*)0x6248a4)
#define nt_ServerPort (*(short*)0x75e6c4)
#define lb_NetSessionFlags (*(int*)0x9367c0)
#define lb_NetSessionDifficulty (*(int*)0x9367c4)
#define lb_NetSessionMapOrSpeed (*(int*)0x9367c8)
#define lb_NetSessionStartYear (*(int*)0x9367cc)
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
		sprintf(path, str_gamedata_network_s_SAV, ls_NetworkSavePath);
		f = vfs_Tfopen(path, str_rb, (struct VFS_DIR*) vfs_RootDir);
		if (f != 0) {
			ls_LoadSavegameHeader(f, hdr);
			gm_PlayerCount = hdr[0x31];
			memcpy(nt_IniHostName, str_127_0_0_1, 10);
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
				c = ls_NetworkSavePath[i];
				nt_LocalSessionInfo.rest[i] = c;
				i++;
			} while (c != 0);
			memcpy(nt_LocalSessionInfo.rest + 0x20, hdr + 0x78, 0x20);
			nt_PublishedSessionSlot.info = nt_LocalSessionInfo;
			memset(lb_SavedPlayerFirstName, 0, 0x30);
			nt_PublishedSessionSlot.x = 0x7f;
			lb_NetSessionFlags = *(int*) (hdr + 0x60) & 0xff;
			lb_NetSessionDifficulty = *(int*) (hdr + 0x6c) & 0xff;
			i = 0;
			do {
				c = hdr[0x40 + i];
				lb_SavedPlayerFirstName[i] = c;
				i++;
			} while (c != 0);
			if (*(int*) hdr >= 0x10054) {
				i = 0;
				do {
					c = hdr[0x50 + i];
					lb_SavedPlayerLastName[i] = c;
					i++;
				} while (c != 0);
				lb_NetSessionMapOrSpeed = *(int*) (hdr + 0x63) & 0xff;
				lb_NetSessionStartYear = *(int*) (hdr + 0x64);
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
