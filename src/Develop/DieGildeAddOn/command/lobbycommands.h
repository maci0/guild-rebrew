/* Client state of the lobby, defined in lobbycommands.c. The header and its names are inferred. */
#ifndef LOBBYCOMMANDS_H
#define LOBBYCOMMANDS_H

#include "Develop/Units/net/nt_session_info.h"

/* The state lb_GetSessionState hands out. */
struct LB_SESSION_STATE {
	int active;
	int changed;
	int left; /* a leave command arrived with its flag set */
};
/* SIZE 0xc */

/* The chosen session: d2_ShowServerBrowser copies a whole host record here. */
struct LB_SELECTED_SESSION {
	char address[0x10];
	struct NT_SESSION_INFO info;
	int slot_state;
};
/* SIZE 0x80 */

/* The local player as the network savegame names them; cleared as a whole. */
struct LB_SAVED_PLAYER {
	char first_name[0x10];
	char last_name[0x10];
	int flags;
	int difficulty;
	int map_or_speed;
	int start_year;
};
/* SIZE 0x30 */

extern struct LB_SELECTED_SESSION d2_BrowserSelectedHost;
extern struct LB_SAVED_PLAYER lb_SavedPlayerConfig;

#endif
