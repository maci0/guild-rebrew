#include "DieGildeAddOn/ai/ai_storage.h"
#if defined(REBREW_SERVER)
extern unsigned char
	srv_ConnectionSlots[22566276]; /* 9 slots of stride 0x264264; owner bss_late.c, ends at srv_MaxPlayers */
#include "../../Units/Error/error.h"
#include "command.h"

#include <stdio.h>
#include <string.h>

/* SIZE 0x24 */
typedef struct {
	int count;
	int ids[8];
} LB_PLAYER_ID_LIST;

/* ADDRESS: SERVERDE 0x10013220 */
int lb_ExPlayerlist(unsigned int* player, unsigned char* msg)
{
	LB_PLAYER_ID_LIST list;
	unsigned int* conn;
	int result;

	if ((*player & 0x6000) != 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x244, "invalid client state", 1);
		*msg = 2;
		result = srv_PutConnSCommand(player, msg);
		return (result + 1 == 0) ? -1 : 0;
	}
	memset(&list, 0, sizeof(list));
	list.count = 0;
	for (conn = (unsigned int*) srv_ConnectionSlots; (int) conn < (int) srv_ConnectionSlots + 0x1321320;
		 conn = (unsigned int*) ((char*) conn + 0x264264)) {
		if ((*conn & 1) == 0) {
			continue;
		}
		if ((*conn & 0x200) == 0) {
			continue;
		}
		list.ids[list.count] = conn[1];
		list.count++;
	}
	memcpy((char*) msg + 0x14, &list, sizeof(list));
	result = srv_PutConnSCommand(player, msg);
	if (result == -1) {
		return -1;
	}
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x258, "Got lb_ExPlayerlist", 1);
	return 0;
}

/* Lobby handler: sends the lobby configuration (map, rules,
 * game settings) to a requesting client. */

/* ADDRESS: SERVERDE 0x100132c0 */
int lb_ExPlayerReadyStatus(unsigned int* player, unsigned char* msg)
{
	int value;
	int result;
	unsigned char* conn;

	if ((*player & 0x6000) != 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x264, "invalid client state", 1);
		*msg = 2;
		result = srv_PutConnSCommand(player, msg);
		return (result + 1 == 0) ? -1 : 0;
	}
	if (*(int*) ((char*) player + 4) != *(int*) (msg + 0x14)) {
		*msg = 2;
		result = srv_PutConnSCommand(player, msg);
		return (result + 1 == 0) ? -1 : 0;
	}
	if ((unsigned int) *(int*) (msg + 0x18) > 1) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x279, "invalid client data", 1);
		*msg = 2;
		result = srv_PutConnSCommand(player, msg);
		return (result + 1 == 0) ? -1 : 0;
	}
	value = *(int*) (msg + 0x18);
	*(int*) ((char*) player + 0x264210) = value;
	if (value != 0) {
		*player |= 0x800;
	}
	else {
		*player &= ~0x800;
	}
	for (conn = (unsigned char*) srv_ConnectionSlots; (int) conn < (int) srv_ConnectionSlots + 0x1321320;
		 conn += 0x264264) {
		if ((*(unsigned int*) conn & 1) == 0) {
			continue;
		}
		if ((*(unsigned int*) conn & 0x200) == 0) {
			continue;
		}
		result = srv_PutConnSCommand((unsigned int*) conn, msg);
		if (result == -1) {
			return -1;
		}
	}
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x28c, "Got lb_ExPlayerReadyStatus", 1);
	return 0;
}

extern int srv_MaxPlayers;

/* Lobby handler: sends the current player list to a client.
 * Iterates player slots and writes connection info into the
 * response packet. */

/* ADDRESS: SERVERDE 0x10013370 */
int lb_ExPlayerHasJoined(char* player, char* msg)
{
	PlayerSlot* slot;
	PlayerSlot* slot2;
	unsigned int flags;
	int count;
	int* slot_cursor;
	int arr[8];
	char buf[0x100];
	char* m14;
	int n;

	flags = *(unsigned int*) player;
	if ((flags & 0x4000) != 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x29a, "invalid client state", 1);
		msg[0] = 2;
		return srv_PutConnSCommand((unsigned int*) player, (unsigned char*) msg) == -1 ? -1 : 0;
	}
	else if ((flags & 0x2000) == 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x2a4, "invalid client state", 1);
		msg[0] = 2;
		return srv_PutConnSCommand((unsigned int*) player, (unsigned char*) msg) == -1 ? -1 : 0;
	}
	else {
		goto join;
	}

