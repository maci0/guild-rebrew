#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

/* SIZE 0x6a */
struct NT_SESSION_INFO {
	short a;
	short b;
	short record_size;
	char player_name[0x20];
	char player_count;
	char pad;
	short server_port;
	char rest[0x40];
};

extern struct NT_SESSION_INFO nt_LocalSessionInfo;
/* SIZE 0x70 */
struct NT_PUBLISHED_SESSION_SLOT {
	struct NT_SESSION_INFO info;
	int slot_state;
};

extern struct NT_PUBLISHED_SESSION_SLOT nt_PublishedSessionSlot;
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char main_CitiesDataPath[];
extern short nt_ServerPort;
/* SIZE 4 */
struct shortpair {
	short lo;
	short hi;
};

void d2_ClearBackdropResource(void);
int sprintf(char*, const char*, ...);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
void d2_ClearSurface(int);
void d2_SetBackdropResource(int);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(void);
#define d2_ClearBackdropResource d2_NoOp
#endif

/* ADDRESS: GOLDDE 0x005328f0 */
int d2_StartLocalSessionSetup(void)
{
	if (d2_ChoosePlayerCount() != 0) {
		d2_ClearBackdropResource();
		if (d2_RunChooseCityDialog(1, 1) != 0) {
			sprintf(ls_NetworkSavePath, "%s/%s.net", main_CitiesDataPath, d2_SelectedPlayerName);
			strcpy(nt_IniHostName, "127.0.0.1");
			(*(int*) &gm_ClientModeFlags) |= 0x10;
			nt_LocalSessionInfo.player_count = *(char*) &(*(int*) &gm_PlayerCount);
			nt_LocalSessionInfo.record_size = 0x6a;
			nt_LocalSessionInfo.a = 1;
			nt_LocalSessionInfo.b = 1;
			nt_LocalSessionInfo.server_port = nt_ServerPort;
			strcpy(nt_LocalSessionInfo.player_name, d2_SelectedPlayerName);
			nt_PublishedSessionSlot.info = nt_LocalSessionInfo;
			nt_PublishedSessionSlot.slot_state = 0x3f;
			d3_SetViewport(
				(d3_ViewportRight_2 - d3_ViewportLeft_2),
				(d3_ViewportBottom_2 - d3_ViewportTop_2),
				d3_ViewportLeft_2,
				d3_ViewportTop_2,
				(*(int*) &d3_ViewportZNear),
				(*(int*) &d3_ViewportZFar),
				(*(int*) &d3_ProjectionDist),
				(*(struct shortpair*) &d2_ScreenHeight).hi,
				(*(struct shortpair*) &d2_ScreenHeight).lo
			);
			return 1;
		}
	}
	d2_ClearSurface(d2_ScreenSurface);
	d2_SetBackdropResource(0x797);
	return 0;
}
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

/* SIZE 0x6a */
struct NT_SESSION_INFO {
	short a;
	short b;
	short record_size;
	char player_name[0x20];
	char player_count;
	char pad;
	short server_port;
	char rest[0x40];
};

extern struct NT_SESSION_INFO nt_LocalSessionInfo;
/* SIZE 0x70 */
struct NT_PUBLISHED_SESSION_SLOT {
	struct NT_SESSION_INFO info;
	int slot_state;
};

extern struct NT_PUBLISHED_SESSION_SLOT nt_PublishedSessionSlot;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char main_CitiesDataPath[];
extern short nt_ServerPort;

void d2_ClearBackdropResource(void);
int sprintf(char*, const char*, ...);
void d3_SetViewport(float, float, float, float, int, int, int, int, int);
void d2_ClearSurface(int);
void d2_SetBackdropResource(int);

/* ADDRESS: GOLDDETL 0x00520c90 */
int d2_StartLocalSessionSetup(void)
{
	if (d2_ChoosePlayerCount() != 0) {
		d2_ClearBackdropResource();
		if (d2_RunChooseCityDialog(1, 1) != 0) {
			sprintf(ls_NetworkSavePath, "%s/%s.net", main_CitiesDataPath, d2_SelectedPlayerName);
			strcpy(nt_IniHostName, "127.0.0.1");
			(*(int*) &gm_ClientModeFlags) |= 0x10;
			nt_LocalSessionInfo.player_count = *(char*) &(*(int*) &gm_PlayerCount);
			nt_LocalSessionInfo.record_size = 0x6a;
			nt_LocalSessionInfo.a = 1;
			nt_LocalSessionInfo.b = 1;
			nt_LocalSessionInfo.server_port = nt_ServerPort;
			strcpy(nt_LocalSessionInfo.player_name, d2_SelectedPlayerName);
			nt_PublishedSessionSlot.info = nt_LocalSessionInfo;
			nt_PublishedSessionSlot.slot_state = 0x3f;
			d3_SetViewport(
				(d3_ViewportRight_2 - d3_ViewportLeft_2),
				(d3_ViewportBottom_2 - d3_ViewportTop_2),
				d3_ViewportLeft_2,
				d3_ViewportTop_2,
				(*(int*) &d3_ViewportZNear),
				(*(int*) &d3_ViewportZFar),
				(*(int*) &d3_ProjectionDist),
				d2_ViewportWidth,
				d2_ScreenHeight
			);
			return 1;
		}
	}
	d2_ClearSurface(d2_ScreenSurface);
	d2_SetBackdropResource(0x797);
	return 0;
}
#endif
