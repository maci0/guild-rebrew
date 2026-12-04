#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>

// SIZE 0x6a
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

extern struct netinfo nt_LocalSessionInfo;
// SIZE 0x70
struct netslot {
	struct netinfo info;
	int x;
};

extern struct netslot nt_PublishedSessionSlot;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_s_slash_s_dot_net[];
extern char main_CitiesDataPath[];
extern unsigned char gm_PlayerCount;
extern short nt_ServerPort;
extern float d3_ViewportZFar;
// SIZE 4
struct shortpair {
	short lo;
	short hi;
};


void __cdecl d2_ClearBackdropResource(void);
int __cdecl sprintf(char*, const char*, ...);
void __cdecl d3_SetViewport(float, float, float, float, int, int, int, int, int);
void __cdecl d2_ClearSurface(int);
void __cdecl d2_SetBackdropResource(int);

int __cdecl d2_HostNetworkGame(void)
{
	if (d2_ChoosePlayerCount() != 0) {
		d2_ClearBackdropResource();
		if (d2_RunChooseCityDialog(1, 1) != 0) {
			sprintf(ls_NetworkSavePath, str_s_slash_s_dot_net, main_CitiesDataPath, d2_SelectedPlayerName);
			strcpy(nt_IniHostName, "127.0.0.1");
			(*(int*)&gm_ClientModeFlags) |= 0x10;
			nt_LocalSessionInfo.mode = *(char*) &(*(int*)&gm_PlayerCount);
			nt_LocalSessionInfo.size = 0x6a;
			nt_LocalSessionInfo.a = 1;
			nt_LocalSessionInfo.b = 1;
			nt_LocalSessionInfo.port = nt_ServerPort;
			strcpy(nt_LocalSessionInfo.name, d2_SelectedPlayerName);
			nt_PublishedSessionSlot.info = nt_LocalSessionInfo;
			nt_PublishedSessionSlot.x = 0x3f;
			d3_SetViewport((d3_ViewportRight_2 - d3_ViewportLeft_2), (d3_ViewportBottom_2 - d3_ViewportTop_2), d3_ViewportLeft_2,
			    d3_ViewportTop_2, (*(int*)&d3_ViewportZNear), (*(int*)&d3_ViewportZFar), (*(int*)&d3_ProjectionDist), (*(struct shortpair*)&d2_ScreenHeight).hi, (*(struct shortpair*)&d2_ScreenHeight).lo);
			return 1;
		}
	}
	d2_ClearSurface(d2_ScreenSurface);
	d2_SetBackdropResource(0x797);
	return 0;
}