join:
	count = 0;
	for (slot = (PlayerSlot*) srv_ConnectionSlots; (int) slot < (int) srv_ConnectionSlots + 0x1321320;
		 slot = (PlayerSlot*) ((char*) slot + 0x264264)) {
		flags = slot->flags;
		if ((flags & 1) && (flags & 0x200) && !(flags & 0x2000)) {
			count++;
		}
	}
	if (count >= srv_MaxPlayers) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x2b1, "Game is full", 1);
		msg[0] = 2;
		if (srv_PutConnSCommand((unsigned int*) player, (unsigned char*) msg) == -1) {
			return -1;
		}
		cm_ClosePlayerConnection((unsigned int*) player);
		return 0;
	}

	m14 = msg + 0x14;
	slot = (PlayerSlot*) srv_ConnectionSlots;
#if defined(REBREW_SERVERDE)
	*(unsigned int*) (m14 + 4) = 0;
	{
		for (; (int) slot - (int) srv_ConnectionSlots < 0x1321320; slot = (PlayerSlot*) ((char*) slot + 0x264264)) {
			flags = slot->flags;
			if ((flags & 1) && (flags & 0x200) && (char*) slot != player &&
				*(int*) ((char*) slot + 0x264218) == *(int*) (m14 + 0xc)) {
				n = 8;
				arr[0] = 0;
				arr[1] = 0;
				arr[2] = 0;
				arr[3] = 0;
				arr[4] = 0;
				arr[5] = 0;
				arr[6] = 0;
				arr[7] = 0;
				slot_cursor = arr;
				slot2 = (PlayerSlot*) srv_ConnectionSlots;
				do {
					flags = slot2->flags;
					if ((flags & 1) && (flags & 0x200) && (char*) slot2 != player) {
						if (*(int*) ((char*) slot2 + 0x264218) >= 0 && *(int*) ((char*) slot2 + 0x264218) < 8) {
							*slot_cursor = 1;
						}
					}
					slot2 = (PlayerSlot*) ((char*) slot2 + 0x264264);
					slot_cursor++;
					n--;
				} while (n != 0);
				count = 0;
				while (count < 8) {
					if (arr[count] == 0) {
						*(unsigned int*) (m14 + 0xc) = count;
						break;
					}
					count++;
				}
				break;
			}
		}
	}
#else
	*(unsigned int*) (m14 + 4) = 0;
	for (; (int) slot < (int) srv_ConnectionSlots + 0x1321320; slot = (PlayerSlot*) ((char*) slot + 0x264264)) {
		flags = slot->flags;
		if ((flags & 1) && (flags & 0x200) && (char*) slot != player &&
			*(int*) ((char*) slot + 0x264218) == *(int*) (m14 + 0xc)) {
			arr[0] = 0;
			arr[1] = 0;
			arr[2] = 0;
			arr[3] = 0;
			arr[4] = 0;
			arr[5] = 0;
			arr[6] = 0;
			arr[7] = 0;
			for (slot_cursor = arr, slot2 = (PlayerSlot*) srv_ConnectionSlots;
				 (int) slot2 < (int) srv_ConnectionSlots + 0x1321320;
				 slot2 = (PlayerSlot*) ((char*) slot2 + 0x264264), slot_cursor++) {
				flags = slot2->flags;
				if ((flags & 1) && (flags & 0x200) && (char*) slot2 != player) {
					if (*(int*) ((char*) slot2 + 0x264218) >= 0 && *(int*) ((char*) slot2 + 0x264218) < 8) {
						*slot_cursor = 1;
					}
				}
			}
			count = 0;
			while (count < 8) {
				if (arr[count] == 0) {
					*(unsigned int*) (m14 + 0xc) = count;
					break;
				}
				count++;
			}
			break;
		}
	}
#endif

	sprintf(buf, "lb_ExPlayerHasJoined: before <<memcpy>>: %i", *(unsigned int*) player);
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x2dd, buf, 1);
	memcpy((char*) player + 0x26420c, m14, 87);
	sprintf(buf, "lb_ExPlayerHasJoined: after <<memcpy>>: %i", *(unsigned int*) player);
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x2e2, buf, 1);
	*(unsigned int*) player &= ~0x2000;
	sprintf(buf, "lb_ExPlayerHasJoined: before <<srv_PutConnSCommand>>: %i", *(unsigned int*) player);
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x2e7, buf, 1);

	for (slot = (PlayerSlot*) srv_ConnectionSlots; (int) slot < (int) srv_ConnectionSlots + 0x1321320;
		 slot = (PlayerSlot*) ((char*) slot + 0x264264)) {
		flags = slot->flags;
		if ((flags & 1) && (flags & 0x200)) {
			if (srv_PutConnSCommand((unsigned int*) slot, (unsigned char*) msg) == -1) {
				return -1;
			}
		}
	}

	sprintf(buf, "lb_ExPlayerHasJoined: status on exit: %i", *(unsigned int*) player);
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x2ef, buf, 1);
	return 0;
}

/* Broadcasts a connection-state change to all active lobby
 * connections. Returns 0 on success, -1 on failure. */

/* ADDRESS: SERVERDE 0x100135b0 */
int lb_BroadcastStateChange(unsigned int* a, unsigned int* b, unsigned char* c)
{
	unsigned int status;
	unsigned int* conn;

	status = *a;
	if (status & 0x6000) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x2fc, "invalid client state", 1);
		*(unsigned char*) b = 2;
		return srv_PutConnSCommand(a, (unsigned char*) b) == -1 ? -1 : 0;
	}

	*a = status | 0x3000;
	*(unsigned int*) ((char*) b + 0x14) = a[1];
	if (*a & 0x400) {
		*(unsigned int*) ((char*) b + 0x18) = 1;
	}
	else {
		*(unsigned int*) ((char*) b + 0x18) = 0;
	}

	for (conn = (unsigned int*) srv_ConnectionSlots; (int) conn < (int) srv_ConnectionSlots + 0x1321320;
		 conn = (unsigned int*) ((char*) conn + 0x264264)) {
		status = *conn;
		if ((status & 1) && (status & 0x200)) {
			if (srv_PutConnSCommand(conn, (unsigned char*) b) == -1) {
				return -1;
			}
		}
	}
	return 0;
}

/* ADDRESS: SERVERDE 0x10013640 */
int lb_ExPlayerRecordBroadcast(unsigned int* player, unsigned char* msg)
{
	int result;
	unsigned char* conn;
	unsigned char* rec;

	if ((*player & 0x6000) != 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x31d, "invalid client state", 1);
#endif
		*msg = 2;
		result = srv_PutConnSCommand(player, msg);
		return (result + 1 == 0) ? -1 : 0;
	}
	rec = msg + 0x14;
	if (*(int*) (player + 1) != *(int*) rec) {
		*msg = 2;
		result = srv_PutConnSCommand(player, msg);
		return (result + 1 == 0) ? -1 : 0;
	}
#if defined(REBREW_SERVERDE)
	for (conn = (unsigned char*) srv_ConnectionSlots; (int) conn - (int) srv_ConnectionSlots < 0x1321320;
		 conn += 0x264264) {
		if ((*(unsigned int*) conn & 1) != 0 && (*(unsigned int*) conn & 0x200) != 0 &&
			conn != (unsigned char*) player) {
			if (*(int*) (conn + 0x264218) == *(int*) (rec + 0xc)) {
				*(int*) (rec + 0xc) = *(int*) ((char*) player + 0x264218);
				break;
			}
		}
	}
#else
	for (conn = (unsigned char*) srv_ConnectionSlots; (int) conn < (int) srv_ConnectionSlots + 0x1321320;
		 conn += 0x264264) {
		if ((*(unsigned int*) conn & 1) == 0) {
			continue;
		}
		if ((*(unsigned int*) conn & 0x200) == 0) {
			continue;
		}
		if (conn == (unsigned char*) player) {
			continue;
		}
		if (*(int*) (conn + 0x264218) == *(int*) (rec + 0xc)) {
			*(int*) (rec + 0xc) = *(int*) ((char*) player + 0x264218);
			break;
		}
	}
#endif
	*(int*) (rec + 4) = *(int*) ((char*) player + 0x264210);
	memcpy((char*) player + 0x26420c, rec, 0x57);
	for (conn = (unsigned char*) srv_ConnectionSlots;
#if defined(REBREW_SERVERDE)
		 (int) conn < (int) (srv_ConnectionSlots + 0x1321320);
#else
		 (int) conn < (int) srv_ConnectionSlots + 0x1321320;
#endif
		 conn += 0x264264) {
		if ((*(unsigned int*) conn & 1) == 0) {
			continue;
		}
		if ((*(unsigned int*) conn & 0x200) == 0) {
			continue;
		}
		result = srv_PutConnSCommand((unsigned int*) conn, msg);
		if (result == -1) {
			return -1;
		}
	}
	return 0;
}

/* Handles a sync command from a player. If the player's command
 * flags indicate an invalid state, logs it and replies with a
 * "no-op" result. Otherwise scans the entity table for the
 * target entity and copies its record into the message. */

/* ADDRESS: SERVERDE 0x10013720 */
int lb_HandleEntitySync(int player, int msg)
{
	int tab;
	int eid;
	int i;
	char* dst;
	char* message;

	if ((*(unsigned int*) player & 0x6000) != 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x354, "invalid client state", 1);
#endif
		*(char*) msg = 2;
		return (srv_PutConnSCommand((unsigned int*) player, (unsigned char*) msg) == -1) ? -1 : 0;
	}
	/* Reading msg into message before the counters emits the target's schedule: the reload (`mov
	 * edx,[esp+0x14]`), then `xor ecx,ecx` and the table constant, then the two edx-relative reads.
	 * A volatile pin on msg holds the reload in place but drags both edx-relative reads ahead of
	 * the constants (152/163); a plain read lets msvc6 sink them past the constants, as in the
	 * target. `while`, not `do/while`, gives the single-compare loop with the `jl` back-edge. */
	message = (char*) msg;
	i = 0;
	tab = (int) srv_ConnectionSlots + 4;
	eid = *(int*) (message + 0x14);
	dst = message + 0x14;
	while (tab < (int) srv_ConnectionSlots + 0x1321324) {
		if (*(int*) tab == eid) {
			memcpy(dst, (void*) ((int) srv_ConnectionSlots + 0x26420c + (unsigned int) i * 0x264264), 0x57);
			return (srv_PutConnSCommand((unsigned int*) player, (unsigned char*) message) == -1) ? -1 : 0;
		}
		tab += 0x264264;
		i++;
	}
	*message = 2;
	return (srv_PutConnSCommand((unsigned int*) player, (unsigned char*) message) == -1) ? -1 : 0;
}

/* ADDRESS: SERVERDE 0x100137a0 */
int cm_RouteCommand(unsigned int* player, unsigned char* msg)
{
	unsigned int* conn;
	int i;

	if ((*player & 0x6000) != 0) {
#if !defined(REBREW_SERVERDE)
		LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x37b, "invalid client state", 1);
#endif
		*msg = 2;
		return (srv_PutConnSCommand(player, msg) + 1 == 0) ? -1 : 0;
	}
	if (*(unsigned int*) (msg + 0x18) != 0) {
		for (i = 0, conn = (unsigned int*) (srv_ConnectionSlots + 4);
			 (int) conn < (int) srv_ConnectionSlots + 0x1321324;
			 conn = (unsigned int*) ((char*) conn + 0x264264), i++) {
			if (*conn == *(unsigned int*) (msg + 0x18)) {
				if (srv_PutConnSCommand((unsigned int*) ((char*) srv_ConnectionSlots + i * 0x264264), msg) == -1) {
					return -1;
				}
				if (*(unsigned int*) ((char*) srv_ConnectionSlots + 4 + i * 0x264264) !=
						*(unsigned int*) ((char*) player + 4) &&
					srv_PutConnSCommand(player, msg) == -1) {
					return -1;
				}
				return 0;
			}
		}
		*msg = 2;
		return (srv_PutConnSCommand(player, msg) + 1 == 0) ? -1 : 0;
	}
	for (conn = (unsigned int*) srv_ConnectionSlots; (int) conn < (int) srv_ConnectionSlots + 0x1321320;
		 conn = (unsigned int*) ((char*) conn + 0x264264)) {
		if ((*conn & 1) == 0) {
			continue;
		}
		if ((*conn & 0x200) == 0) {
			continue;
		}
		if (srv_PutConnSCommand(conn, msg) == -1) {
			return -1;
		}
	}
	return 0;
}

int lb_ExPlayerHasJoined(unsigned int*, unsigned char*);
int lb_BroadcastStateChange(unsigned int*, unsigned char*);
int lb_HandleEntitySync(unsigned int*, unsigned char*);
int cm_RouteCommand(unsigned int*, unsigned char*);

/* ADDRESS: SERVERDE 0x10013880 */
int lb_ExLobbyServerCommand(unsigned int* player, unsigned char* msg)
{
	char buf[0x80];

	sprintf(buf, "lb_ExLobbyServerCommand: %i", *(unsigned char*) (msg + 0x10));
#if !defined(REBREW_SERVERDE)
	LogMessageInternal("D:\\Develop\\DieGildeAddOn\\command\\lobbycommands.c", 0x3a5, buf, 1);
#endif
	switch (*(int*) (msg + 0x10)) {
	case 0:
		return lb_ExPlayerlist(player, msg);
	case 1:
		return lb_ExPlayerReadyStatus(player, msg);
	case 2:
		return lb_ExPlayerHasJoined(player, msg);
	case 3:
		return lb_BroadcastStateChange(player, msg);
	case 4:
		return lb_ExPlayerRecordBroadcast(player, msg);
	case 5:
		return lb_HandleEntitySync(player, msg);
	case 6:
		return cm_RouteCommand(player, msg);
	}
	return 1;
}

#else

/* The client side of the lobby. */
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/lb_lobby_player_id_table.h"
#include "Develop/DieGildeAddOn/command/lobbycommands.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/text_log_record.h"
#include "Develop/Units/d3/d3_object.h"

#include <stdio.h>
#include <string.h>

#pragma intrinsic(memcpy, memset)

/* A lobby player: client id, ready flag, title at +0x12, name at +0x22. */
#pragma pack(push, 1)
typedef struct {
	int v[21];
	short w;
	char b;
} LB_PLAYER_RECORD;
/* SIZE 0x57 */
#pragma pack(pop)

/* Body of lobby command 6. */
typedef struct {
	int sender_id;
	int channel;
	char text[0x40];
} LB_CHAT_BODY;
/* SIZE 0x48 */

/* Lobby packet 0x5f with command 1 (ready). */
typedef struct {
	int client_id;
	int ready;
} LB_READY_BODY;

typedef struct {
	char kind;
	char pad1[0xf];
	int subcommand;
	LB_READY_BODY info;
	char pad1c[0x80];
} LB_READY_PACKET;

/* Lobby packet 0x5f with command 3 (leave). */
typedef struct {
	char kind;
	char pad1[0xf];
	int subcommand;
	int client_id;
	char pad18[0x84];
} LB_LEAVE_PACKET;

/* Lobby packet 0x5f with command 6 (chat). */
typedef struct {
	char kind;
	char pad1[0xf];
	int subcommand;
	LB_CHAT_BODY info;
	char pad5c[0x40];
} LB_CHAT_PACKET;
/* SIZE 0x9c */

int lb_ChatLogCount = 0;
int lb_ChatLogReadCursor = 0;

#if !defined(REBREW_SERVER)
LOBBY_CHATLINESTORAGE lobby_ChatLineStorage;
int lb_ChatWriteIndex;
LOBBYCOMMANDS_MAINSTATE lobbycommands_MainState;
#endif
int lb_LocalClientId;
int lb_LobbySessionParam;

/* ADDRESS: GOLD 0x004cd350 */
/* ADDRESS: GOLDTL 0x004cded0 */
/* ADDRESS: GOLDDETL 0x004bb6b0 */
/* ADDRESS: GOLDDE 0x004cd350 */
char* lb_FindFreePlayerRecord(void)
{
	int i;
	int a;

	for (i = 0, a = (int) lobbycommands_MainState.lb_PlayerRecords;
		 a < (int) lobbycommands_MainState.lb_PlayerRecords + 0x2b8;
		 a += 0x57, i++) {
		if (*(int*) a == 0) {
			return (char*) ((int) lobbycommands_MainState.lb_PlayerRecords + i * 87);
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cd380 */
/* ADDRESS: GOLDTL 0x004cdf00 */
/* ADDRESS: GOLDDETL 0x004bb6e0 */
/* ADDRESS: GOLDDE 0x004cd380 */
char* lb_FindPlayerRecord(int id)
{
	int i;
	int address;

	if (id == 0) {
		return 0;
	}
	for (i = 0, address = (int) lobbycommands_MainState.lb_PlayerRecords;
		 address < (int) (lobbycommands_MainState.lb_PlayerRecords + 0x2b8);
		 address += 0x57, i++) {
		if (*(int*) address == id) {
			return lobbycommands_MainState.lb_PlayerRecords + i * 87;
		}
	}
	return lb_FindFreePlayerRecord();
}

/* ADDRESS: GOLD 0x004cd3c0 */
/* ADDRESS: GOLDTL 0x004cdf40 */
/* ADDRESS: GOLDDETL 0x004bb720 */
/* ADDRESS: GOLDDE 0x004cd3c0 */
void lb_AppendChatLog(int a, int b, char* s)
{
	char* r;

	r = lb_GetPlayerRecord(a);
	if (r != 0) {
		sprintf(lobby_ChatLineStorage.lb_ChatLogRecords[lb_ChatWriteIndex].text, "%s %s", r + 0x12, r + 0x22);
	}
	else {
		strcpy(lobby_ChatLineStorage.lb_ChatLogRecords[lb_ChatWriteIndex].text, "???????");
	}
	lobby_ChatLineStorage.lb_ChatLogRecords[lb_ChatWriteIndex].scene_entry_id = a;
	lobby_ChatLineStorage.lb_ChatLogRecords[lb_ChatWriteIndex].b = b;
	strcpy(lobby_ChatLineStorage.lb_ChatLogRecords[lb_ChatWriteIndex].name, s);
	lb_ChatWriteIndex++;
	if (lb_ChatWriteIndex >= 15) {
		lb_ChatWriteIndex = 0;
	}
	if (lb_ChatLogCount < 15) {
		lb_ChatLogCount++;
	}
}

/* ADDRESS: GOLD 0x004cd480 */
/* ADDRESS: GOLDTL 0x004ce000 */
/* ADDRESS: GOLDDETL 0x004bb7e0 */
/* ADDRESS: GOLDDE 0x004cd480 */
char* lb_GetFirstChatRecord(void)
{
	if (lb_ChatLogCount != 0) {
		lb_ChatLogReadCursor = lb_ChatWriteIndex - lb_ChatLogCount;
		if (lb_ChatLogReadCursor < 0) {
			lb_ChatLogReadCursor = lb_ChatWriteIndex + 1;
		}
		return (char*) lobby_ChatLineStorage.lb_ChatLogRecords + lb_ChatLogReadCursor * 0x6c;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cd4c0 */
/* ADDRESS: GOLDTL 0x004ce040 */
/* ADDRESS: GOLDDETL 0x004bb820 */
/* ADDRESS: GOLDDE 0x004cd4c0 */
char* lb_GetNextChatRecord(void)
{
	int n;
	int m;

	n = lb_ChatLogReadCursor;
	m = lb_ChatWriteIndex;
	if (n == m) {
		return 0;
	}
	n++;
	lb_ChatLogReadCursor = n;
	if (n == m) {
		return 0;
	}
	if (n == 0xf) {
		n = 0;
		lb_ChatLogReadCursor = n;
	}
	return (char*) lobby_ChatLineStorage.lb_ChatLogRecords + n * 108;
}

/* ADDRESS: GOLD 0x004cd500 */
/* ADDRESS: GOLDTL 0x004ce080 */
/* ADDRESS: GOLDDETL 0x004bb860 */
/* ADDRESS: GOLDDE 0x004cd500 */
void lb_ResetChatLog(void)
{
	lb_ChatWriteIndex = 0;
	lb_ChatLogCount = 0;
}

/* ADDRESS: GOLD 0x004cd510 */
/* ADDRESS: GOLDTL 0x004ce090 */
/* ADDRESS: GOLDDETL 0x004bb870 */
/* ADDRESS: GOLDDE 0x004cd510 */
int lb_AreAllPlayersReady(void)
{
	unsigned int need;
	unsigned int cnt;
	int i;
	char* r;

	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	if (lobbycommands_MainState.d2_BrowserSelectedHost.slot_state == 0x3f) {
		need = lobbycommands_MainState.d2_BrowserSelectedHost.info.player_count;
	}
	else {
		need = lobbycommands_MainState.d2_BrowserSelectedHost.info.player_count;
	}
	if (lobbycommands_MainState.lb_LobbyPlayerIdTable.count < need) {
		return 0;
	}
	cnt = 0;
	for (i = 0; i < 8; i++) {
		if (lobbycommands_MainState.lb_LobbyPlayerIdTable.ids[i] != 0) {
			r = lb_GetPlayerRecord(lobbycommands_MainState.lb_LobbyPlayerIdTable.ids[i]);
			if (r == 0) {
				return 0;
			}
			if (*(int*) (r + 4) == 1) {
				cnt++;
			}
		}
	}
	return cnt == need;
}

/* ADDRESS: GOLD 0x004cd580 */
/* ADDRESS: GOLDTL 0x004ce100 */
/* ADDRESS: GOLDDETL 0x004bb8e0 */
/* ADDRESS: GOLDDE 0x004cd580 */
void lb_InitLobby(int clientId, int sessionParam)
{
	memset(&lobbycommands_MainState.lb_LobbyPlayerIdTable, 0, 0x24);
	memset(lobbycommands_MainState.lb_PlayerRecords, 0, 0x2b8);
	lobbycommands_MainState.lb_SessionState.active = 1;
	lb_LocalClientId = clientId;
	lb_LobbySessionParam = sessionParam;
	lobbycommands_MainState.lb_SessionState.left = 0;
}

/* ADDRESS: GOLDTL 0x004ce150 */
void lb_ResetLobby(void)
{
	memset((void*) &lobbycommands_MainState.lb_LobbyPlayerIdTable, 0, 36);
	memset(lobbycommands_MainState.lb_PlayerRecords, 0, 0x2b8);
	lobbycommands_MainState.lb_SessionState.active = 0;
	lb_LocalClientId = 0;
	lb_LobbySessionParam = 0;
}

/* ADDRESS: GOLD 0x004cd5d0 */
/* ADDRESS: GOLDTL 0x004ce180 */
/* ADDRESS: GOLDDETL 0x004bb930 */
/* ADDRESS: GOLDDE 0x004cd5d0 */
LB_LOBBY_PLAYER_ID_TABLE* lb_GetPlayerList(void)
{
	return &lobbycommands_MainState.lb_LobbyPlayerIdTable;
}

/* ADDRESS: GOLD 0x004cd5e0 */
/* ADDRESS: GOLDTL 0x004ce190 */
/* ADDRESS: GOLDDETL 0x004bb940 */
/* ADDRESS: GOLDDE 0x004cd5e0 */
char* lb_GetPlayerRecord(int clientId)
{
	return lb_FindPlayerRecord(clientId);
}

/* ADDRESS: GOLD 0x004cd5f0 */
/* ADDRESS: GOLDTL 0x004ce1a0 */
/* ADDRESS: GOLDDETL 0x004bb950 */
/* ADDRESS: GOLDDE 0x004cd5f0 */
char* lb_GetLocalPlayerRecord(void)
{
	return lb_FindPlayerRecord(lb_LocalClientId);
}

/* ADDRESS: GOLDTL 0x004ce1b0 */
void lb_ClearChangedFlag(void)
{
	lobbycommands_MainState.lb_SessionState.changed = 0;
}

/* ADDRESS: GOLD 0x004cd600 */
/* ADDRESS: GOLDTL 0x004ce1c0 */
/* ADDRESS: GOLDDETL 0x004bb960 */
/* ADDRESS: GOLDDE 0x004cd600 */
void* lb_GetSessionState(void)
{
	return (void*) &lobbycommands_MainState.lb_SessionState;
}

/* ADDRESS: GOLD 0x004cd610 */
/* ADDRESS: GOLDTL 0x004ce1d0 */
/* ADDRESS: GOLDDETL 0x004bb970 */
/* ADDRESS: GOLDDE 0x004cd610 */
void lb_RequestPlayerList(void)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	*(int*) (buf + 0x10) = 0;
	buf[0] = 0x5f;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004cd650 */
/* ADDRESS: GOLDTL 0x004ce210 */
/* ADDRESS: GOLDDETL 0x004bb9b0 */
/* ADDRESS: GOLDDE 0x004cd650 */
int lb_RequestToggleReady(int ready)
{
	LB_READY_BODY info;
	LB_READY_PACKET packet;

	memset(&packet.subcommand, 0, 0x80);
	info.client_id = lb_LocalClientId;
	packet.kind = 0x5f;
	packet.subcommand = 1;
	info.ready = ready;
	packet.info = info;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &packet);
}

/* ADDRESS: GOLD 0x004cd6a0 */
/* ADDRESS: GOLDTL 0x004ce260 */
/* ADDRESS: GOLDDETL 0x004bba00 */
/* ADDRESS: GOLDDE 0x004cd6a0 */
void lb_RequestLeaveLobby(int unused)
{
	LB_LEAVE_PACKET packet;

	memset(&packet.subcommand, 0, 0x80);
	packet.kind = 0x5f;
	packet.subcommand = 3;
	packet.client_id = lb_LocalClientId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &packet);
}

/* ADDRESS: GOLD 0x004cd6e0 */
/* ADDRESS: GOLDTL 0x004ce2a0 */
/* ADDRESS: GOLDDETL 0x004bba40 */
/* ADDRESS: GOLDDE 0x004cd6e0 */
int lb_SendChatMessage(int channel, char* text)
{
	LB_CHAT_BODY info;
	LB_CHAT_PACKET packet;

	memset(&packet.subcommand, 0, 0x80);
	info.sender_id = lb_LocalClientId;
	packet.kind = 0x5f;
	info.channel = channel;
	strncpy(info.text, text, 0x3f);
	info.text[0x3f] = 0;
	packet.subcommand = 6;
	packet.info = info;
	return cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) &packet);
}

/* ADDRESS: GOLD 0x004cd760 */
/* ADDRESS: GOLDTL 0x004ce320 */
/* ADDRESS: GOLDDETL 0x004bbac0 */
/* ADDRESS: GOLDDE 0x004cd760 */
void lb_SendPlayerJoined(int* payload)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	buf[0] = 0x5f;
	*payload = lb_LocalClientId;
	*(int*) (buf + 0x10) = 2;
	memcpy(buf + 0x14, payload, 0x57);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004cd7c0 */
/* ADDRESS: GOLDTL 0x004ce380 */
/* ADDRESS: GOLDDETL 0x004bbb20 */
/* ADDRESS: GOLDDE 0x004cd7c0 */
void lb_SendPlayerRecord(void* payload)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	buf[0] = 0x5f;
	*(int*) payload = lb_LocalClientId;
	*(int*) (buf + 0x10) = 4;
	memcpy(buf + 0x14, payload, 0x57);
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004cd820 */
/* ADDRESS: GOLDTL 0x004ce3e0 */
/* ADDRESS: GOLDDETL 0x004bbb80 */
/* ADDRESS: GOLDDE 0x004cd820 */
void lb_RequestPlayerRecord(int clientId)
{
	char buf[0x9c];

	memset(buf + 0x10, 0, 0x80);
	buf[0] = 0x5f;
	*(int*) (buf + 0x10) = 5;
	*(int*) (buf + 0x14) = clientId;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

/* ADDRESS: GOLD 0x004cd870 */
/* ADDRESS: GOLDTL 0x004ce430 */
/* ADDRESS: GOLDDETL 0x004bbbd0 */
/* ADDRESS: GOLDDE 0x004cd870 */
int lb_ExLobbyClientCommand(char* rec, char* out)
{
	LB_CHAT_BODY tmp;
	int* r;

	if (out != 0) {
		out[0] = 2;
	}
	switch (*(int*) (rec + 0x10)) {
	case 0:
		lobbycommands_MainState.lb_LobbyPlayerIdTable = *(LB_LOBBY_PLAYER_ID_TABLE*) (rec + 0x14);
		break;
	case 1:
		r = (int*) lb_FindPlayerRecord(*(int*) (rec + 0x14));
		if (r == 0) {
			return -2;
		}
		*(LB_READY_BODY*) r = *(LB_READY_BODY*) (rec + 0x14);
		break;
	case 2:
		r = (int*) lb_FindFreePlayerRecord();
		if (r == 0) {
			return -1;
		}
		*(LB_PLAYER_RECORD*) r = *(LB_PLAYER_RECORD*) (rec + 0x14);
		break;
	case 3:
		r = (int*) lb_FindPlayerRecord(*(int*) (rec + 0x14));
		if (r == 0) {
			return -2;
		}
		if (*(int*) (rec + 0x18) == 1) {
			lobbycommands_MainState.lb_SessionState.left = 1;
		}
		memset(r, 0, sizeof(LB_PLAYER_RECORD));
		break;
	/* NOLINTNEXTLINE(bugprone-branch-clone): commands 4 and 5 have the same native code */
	case 4:
		r = (int*) lb_FindPlayerRecord(*(int*) (rec + 0x14));
		if (r == 0) {
			return -2;
		}
		*(LB_PLAYER_RECORD*) r = *(LB_PLAYER_RECORD*) (rec + 0x14);
		break;
	case 5:
		r = (int*) lb_FindPlayerRecord(*(int*) (rec + 0x14));
		if (r == 0) {
			return -2;
		}
		*(LB_PLAYER_RECORD*) r = *(LB_PLAYER_RECORD*) (rec + 0x14);
		break;
	case 6:
		tmp = *(LB_CHAT_BODY*) (rec + 0x14);
		lb_AppendChatLog(tmp.sender_id, tmp.channel, tmp.text);
		break;
	default:
		return 1;
	}
	if (out != 0) {
		out[0] = 1;
	}
	lobbycommands_MainState.lb_SessionState.changed = 1;
	return 0;
}

#endif
