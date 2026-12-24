/* shortcut: historical discarded inputs preserve server layout; retire this variant as original inputs are recovered. */
/* Preserve the native compiler declaration order. */
/* clang-format off */
#include "../Units/Error/error.h"
#include "../Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <winsock2.h>
#include "rebrew_types.h"
#include "rebrew_globals.h"
#include "server_internal.h"
#include "../game_structs.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/net/net.h"
/* clang-format on */

extern unsigned char g_host_flags; /* 0x101de464 */
#include "../download_state.h"

int cm_ClosePlayerConnection(unsigned int* player_slot);
int srv_AcceptConnections(void);
void srv_CleanupSockets(void);
int srv_ReceivePacketHeader(unsigned int* conn);
void srv_LogWinsockError(int err_code);
int ProcessSendData(void);
int srv_SendPlayerData(unsigned int*);
int srv_PutConnSCommand(unsigned int* player, unsigned char* data);
int srv_QueueCommandForProcessing(unsigned int* conn, unsigned char* pkt);
void srv_InitBuildingTypeTable(void);

char s_This_is_Gilde_talking__can_you_h[] = "This is Gilde talking, can you hear me?";

/* The German server names the add-on directory (German .data 0x10027ad8, 0x10027be0). */
#if defined(REBREW_SERVERDE)
#define SERVER_GAME_PATH "\\project\\DieGildeAddon\\game\\"
#else
#define SERVER_GAME_PATH "\\project\\DieGilde\\game\\"
#endif
char srv_GameDataPath[0x104] = SERVER_GAME_PATH;

char g_game_path_default[0x104] = SERVER_GAME_PATH;

int g_server_flag = 1;

/* Creates the TCP listen socket for accepting client
 * connections. Calls WSAStartup, socket(), bind(), listen(). */

extern int cm_SimulationTickIntervalMs; /* 0x1002c3f0 */

extern char srv_ConfigPathBuffer[0x104]; /* 0x101de9a0 */

/* srv_LoadBuf: drains the receive buffers of all connected
 * player slots. For each connected slot, loops calling
 * srv_ReceivePacketHeader; when a full CommandPacket arrives, validates
 * the connection state flags (0x80 = packet pending) and dispatches:
 * bulk-transfer setup (cmd 0x08/0x09), lobby commands (0x5f),
 * unexpected-request handling, and queuing via
 * srv_QueueCommandForProcessing. Also services the admin connection at
 * 0x114ffe20.
 *
 * Byte-exact at the link (750/750 masked). Load-bearing shapes:
 *   - The slot walk starts at the named `srv_ConnectionSlots` and compares against
 *     `(int) (srv_ConnectionSlots + 8 * 0x264264)`. With a literal-address start
 *     the scheduler (c2 0x10727977) orders the pktbuf byte store after the
 *     unexpected-request `*conn` store, which then ties `push ebp` on
 *     priority and issues first on sequence. The `(int)` casts keep the
 *     signed `jl`.
 *   - cmd-3 arm: stores through conn, flag read and call through
 *     `header = pkt - 0x18`, no `volatile` (a volatile read orders the
 *     pushes behind it).
 *   - Scratch registers (eax/ecx/edx) come from c2's pick cursor
 *     (fcn.10721c0f), which advances once per picked temporary across the
 *     whole function; copies into a named variable's register do not
 *     advance it. The cmd-3 tail stores `*conn` directly and the memcpy
 *     addends are plain locals so the picks, and every later scratch
 *     register, land where the reference has them.
 *   - Download arm 8: both global stores plain and issued before the memset,
 *     so the rep stosd sinks below the two pushes.
 *   - The per-arm slot store `conn+0x1b = i` stops c2 hoisting the shared
 *     srv_QueueCommandForProcessing prefix.
 *   - Admin loop: one cached flag byte feeds both flag tests, and all three
 *     exits share one `xor eax,eax` epilogue. */

void m_ShutdownAllocator();
int srv_CreateListenSocket(int port);
void m_init(int);

extern unsigned int srv_NextSimulationTickTime; /* 0x101deaf0 */

__declspec(dllimport) unsigned int __stdcall timeGetTime(void);
extern void srand(unsigned int); /* CRT srand */

/* Command layer (local externs -- server.c uses different signatures) */
int cm_ProcessCommandQueue(void);
/* Network functions (local externs -- signatures differ from net.h) */
int srv_LoadBuf(void);
int SendBroadcastPacket(unsigned char* data, int size);
int sim_AdvanceGameClock(int* clock_state, int hours_to_add, int minutes_to_add, int seconds_to_add);

/* ServerMainThread: the main server orchestration loop.
 * PHASE 0: read game.ini config, init logging/sockets/game data.
 * PHASE 1 (Lobby): accept connections until every player has the
 *   0x800 ready flag; announce server info every 3s; handle
 *   disconnects (0x1000) and host disconnect (0x400).
 * PHASE 3 (Data receive): wait for host savegame data (flag 0x08).
 * PHASE 4 (Data send): stream the savegame to non-host clients in
 *   128-byte chunks (cmd 0x09), total size first (cmd 0x08).
 * PHASE 5 (Player allocation): wait for each player's character
 *   entity (flag 0x10).
 * PHASE 6 (Game loop): advance the game clock, broadcast sync
 *   packets (cmd 0x1E/0x20), process the command queue.
 *
 * Byte-exact against the reference in the linked build.  The match depends on:
 *   - globals addressed through symbols (srv_ConnectionSlots, g_download_*,
 *     srv_AllPlayersSynced, ...), not raw integer addresses.  Through raw
 *     addresses msvc6 CSEs and allocates differently
 *     (archived docs/msvc6-c-shapes.md section 187): the transfer packet's
 *     store/push order, the payload `lea esi,[eax+ecx]`, the sync-block
 *     read order and several register choices all follow from it;
 *   - the transfer loop reads *transfer_progress for the -1 test, the
 *     packet offset and the payload address.  A local holding the value
 *     lets msvc6 substitute the compared constant into the offset store;
 *   - srv_AllPlayersSynced is cleared inside its scan loop, so msvc6 promotes
 *     it to edx and keeps the initial store of 1;
 *   - the transfer loop is `phase_complete = 0; while (phase_complete == 0)`;
 *     as a do/while the back-edge and exit branches swap. */

/* The German server sleeps 15 ms per loop pass, and in the three transfer loops
 * only on every 16th pass. */
#if defined(REBREW_SERVERDE)
#define SRV_LOOP_SLEEP_MS 0xf
#define SRV_TRANSFER_SLEEP(count)                                                                                      \
	if ((count)++ % 0x10 == 0)                                                                                         \
	Sleep(SRV_LOOP_SLEEP_MS)
#else
#define SRV_LOOP_SLEEP_MS 0x1e
#define SRV_TRANSFER_SLEEP(count) Sleep(SRV_LOOP_SLEEP_MS)
#endif

extern int srv_AllPlayersSynced; /* 0x11764090: every player sent 0x20 */

#include <process.h>

/* Command layer (local externs -- server.c uses different signatures) */
int lb_ExLobbyServerCommand(unsigned int*, int);

#if !(defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT))
/* Preserve the native compiler declaration order. */
/* clang-format off */
#include "../DieGildeAddOn/game/spiel.h"
#include "server_stats.h"
/* clang-format on */
#endif

#include "Develop/Units/vfs/txt_text_ids.h"
#if !defined(REBREW_SERVER)

char* gm_LookupEntityRecordById(int);
void srv_FormatStatFamily(char* x, char* out);
#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10008cb0 */
int WINAPI DllMain(int a, int b, int c)
{
	return 1;
}
#endif

/* Server initialization: creates the main server thread
 * and stores its handle in g_thread_handle. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10008cc0 */
int Init(LPVOID param)
{
#if defined(REBREW_SERVERDE)
	/* The German server starts the thread through the CRT, which fails with -1. */
	srv_ThreadHandle = (void*) _beginthread(ServerMainThread, 0, param);
	return srv_ThreadHandle != (void*) -1;
#else
	srv_ThreadHandle = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE) ServerMainThread, param, 0, (LPDWORD) &param);
	return srv_ThreadHandle != 0;
#endif
}
#endif

/* Server shutdown: signals the main thread to stop,
 * terminates it, and closes the handle. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10008cf0 */
void Exit(void)
{
	if (!srv_ThreadHandle) {
		return;
	}
	srv_ShutdownRequested = 1;
	do {
		Sleep(10);
	} while (srv_ShutdownRequested);
#if !defined(REBREW_SERVERDE)
	TerminateThread(srv_ThreadHandle, 0);
	CloseHandle(srv_ThreadHandle);
#endif
}
#endif

/* Main server thread entry point. Runs the game loop:
 * initializes systems, accepts connections, processes
 * commands, advances simulation, and handles I/O. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10008d20 */
SERVER_THREAD_RET SERVER_THREAD_CC ServerMainThread(void* lpThreadParameter)
{
	char* config_path;
	char* config_filename_start;
	unsigned int* player_slot;
	unsigned int* transfer_progress;
	unsigned int* payload_src;
	unsigned int* payload_dst;
	unsigned int connected_players;
	unsigned int now_tick;
	unsigned int current_tick;
	unsigned int last_announce_tick;
	unsigned int sync_hour_dword;
	unsigned int sync_year_dword;
	unsigned int sync_clock_middle_dword;
	unsigned short sync_clock_tail_word;
	int i;
	int phase_complete;
	unsigned int sent_bytes;
	unsigned int host_flags_word;
	unsigned int total_size;
	unsigned char host_flags;
	unsigned char cmd_buffer_primary[0x99];
	unsigned char cmd_buffer_secondary[0x99];
	unsigned int startup_cfg_words[27];
	char log_buffer[64];
#if defined(REBREW_SERVERDE)
	int sleep_count;

	last_announce_tick = 0;
	sleep_count = 0;
#endif

	config_path = (char*) srv_ConfigPathBuffer;
	GetModuleFileNameA(0, config_path, 0x104);
	config_filename_start = strrchr(config_path, 0x5c);
	*(unsigned int*) (config_filename_start + 0) = *(unsigned int*) "\\game.ini";
	*(unsigned int*) (config_filename_start + 4) = *(unsigned int*) ("\\game.ini" + 4);
	*(unsigned short*) (config_filename_start + 8) = *(unsigned short*) ("\\game.ini" + 8);

	srv_ListenPort = (int) GetPrivateProfileIntA("Config", "Port", 0x1d6b, config_path);
	srv_MaxPlayers = 2;
	GetPrivateProfileStringA(
		"General",
		"GamePath",
		"\\project\\diegildeaddon\\game\\",
		(char*) &srv_GameDataPath,
		0x104,
		config_path
	);

	memcpy(startup_cfg_words, lpThreadParameter, 0x6a);

	if (*(unsigned short*) ((char*) startup_cfg_words + 2) == 1) {
		*((unsigned char*) startup_cfg_words + 0x27) = 0;
		*(unsigned int*) &srv_MaxPlayers = *(unsigned int*) ((char*) startup_cfg_words + 0x26) & 0xff;
	}
	else if (*(unsigned short*) ((char*) startup_cfg_words + 2) == 4) {
		*((unsigned char*) startup_cfg_words + 0x27) = 0;
		*(unsigned int*) &srv_MaxPlayers = *(unsigned int*) ((char*) startup_cfg_words + 0x26) & 0xff;
	}

	srv_Init();
	sprintf(log_buffer, "Waiting for %li Connection(s)\n", *(int*) &srv_MaxPlayers);
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x131, log_buffer, 1);

	srand(timeGetTime());
#if !defined(REBREW_SERVERDE)
	last_announce_tick = 0;
#endif
	phase_complete = 0;
	while (phase_complete == 0) {
		if (*(int*) &srv_ShutdownRequested != 0) {
			break;
		}
		connected_players = 0;
		player_slot = (unsigned int*) srv_ConnectionSlots;
		do {
			if (*player_slot != 0) {
				connected_players = connected_players + 1;
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

		srv_AcceptConnections();

		if (connected_players == *(unsigned int*) &srv_MaxPlayers) {
			phase_complete = 1;
			for (player_slot = (unsigned int*) srv_ConnectionSlots;
				 (int) player_slot < (int) (srv_ConnectionSlots + 0x1321320);
				 player_slot = (unsigned int*) ((char*) player_slot + 0x264264)) {
				if ((*player_slot != 0) && ((*player_slot & 0x800) == 0)) {
					phase_complete = 0;
					goto lobby_check_announce;
				}
			}
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOnServer\\server.c",
				0x14e,
				"SERVER>>>> ALL PLAYER ARE READY",
				1
			);
		}

	lobby_check_announce:
		now_tick = timeGetTime();
		if ((3000 < now_tick - last_announce_tick) || phase_complete) {
			*((unsigned char*) startup_cfg_words + 0x27) = (unsigned char) connected_players;
			SendBroadcastPacket((unsigned char*) 0x3039, (int) startup_cfg_words);
			last_announce_tick = timeGetTime();
		}

		if ((unsigned int) srv_LoadBuf() == 0xffffffff) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOnServer\\server.c",
				0x15f,
				"Datatransfer failed => terminating",
				1
			);
			goto cleanup_and_exit;
		}

		if ((unsigned int) ProcessSendData() == 0xffffffff) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOnServer\\server.c",
				0x16a,
				"Datatransfer failed => terminating",
				1
			);
			goto cleanup_and_exit;
		}

		player_slot = (unsigned int*) srv_ConnectionSlots;
		do {
			if ((*player_slot & 0x1000) != 0) {
				if ((*player_slot & 0x400) != 0) {
					LogMessageInternal(
						"D:\\Develop\\DieGildeAddOnServer\\server.c",
						0x176,
						"Terminating, serving host requested <<END OF SESSION>>",
						1
					);
					goto cleanup_and_exit;
				}
				cm_ClosePlayerConnection(player_slot);
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

		Sleep(SRV_LOOP_SLEEP_MS);
	}

	player_slot = (unsigned int*) srv_ConnectionSlots;
	do {
		if ((*player_slot & 1) != 0) {
			*player_slot = (*player_slot & 0xfffffdff) | 0x4004;
		}
		player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
	} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

	i = 0;
	player_slot = (unsigned int*) srv_ConnectionSlots;
	while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320)) {
		if ((*player_slot & 0x400) != 0) {
			goto host_slot_found;
		}
		player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		i = i + 1;
	}

	srv_CleanupSockets();

send_start_commands:
	Sleep(2000);
	i = 0;
	player_slot = (unsigned int*) srv_ConnectionSlots;
	do {
		host_flags_word = *player_slot;
		if (host_flags_word != 0) {
			cmd_buffer_primary[0] = 4;
			cmd_buffer_primary[3] = 0xff;
			*(unsigned int*) (cmd_buffer_primary + 4) = 0xffffffff;
			*(unsigned int*) (cmd_buffer_primary + 0xc) = 0;
			cmd_buffer_primary[0x10] = (unsigned char) ((((host_flags_word & 8) != 0) ? 9 : 2));
			if (srv_PutConnSCommand(player_slot, cmd_buffer_primary) == -1) {
				goto cleanup_and_exit;
			}

			cmd_buffer_primary[0] = 0x20;
			cmd_buffer_primary[3] = 0xff;
			*(unsigned int*) (cmd_buffer_primary + 4) = 0xffffffff;
			*(unsigned int*) (cmd_buffer_primary + 0xc) = 0;
			cmd_buffer_primary[0x10] = 7;
			*(unsigned int*) (cmd_buffer_primary + 0x11) = (unsigned int) i;
			i = i + 1;
			if (srv_PutConnSCommand(player_slot, cmd_buffer_primary) == -1) {
				goto cleanup_and_exit;
			}
		}
		player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
	} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x1ca, "Receiving Data\n", 1);
	phase_complete = 0;
	while (phase_complete == 0) {
		if (*(int*) &srv_ShutdownRequested != 0) {
			break;
		}

		phase_complete = 1;
		player_slot = (unsigned int*) srv_ConnectionSlots;
		while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320)) {
			if ((*player_slot & 8) != 0) {
				goto transfer_pending;
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		}
		goto wait_start_io;

	host_slot_found:
		((unsigned int*) srv_ConnectionSlots)[i * 0x99099] |= 8;
		goto send_start_commands;

	transfer_pending:
		phase_complete = 0;

	wait_start_io:
		if ((unsigned int) srv_LoadBuf() == 0xffffffff) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOnServer\\server.c",
				0x1df,
				"Datatransfer failed => terminating",
				1
			);
			goto cleanup_and_exit;
		}

		if ((unsigned int) ProcessSendData() == 0xffffffff) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOnServer\\server.c",
				0x1df,
				"Datatransfer failed => terminating",
				1
			);
			goto cleanup_and_exit;
		}

		SRV_TRANSFER_SLEEP(sleep_count);
	}

	srv_RecvGame();
#if defined(REBREW_SERVERDE)
	sleep_count = 0;
#endif
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x1f9, "Initializing Client(s)\n", 1);
	if ((*(unsigned char*) &g_host_flags & 4) == 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x1ff, "Sending data...", 1);
		phase_complete = 0;
		while (phase_complete == 0) {
			phase_complete = 1;
			player_slot = (unsigned int*) srv_ConnectionSlots;
			transfer_progress = (unsigned int*) srv_DownloadState.slots;
			do {
				if ((*player_slot & 4) != 0) {
					if (*transfer_progress == 0xffffffff) {
						total_size = *(unsigned int*) &srv_DownloadState.total_size;
						cmd_buffer_primary[0] = 8;
						cmd_buffer_primary[3] = 0xff;
						*(unsigned int*) (cmd_buffer_primary + 4) = *transfer_progress;
						*(unsigned int*) (cmd_buffer_primary + 0xc) = 0;
						*(unsigned int*) (cmd_buffer_primary + 0x10) = total_size;
						if (srv_PutConnSCommand(player_slot, cmd_buffer_primary) == -1) {
							goto cleanup_and_exit;
						}
						*transfer_progress = 0;
					}
					else {
						payload_src =
							(unsigned int*) ((char*) *(void**) &srv_DownloadState.buffer + *transfer_progress);
						payload_dst = (unsigned int*) (cmd_buffer_primary + 0x10);
						cmd_buffer_primary[0] = 9;
						cmd_buffer_primary[3] = 0xff;
						*(unsigned int*) (cmd_buffer_primary + 4) = 0xffffffff;
						*(unsigned int*) (cmd_buffer_primary + 0xc) = 0;
						memcpy(payload_dst, payload_src, 0x80);

						if (srv_PutConnSCommand(player_slot, cmd_buffer_primary) != -1) {
							*transfer_progress = *transfer_progress + 0x80;
						}
						else {
							LogMessageInternal(
								"D:\\Develop\\DieGildeAddOnServer\\server.c",
								0x228,
								"Error is not critical!\n",
								1
							);
						}

						sent_bytes = *transfer_progress;
						if (sent_bytes >= *(unsigned int*) &srv_DownloadState.total_size) {
							*player_slot = *player_slot & 0xfffffffb;
						}
					}

					phase_complete = 0;
				}

				transfer_progress = transfer_progress + 1;
				player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
			} while ((int) transfer_progress < (int) (srv_DownloadState.slots + 8));

			if ((unsigned int) srv_LoadBuf() == 0xffffffff) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOnServer\\server.c",
					0x23a,
					"Datatransfer failed => terminating",
					1
				);
				goto cleanup_and_exit;
			}

			if ((unsigned int) ProcessSendData() == 0xffffffff) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOnServer\\server.c",
					0x23a,
					"Datatransfer failed => terminating",
					1
				);
				goto cleanup_and_exit;
			}

			SRV_TRANSFER_SLEEP(sleep_count);
		}
	}
	else {
		player_slot = (unsigned int*) srv_ConnectionSlots;
		do {
			if ((*player_slot & 4) != 0) {
				*player_slot = *player_slot & 0xfffffffb;
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));
	}

	m_FreeTracked(*(void**) &srv_DownloadState.buffer);
	host_flags = *(unsigned char*) &g_host_flags;

	/* the reference stores 0x101deae8 before 0x101deac0 (0x10009931,
	 * 0x10009937); the store order follows the source order here */
	*(void**) &srv_DownloadState.buffer = (void*) 0;
	*(unsigned int*) &srv_DownloadState.total_size = 0;
	if ((host_flags & 4) == 0) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOnServer\\server.c",
			0x262,
			"Waiting for allocation of Player(s)\n",
			1
		);
		player_slot = (unsigned int*) srv_ConnectionSlots;
		do {
			if ((*player_slot & 1) != 0) {
				*player_slot = *player_slot | 0x10;
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

		phase_complete = 0;
		while (phase_complete == 0) {
			phase_complete = 1;
			player_slot = (unsigned int*) srv_ConnectionSlots;
			while (phase_complete != 0) {
				if ((int) player_slot >= (int) (srv_ConnectionSlots + 0x1321320)) {
					break;
				}
				if ((*player_slot & 0x10) != 0) {
					phase_complete = 0;
				}
				player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
			}

			if ((unsigned int) srv_LoadBuf() == 0xffffffff) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOnServer\\server.c",
					0x278,
					"Datatransfer failed => terminating",
					1
				);
				goto cleanup_and_exit;
			}

			if ((unsigned int) ProcessSendData() == 0xffffffff) {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOnServer\\server.c",
					0x278,
					"Datatransfer failed => terminating",
					1
				);
				goto cleanup_and_exit;
			}

			SRV_TRANSFER_SLEEP(sleep_count);
		}
	}

	player_slot = (unsigned int*) srv_ConnectionSlots;
	do {
		if ((*player_slot & 1) != 0) {
			cmd_buffer_secondary[0] = 4;
			cmd_buffer_secondary[3] = 0xff;
			*(unsigned int*) (cmd_buffer_secondary + 4) = 0xffffffff;
			*(unsigned int*) (cmd_buffer_secondary + 0xc) = 0;
			cmd_buffer_secondary[0x10] = 4;
			if (srv_PutConnSCommand(player_slot, cmd_buffer_secondary) == -1) {
				goto cleanup_and_exit;
			}
		}
		player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
	} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x2a8, "Let's go!\n", 1);

	for (;;) {
		if (*(int*) &srv_ShutdownRequested != 0) {
			*(int*) &srv_ShutdownRequested = 0;
#if defined(REBREW_SERVERDE)
			return;
#else
			return 0;
#endif
		}

		Sleep(SRV_LOOP_SLEEP_MS);
		current_tick = GetTickCount();
		phase_complete = 0;
		player_slot = (unsigned int*) srv_ConnectionSlots;
		while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320)) {
			if ((*player_slot != 0) && ((*player_slot & 0x40) != 0)) {
				goto check_sync_all_players;
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		}
		goto process_pending_sync;

	check_sync_all_players:
		phase_complete = 0;
		player_slot = (unsigned int*) srv_ConnectionSlots;
		while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320)) {
			if ((*player_slot != 0) && ((*player_slot & 0x40) == 0)) {
				phase_complete = 1;
				goto check_transfer_state;
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		}

	process_pending_sync:
		player_slot = (unsigned int*) srv_ConnectionSlots;
		do {
			if ((*player_slot != 0) && ((*player_slot & 0x40) != 0)) {
				LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x2ce, "Usefull Sync", 1);
				*player_slot = *player_slot & 0xffffffbf;
				if (srv_PutConnSCommand(player_slot, (unsigned char*) ((char*) player_slot + 0x264154)) == -1) {
					goto cleanup_and_exit;
				}
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

	check_transfer_state:
		if (*(int*) &srv_AllPlayersSynced == 0) {
			if (phase_complete) {
				goto game_loop_network_io;
			}

			*(int*) &srv_AllPlayersSynced = 1;
			player_slot = (unsigned int*) srv_ConnectionSlots;
			do {
				if ((*player_slot != 0) && ((*player_slot & 0x20) == 0)) {
					*(int*) &srv_AllPlayersSynced = 0;
				}
				player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
			} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

			if (*(int*) &srv_AllPlayersSynced == 0) {
				goto game_loop_network_io;
			}

			player_slot = (unsigned int*) srv_ConnectionSlots;
			do {
				if (*player_slot != 0) {
					*player_slot = *player_slot & 0xffffffdf;
				}
				player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
			} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));
			*(unsigned int*) &srv_NextSimulationTickTime = current_tick;
		}
		else if (phase_complete || (*(unsigned int*) &srv_NextSimulationTickTime > current_tick)) {
			goto game_loop_network_io;
		}

		sim_AdvanceGameClock((int*) &gm_CurrentYear, 0, 1, 0);
		player_slot = (unsigned int*) srv_ConnectionSlots;
		do {
			if (*player_slot != 0) {
				/* The clock struct at 0x10035880 is copied into the packet
				 * at cmd+0x10, so the 0x10035888 word lands at cmd+0x18.
				 * Target writes it as [esp+0x30]; the buffer base is
				 * esp+0x18 after the two argument pushes. */
				sync_hour_dword = *(unsigned int*) &gm_CurrentHour;
				sync_year_dword = *(unsigned int*) &gm_CurrentYear;
				sync_clock_tail_word = *(unsigned short*) &gm_ClockSecondHighWord;
				sync_clock_middle_dword = *(unsigned int*) &gm_ClockMinuteSecondSlice;
				*(unsigned int*) (cmd_buffer_primary + 0x10) = sync_year_dword;
				*(unsigned int*) (cmd_buffer_primary + 0x14) = sync_hour_dword;
				cmd_buffer_primary[0] = 0x1e;
				cmd_buffer_primary[3] = 0xff;
				*(unsigned int*) (cmd_buffer_primary + 4) = 0xffffffff;
				*(unsigned int*) (cmd_buffer_primary + 0xc) = 0;
				*(unsigned int*) (cmd_buffer_primary + 0x18) = sync_clock_middle_dword;
				*(unsigned short*) (cmd_buffer_primary + 0x1c) = sync_clock_tail_word;
				if (srv_PutConnSCommand(player_slot, cmd_buffer_primary) == -1) {
					goto cleanup_and_exit;
				}
			}
			player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
		} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

		if (*(unsigned short*) &gm_CurrentHour >= 0x17) {
			phase_complete = 1;
			player_slot = (unsigned int*) srv_ConnectionSlots;
			do {
				if (*player_slot != 0) {
					cmd_buffer_secondary[0] = 0x20;
					cmd_buffer_secondary[3] = 0xff;
					*(unsigned int*) (cmd_buffer_secondary + 4) = 0xffffffff;
					*(unsigned int*) (cmd_buffer_secondary + 0xc) = 0;
					cmd_buffer_secondary[0x10] = 2;
					if (phase_complete) {
						*(unsigned int*) (cmd_buffer_secondary + 0x11) = 1;
						phase_complete = 0;
					}
					else {
						*(unsigned int*) (cmd_buffer_secondary + 0x11) = 0;
					}
					if (srv_PutConnSCommand(player_slot, cmd_buffer_secondary) == -1) {
						goto cleanup_and_exit;
					}
					*(int*) &srv_AllPlayersSynced = 0;
				}
				player_slot = (unsigned int*) ((char*) player_slot + 0x264264);
			} while ((int) player_slot < (int) (srv_ConnectionSlots + 0x1321320));

			sent_bytes = *(unsigned int*) &gm_CurrentYear + 1;
			*(unsigned int*) &gm_CurrentYear = sent_bytes;
			sim_SetSyncParams(&gm_CurrentYear, 6, 0, 0);
		}

		*(unsigned int*) &srv_NextSimulationTickTime += *(unsigned int*) &cm_SimulationTickIntervalMs;

	game_loop_network_io:
		if ((unsigned int) srv_LoadBuf() == 0xffffffff) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOnServer\\server.c",
				0x348,
				"Datatransfer failed => terminating",
				1
			);
			goto cleanup_and_exit;
		}

		if ((unsigned int) ProcessSendData() == 0xffffffff) {
			LogMessageInternal(
				"D:\\Develop\\DieGildeAddOnServer\\server.c",
				0x348,
				"Datatransfer failed => terminating",
				1
			);
			goto cleanup_and_exit;
		}

		if (cm_ProcessCommandQueue() == -1) {
			goto cleanup_and_exit;
		}
	}

cleanup_and_exit:
	srv_CleanupSockets();
#if !defined(REBREW_SERVERDE)
	return 0;
#endif
}
#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10009590 */
int srv_Init(void)
{
	char path[0x104];
	char msg[0x400];
	void* hThread;

	hThread = GetCurrentThread();
	SetThreadPriority(hThread, 2);
	((int (*)(void*, int, int, int)) InitializeLogAndErrorHandler)((void*) srv_CleanupSockets, 0, 0, 3);
	m_init(0x7fa6);
	strcpy(path, (char*) &srv_GameDataPath);
	strcat(path, "data\\");
	if (gm_Open(path) < 0) {
		sprintf(msg, "Could not open gamefiles path:%s", path);
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x3cd, msg, 1);
		goto srv_done;
	}
	gm_KillAllSpieler();
	srv_InitBuildingTypeTable();
	srv_ListenSocket = srv_CreateListenSocket(*(int*) &srv_ListenPort);
	if (srv_ListenSocket == -1) {
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOnServer\\server.c",
			0x3db,
			"***ERROR: Initialization of Socket failed!\n",
			1
		);
		goto srv_done;
	}
	*(int*) &srv_AllPlayersSynced = 0;
srv_done:;
}
#endif

/* WSAStartup = 0x10024178, WSACleanup = 0x1002417c */
/* socket = 0x10024180, setsockopt = 0x10024184, ioctlsocket = 0x1002416c */
/* htons = 0x1002418c, bind = 0x10024190, listen = 0x10024160 */
/* closesocket = 0x10024198, shutdown = 0x10024174 */

/* SIZE 0x10 -- struct sockaddr_in (Winsock system struct) */
#if defined(REBREW_SERVER)
int srv_CreateListenSocket(int port)
{
	char wsadata[0x190];
	int optval;
	struct sockaddr_in addr;
	int sock;

	/* init player slot flags */
	{
		unsigned int* slot_walk = &srv_FirstConnectionSocket;
		do {
			*(int*) ((char*) slot_walk - 0x14) = 0;
			*slot_walk = 0xFFFFFFFF;
			slot_walk = (unsigned int*) ((char*) slot_walk + 0x264264);
		} while ((int) slot_walk < (int) ((char*) &srv_FirstConnectionSocket + 0x1321320));
	}

	WSAStartup(0x101, (WSADATA*) wsadata);

	sock = socket(2, 1, 6);
	if (sock == -1) {
		goto cleanup_wsa;
	}

	/* SO_REUSEADDR */
	optval = 1;
	if (setsockopt(sock, 0xFFFF, 4, (const char*) &optval, 4) == -1) {
		goto close_sock;
	}

	/* SO_LINGER */
	optval = 1;
	if (setsockopt(sock, 0xFFFF, 0xFFFFFF7F, (const char*) &optval, 4) == -1) {
		goto close_sock;
	}

	/* SO_SNDBUF */
	optval = 0x20000;
	if (setsockopt(sock, 0xFFFF, 0x1002, (const char*) &optval, 4) == -1) {
		/* original source logs the RCVBUF text on this path */
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x424, s_Cant_set_SO_RCVBUF, 1);
		goto close_sock;
	}

	/* SO_RCVBUF */
	optval = 0x20000;
	if (setsockopt(sock, 0xFFFF, 0x1001, (const char*) &optval, 4) == -1) {
		/* original source logs the SNDBUF text on this path */
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x42b, s_Cant_set_SO_SNDBUF, 1);
		goto close_sock;
	}

	/* FIONBIO */
	optval = 1;
	if (ioctlsocket(sock, 0x8004667E, (unsigned int*) &optval) == -1) {
		goto close_sock;
	}

	/* bind */
	addr.sin_family = 2;
	addr.sin_addr.s_addr = 0;
	addr.sin_port = htons((unsigned short) port);
	if (bind(sock, (const struct sockaddr*) &addr, 16) == -1) {
		goto close_sock;
	}

	/* listen */
	if (listen(sock, 5) == -1) {
		goto close_sock;
	}

	return sock;

close_sock:
	shutdown(sock, 2);
	closesocket(sock);

cleanup_wsa:
	WSACleanup();
	return -1;
}
#endif

/* Cleans up all network sockets. Closes client connections,
 * the listen socket, and calls WSACleanup. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100097d0 */
void srv_CleanupSockets(void)
{
	int slot_walk;
	slot_walk = (int) &srv_FirstConnectionSocket;
	while (slot_walk < (int) ((char*) &srv_FirstConnectionSocket + 0x1321320)) {
		if (*(int*) (slot_walk - 0x14)) {
			shutdown(*(int*) slot_walk, 2);
			closesocket(*(int*) slot_walk);
		}
		slot_walk += 0x264264;
	}
	shutdown(srv_ListenSocket, 2);
	closesocket(srv_ListenSocket);
	WSACleanup();
	gm_KillAllSpieler();
	gm_ResetAllEntities();
	gm_CleanupObjectEntities();
	gm_CleanupAllEntities();
	m_ShutdownAllocator();
	ShutdownLogAndErrorHandler();
}
#endif

/* Accepts new client connections using select() + accept().
 * Assigns connected clients to player slots and configures
 * socket options (TCP_NODELAY, timeouts). */

/* accept = 0x1002415c, setsockopt = 0x10024184, GetTickCount = 0x1002405c */

/* RELOC 600/600 (2026-09-07).

 * Two scheduling fixes close the prior 570/600 form:

 * 1. Head store-before-memset: MSVC6 sinks `*(int*)slot = 0x2103` past the
 * non-aliasing memset. Writing through
 * `dst + ((char*)slot - dst)` with `dst = slot + 0x26420c` keeps the
 * `[esi]` encoding and forces the store ahead of `rep stos`
 * (570 -> 588). Plain `*(int*)slot`, volatile, comma-in-memset, and
 * `dst - 0x26420c` either sink or emit `[edx-imm]` (size crash).

 * 2. Tail zero stores: with the head alias in place, non-volatile
 * `*(unsigned int*)(slot + 0x2641f0/f4) = 0` *before* sprintf sinks to
 * between the last argument push and the call (588 -> 600 RELOC).
 * Volatile after sprintf left them after the call (588); volatile or
 * comma-before/above sprintf reordered the pointer/byte cluster (519).

 * Folded fallback `0x101deb00 + 8 * 0x264264` kept; literal `0x114ffe20`
 * with the dst head reopened the sprintf cluster (546).
 */

#if defined(REBREW_SERVER)
int srv_AcceptConnections(void)
{
	int socket_buffer_bytes;
	int peer_address_size;
	struct sockaddr peer_address;
	char connection_message[0x100];
	int slot_cursor;
	unsigned char* slot;
	int accepted_socket;
	int i;

	if (srv_ListenSocket == -1) {
		return -1;
	}

	i = 0;
	slot_cursor = (int) srv_ConnectionSlots;
	while (1) {
		if (*(int*) slot_cursor == 0) {
			break;
		}
		slot_cursor += 0x264264;
		i++;
		if (slot_cursor >= (int) srv_ConnectionSlots + 0x1321320) {
			goto no_slots;
		}
	}
	slot = (unsigned char*) &srv_ConnectionSlots + i * 0x264264;
	if (slot != 0) {
		goto do_accept;
	}

no_slots:
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x495, "No more Slots for new Connections!\n", 1);
	if (*(int*) &srv_OverflowConnectionFlags != 0) {
		goto ret_neg1;
	}
	slot = (unsigned char*) &srv_ConnectionSlots + 8 * 0x264264;

do_accept:
	peer_address_size = 16;
	accepted_socket = accept(srv_ListenSocket, &peer_address, &peer_address_size);
	if (accepted_socket == -1) {
		goto ret_neg1;
	}

	{
		int(__stdcall * set_socket_option)(unsigned int, int, int, const char*, int) = setsockopt;
		socket_buffer_bytes = 0x10000;
		set_socket_option(accepted_socket, 0xffff, 0x1002, (const char*) &socket_buffer_bytes, 4);
		socket_buffer_bytes = 0x10000;
		set_socket_option(accepted_socket, 0xffff, 0x1001, (const char*) &socket_buffer_bytes, 4);
	}

	srv_ConnectionIdCounter = srv_ConnectionIdCounter + 1;
	*(int*) (slot + 4) = srv_ConnectionIdCounter;
	{
		char* dst = (char*) (slot + 0x26420c);
		*(int*) (dst + ((char*) slot - dst)) = 0x2103;
		memset(dst, 0, 0x57);
	}
	*(int*) (slot + 0x26420c) = *(int*) (slot + 4);
	if (i == 0) {
		*(int*) slot = *(int*) slot | 0x400;
	}
	*(int*) (slot + 0x14) = accepted_socket;
	*(unsigned short*) (slot + 0x14a) = 0;
	*(unsigned short*) (slot + 0x14c) = 0;
	*(unsigned short*) (slot + 0x14e) = 0x19;
	*(unsigned int*) (slot + 0x150) = GetTickCount() + 0x493e0;

	for (i = 0; i < 0x2000; i++) {
		unsigned char* packet_entry = slot + i * 0x99;
		packet_entry[0x154] = 0;
		packet_entry[0x132154] = 0;
		if (i == 0) {
			*(unsigned int*) (slot + 0x1e5) = 0;
			*(unsigned int*) (slot + 0x1321e5) = 0;
		}
		else {
			*(unsigned int*) (packet_entry + 0x1e5) = (unsigned int) (packet_entry + 0xbb);
			*(unsigned int*) (packet_entry + 0x1321e5) = (unsigned int) (packet_entry + 0x1320bb);
		}
		if (i < 0x1fff) {
			*(unsigned int*) (packet_entry + 0x1e9) = (unsigned int) (packet_entry + 0x1ed);
			*(unsigned int*) (packet_entry + 0x1321e9) = (unsigned int) (packet_entry + 0x1321ed);
		}
		else {
			*(unsigned int*) (packet_entry + 0x1e9) = 0;
			*(unsigned int*) (packet_entry + 0x1321e9) = 0;
		}
	}

	*(unsigned int*) (slot + 0x2641f8) = (unsigned int) (slot + 0x154);
	*(unsigned int*) (slot + 0x2641fc) = (unsigned int) (slot + 0x132154);
	*(unsigned int*) (slot + 0x2641f0) = 0;
	*(unsigned int*) (slot + 0x2641f4) = 0;
	sprintf(
		connection_message,
		"New Connection from %li.%li.%li.%li\n",
		((unsigned char*) &peer_address)[4],
		((unsigned char*) &peer_address)[5],
		((unsigned char*) &peer_address)[6],
		((unsigned char*) &peer_address)[7]
	);
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x4e1, connection_message, 1);
	return accepted_socket;

ret_neg1:
	return -1;
}
#endif

/* Closes a specific player's network connection. Shuts down
 * the socket, clears the player slot, and broadcasts the
 * disconnect to other players. */

int cm_ClosePlayerConnection(unsigned int* player_slot)
{
	shutdown(player_slot[5], 2);
	closesocket(player_slot[5]);
	*player_slot = 0;
	player_slot[5] = 0xffffffff;
	player_slot[1] = 0;
	memset((char*) player_slot + 0x26420c, 0, 87);
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x500, "Connection dropped.\n", 1);
	return 0;
}

/* Receives a packet header from a client socket. Reads the
 * fixed-size header, validates it, and returns the packet
 * size. Handles partial reads and disconnects. */

/* recv = 0x10024168, GetTickCount = 0x1002405c, WSAGetLastError = 0x10024170 */

int srv_ReceivePacketHeader(unsigned int* conn)
{
	int(__stdcall * recv_fn)(unsigned int, char*, int, int);
	int n;
	int err;
	unsigned short state;

	if (*(unsigned char*) conn & 0x80) {
		return 0;
	}

	state = *(unsigned short*) ((char*) conn + 0x14a);
	recv_fn = (int(__stdcall*)(unsigned int, char*, int, int)) recv;
	if (state < 3) {
		n = recv_fn(
			*(unsigned int*) ((char*) conn + 0x14),
			(char*) conn + 0x18 + *(unsigned short*) ((char*) conn + 0x14a),
			3 - *(unsigned short*) ((char*) conn + 0x14a),
			0
		);
		if (n == 0) {
			if (*(unsigned int*) ((char*) conn + 0x150) >= GetTickCount()) {
				return 0;
			}
			LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x52a, "Connection timed out.\n", 1);
			cm_ClosePlayerConnection(conn);
			return -1;
		}
		if (n == -1) {
			err = WSAGetLastError();
			if (err == 0x2733) {
				return 0;
			}
			srv_LogWinsockError(err);
			cm_ClosePlayerConnection(conn);
			return -1;
		}
	}
	else {
		n = *(volatile int*) &conn;
	}

	*(unsigned short*) ((char*) conn + 0x14a) = (unsigned short) (*(unsigned short*) ((char*) conn + 0x14a) + n);
	if (*(unsigned short*) ((char*) conn + 0x14a) < 3) {
		return 0;
	}

	n = recv_fn(
		*(unsigned int*) ((char*) conn + 0x14),
		(char*) conn + 0x18 + *(unsigned short*) ((char*) conn + 0x14a),
		(unsigned short) *(unsigned short*) ((char*) conn + 0x19) - *(unsigned short*) ((char*) conn + 0x14a),
		0
	);
	if (n == 0) {
		if (*(unsigned int*) ((char*) conn + 0x150) >= GetTickCount()) {
			return 0;
		}
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x552, "Connection timed out.\n", 1);
		cm_ClosePlayerConnection(conn);
		return -1;
	}
	if (n == -1) {
		err = WSAGetLastError();
		if (err == 0x2733) {
			return 0;
		}
		srv_LogWinsockError(err);
		cm_ClosePlayerConnection(conn);
		return -1;
	}

	*(unsigned short*) ((char*) conn + 0x14a) = (unsigned short) (*(unsigned short*) ((char*) conn + 0x14a) + n);
	*(unsigned int*) ((char*) conn + 0x150) = GetTickCount() + 0x493e0;
	if (*(unsigned short*) ((char*) conn + 0x14a) == *(unsigned short*) ((char*) conn + 0x19)) {
		unsigned int flags;
		/* Both accesses must be volatile: the volatile flag read keeps
		 * the OR in al instead of materializing 0x80 into edx, and the
		 * volatile clear pins it between the load and the OR. */
		flags = *(volatile unsigned int*) conn;
		*(volatile unsigned short*) ((char*) conn + 0x14a) = 0;
		*(unsigned int*) conn = flags | 0x80;
	}
	return 0;
}
/* Sends queued data to a client socket. Transmits buffered
 * outgoing packets with retry logic for partial sends. */

/* send = 0x10024164, GetTickCount = 0x1002405c, WSAGetLastError = 0x10024170 */

int srv_SendPlayerData(unsigned int* conn)
{
	int result;
	unsigned int tick;

	if (conn[0] & 0x100) {
		return 0;
	}

	result = send(
		conn[5],
		(const char*) conn + 0xb1 + *(unsigned short*) ((char*) conn + 0x14c),
		*(unsigned short*) ((char*) conn + 0xb2) - *(unsigned short*) ((char*) conn + 0x14c),
		0
	);

	if (result == 0) {
		tick = GetTickCount();
		if (conn[84] < tick) {
			LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x58f, "Connection timed out.\n", 1);
			cm_ClosePlayerConnection(conn);
			return -1;
		}
	}
	else if (result == -1) {
		if (WSAGetLastError() == 0x2733) {
			return 0;
		}
		cm_ClosePlayerConnection(conn);
		return -1;
	}
	else if (result > 0) {
		*(unsigned short*) ((char*) conn + 0x14c) += (unsigned short) result;
		tick = GetTickCount();
		*(unsigned int*) ((char*) conn + 0x150) = tick + 0x493e0;
		if (*(unsigned short*) ((char*) conn + 0x14c) == *(unsigned short*) ((char*) conn + 0xb2)) {
			conn[0] = conn[0];
			*(unsigned short*) ((char*) conn + 0x14c) = 0;
			conn[0] |= 0x100;
		}
	}

	return 0;
}

/* Processes received network data from all connected clients.
 * Reads incoming packets, reassembles fragmented data, and
 * dispatches complete commands for processing. */

/* ADDRESS: SERVERDE 0x10009ca0 */
int srv_LoadBuf(void)
{
	char logbuf_hi[256];
	char logbuf_lo[256];
	unsigned char pktbuf[156];
	int ret;
	unsigned int* conn;
	int i;
	unsigned int connection_flags;
	unsigned char admin_flags;

#if defined(REBREW_SERVERDE)
	/* The German build indexes the connection table by slot number. */
#define LB_SLOT(off) (srv_ConnectionSlots + i * 0x264264 + (off))
	for (i = 0; i < 8; i++) {
		conn = (unsigned int*) LB_SLOT(0);
		if ((*LB_SLOT(0) & 1) != 0) {
#else
#define LB_SLOT(off) ((unsigned char*) conn + (off))
	for (i = 0, conn = (unsigned int*) srv_ConnectionSlots; (int) conn < (int) (srv_ConnectionSlots + 8 * 0x264264);
		 conn = (unsigned int*) ((char*) conn + 0x264264), i++) {
		if ((*(unsigned char*) conn & 1) != 0) {
#endif
			do {
				ret = srv_ReceivePacketHeader(conn);
				if (ret == -1) {
					return -1;
				}
				connection_flags = *conn;
				if ((connection_flags & 0x80) == 0) {
					break;
				}
				if (connection_flags & 2) {
					unsigned char* pkt;
					unsigned int* header;
					/* Stores through conn, the 0x400 flag read and the call
					 * through header (pkt - 0x18): c2 keeps conn[1], both stores
					 * and the read on ebp, and cannot prove the read independent
					 * of the [ebp+0x2c] store, so it stays after it without
					 * `volatile`. A volatile read also orders the pushes behind
					 * it, which kept `push eax` out of cycle 0. */
					pkt = LB_SLOT(0x18);
					if (*pkt == 3) {
#if defined(REBREW_SERVERDE)
						header = conn;
						*(unsigned int*) LB_SLOT(0x2c) = *(unsigned int*) LB_SLOT(4);
						if (connection_flags & 0x400) {
							*(unsigned int*) LB_SLOT(0x30) = 1;
						}
						else {
							*(unsigned int*) LB_SLOT(0x30) = 2;
						}
#else
						connection_flags = *(unsigned int*) LB_SLOT(4);
						header = (unsigned int*) (pkt - 0x18);
						*(unsigned int*) LB_SLOT(0x2c) = connection_flags;
						conn[0xc] = (*header & 0x400) ? 1 : 2;
#endif
						if (srv_PutConnSCommand(header, pkt) == -1) {
							return -1;
						}
					}
					/* Stored here rather than through `status`: the load is then
					 * a scratch pick (c2 fcn.10721c0f) instead of a copy into
					 * status's register, which advances the pick cursor once and
					 * gives the lobby sprintfs the reference's ecx/edx. */
					*conn = *conn & 0xffffff7d | 0x200;
					goto done_inner;
				}
				if (connection_flags & 0x200) {
					LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x5df, "LOBBY mode", 1);
					if (*LB_SLOT(0x18) == 0x5f) {
						if (lb_ExLobbyServerCommand(conn, (int) LB_SLOT(0x18)) == -1) {
							return -1;
						}
						sprintf(logbuf_lo, "status after lb_ExLobbyServerCommand: %i", *conn);
						LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x5e5, logbuf_lo, 1);
					}
					*conn = *conn & 0xffffff7f;
					sprintf(logbuf_lo, "leaving lobby branch: %i", *conn);
					LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x5e9, logbuf_lo, 1);
					goto done_inner;
				}
				if (connection_flags & 8) {
					if (*LB_SLOT(0x18) == 8) {
						unsigned int total;
						total = *(unsigned int*) LB_SLOT(0x28);
						/* Both stores plain and issued before the memset: that is
						 * what lets msvc6 sink the rep stosd below the two pushes
						 * the way the original does. Making either store volatile,
						 * or moving the memset first, rotates the registers here
						 * and in the memcpy arm below. */
						srv_DownloadState.total_size = total;
						srv_DownloadReceivedBytes = 0;
						memset(srv_DownloadState.slots, 0xff, 32);
						srv_DownloadState.buffer = (unsigned int) m_alloc(total, "srv_LoadBuf");
					}
					else if (*LB_SLOT(0x18) == 9) {
						unsigned int rec;
						unsigned int buf;
						/* Both addends in plain locals, received first: the two
						 * loads are scratch picks (eax, ecx) ahead of the source
						 * lea, giving `lea edi,[ecx+eax]`, and they advance the
						 * pick cursor twice, which puts every later scratch
						 * register in the reference's order. Volatile locals made
						 * them non-advancing copies; inline reads load into edi
						 * and emit `add edi,ecx`. */
						rec = srv_DownloadReceivedBytes;
						buf = srv_DownloadState.buffer;
						memcpy((void*) (buf + rec), LB_SLOT(0x28), 0x80);
						srv_DownloadReceivedBytes = srv_DownloadReceivedBytes + 0x80;
					}
					if (srv_DownloadReceivedBytes >= srv_DownloadState.total_size) {
						*conn = *conn & 0xfffffff7;
					}
					connection_flags = *conn & 0xffffff7f;
					goto set_status;
				}
				if (connection_flags & 4) {
					sprintf(logbuf_hi, "Unexpected Request from connection nr %i", i);
					LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x609, logbuf_hi, 1);
					*conn = *conn & 0xffffff7f;
					pktbuf[0] = 2;
					if (srv_PutConnSCommand(conn, pktbuf) == -1) {
						return -1;
					}
					goto done_inner;
				}
				/* The slot store is duplicated per arm rather than issued once
				 * above the test: that is what stops msvc6 hoisting the shared
				 * srv_QueueCommandForProcessing prefix, so each arm keeps the
				 * original's own `mov [ebp+0x1b],bl` / `lea` / `push` / `call`. */
				if (connection_flags & 0x10) {
					*LB_SLOT(0x1b) = (unsigned char) i;
					if (srv_QueueCommandForProcessing(conn, LB_SLOT(0x18)) != 0) {
						return -1;
					}
					connection_flags = *conn & 0xffffff6f;
					goto set_status;
				}
				*LB_SLOT(0x1b) = (unsigned char) i;
				if (srv_QueueCommandForProcessing(conn, LB_SLOT(0x18)) != 0) {
					return -1;
				}
				connection_flags = *conn & 0xffffff7f;
			set_status:
				*conn = connection_flags;
			done_inner:;
			} while ((*(unsigned char*) conn & 1) != 0);
			/* Compared unsigned: with `ret == -1` the Processor Pack optimizer folds this
			 * check away, while the German server keeps it (0x10009eea). */
			if ((unsigned int) ret == 0xffffffff) {
				return -1;
			}
		}
	}

	/* One byte load feeds both flag tests: the original checks 0x80 before
	 * looping back on bit 0, so the loop condition is re-tested at the bottom
	 * off the same `mov al`. All three exits of this loop share the single
	 * `xor eax,eax` epilogue below. */
	while ((*(unsigned char*) &srv_OverflowConnectionFlags & 1) != 0) {
		if (srv_ReceivePacketHeader((unsigned int*) &srv_OverflowConnectionFlags) == -1) {
			goto done;
		}
		admin_flags = *(unsigned char*) &srv_OverflowConnectionFlags;
		if ((admin_flags & 0x80) != 0) {
			pktbuf[0] = 2;
			srv_PutConnSCommand((unsigned int*) &srv_OverflowConnectionFlags, pktbuf);
			cm_ClosePlayerConnection((unsigned int*) &srv_OverflowConnectionFlags);
			goto done;
		}
	}
done:
	return 0;
#undef LB_SLOT
}

void list_unlink_relink(char* ctx, char* node);

#pragma optimize("w", on)
/* ADDRESS: SERVERDE 0x10009f70 */
int ProcessSendData(void)
{
	unsigned char* slot_cursor;
	int result;
	unsigned int* pending_outgoing_command;
#if defined(REBREW_SERVERDE)
	int offset;

	/* Native 0x10009f74 iterates a byte offset, not a connection pointer. */
	offset = 0;
#else
	slot_cursor = srv_ConnectionSlots;
#endif
	do {
#if defined(REBREW_SERVERDE)
		slot_cursor = srv_ConnectionSlots + offset * 0x264264;
#endif
		if ((slot_cursor[0] & 1) != 0) {
			result = srv_SendPlayerData((unsigned int*) slot_cursor);
			if (result == -1) {
				return -1;
			}
			while (1) {
				pending_outgoing_command = *(unsigned int**) (slot_cursor + 0x2641f4);
				if (pending_outgoing_command == 0 || (*(unsigned int*) slot_cursor & 0x100) == 0) {
					break;
				}
#if defined(REBREW_SERVERDE)
				memcpy(srv_ConnectionSlots + offset * 0x264264 + 0xb1, pending_outgoing_command, 0x99);
				list_unlink_relink((char*) slot_cursor, (char*) pending_outgoing_command);
#else
				memcpy(slot_cursor + 0xb1, pending_outgoing_command, 0x99);
				list_unlink_relink((char*) slot_cursor, *(char**) (slot_cursor + 0x2641f4));
#endif
				*(unsigned int*) slot_cursor &= ~0x100;
				result = srv_SendPlayerData((unsigned int*) slot_cursor);
				if (result == -1) {
					return -1;
				}
			}
			if (result == -1) {
				return -1;
			}
		}
#if defined(REBREW_SERVERDE)
		offset++;
	} while (offset < 8);
#else
		slot_cursor += 0x264264;
	} while ((int) slot_cursor < (int) srv_ConnectionSlots + 0x1321320);
#endif
	return 0;
}
#pragma optimize("", on)

void* memcpy(void*, const void*, unsigned int);

int srv_QueueCommandForProcessing(unsigned int* player_slot, unsigned char* cmd_data)
{
	char* queued_command_node;
	int queue_tail;

	queued_command_node = *(char**) ((int) player_slot + 0x2641f8);
	if (queued_command_node == 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x671, "Commandbuffer full!\n", 1);
		return -1;
	}
	*(int*) ((int) player_slot + 0x2641f8) = *(int*) (queued_command_node + 0x95);
	memcpy(queued_command_node, cmd_data, 0x99);
	*(short*) (queued_command_node + 1) = ahm_GetCommandPayloadSize((unsigned char*) queued_command_node);
	queue_tail = *(int*) ((int) player_slot + 0x2641f0);
	if (queue_tail != 0) {
		while (*(int*) (queue_tail + 0x95) != 0) {
			queue_tail = *(int*) (queue_tail + 0x95);
		}
		*(int*) (queued_command_node + 0x91) = queue_tail;
		*(int*) (queued_command_node + 0x95) = 0;
		*(char**) (queue_tail + 0x95) = queued_command_node;
		return 0;
	}
	*(int*) (queued_command_node + 0x91) = 0;
	*(int*) (queued_command_node + 0x95) = 0;
	*(char**) ((int) player_slot + 0x2641f0) = queued_command_node;
	return 0;
}

/* Queues a player command for processing. Wraps the command
 * with player slot info and adds to the processing queue. */

int srv_PutConnSCommand(unsigned int* player_slot, unsigned char* cmd_data)
{
	char* outgoing_command_node;
	int queue_tail;

	outgoing_command_node = *(char**) ((int) player_slot + 0x2641fc);
	if (outgoing_command_node == 0) {
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x6b0, "Commandbuffer full!\n", 1);
		return -1;
	}
	*(int*) ((int) player_slot + 0x2641fc) = *(int*) (outgoing_command_node + 0x95);
	memcpy(outgoing_command_node, cmd_data, 0x99);
	*(short*) (outgoing_command_node + 1) = ahm_GetCommandPayloadSize((unsigned char*) outgoing_command_node);
	queue_tail = *(int*) ((int) player_slot + 0x2641f4);
	if (queue_tail != 0) {
		while (*(int*) (queue_tail + 0x95) != 0) {
			queue_tail = *(int*) (queue_tail + 0x95);
		}
		*(int*) (outgoing_command_node + 0x91) = queue_tail;
		*(int*) (outgoing_command_node + 0x95) = 0;
		*(char**) (queue_tail + 0x95) = outgoing_command_node;
		return 0;
	}
	*(int*) (outgoing_command_node + 0x91) = 0;
	*(int*) (outgoing_command_node + 0x95) = 0;
	*(char**) ((int) player_slot + 0x2641f4) = outgoing_command_node;
	return 0;
}

/* Unlinks a node from its current position in a doubly-linked
 * list and relinks it at the head. Used for LRU ordering. */

/* ADDRESS: SERVERDE 0x1000a140 */
void list_unlink_relink(char* ctx, char* node)
{
	int prev;
	int next;
	prev = *(int*) (node + 0x91);
	if (prev) {
		next = *(int*) (node + 0x95);
		*(int*) (prev + 0x95) = next;
	}
	else {
		next = *(int*) (node + 0x95);
		*(int*) (ctx + 0x2641f4) = next;
	}
	next = *(int*) (node + 0x95);
	if (next) {
		prev = *(int*) (node + 0x91);
		*(int*) (next + 0x91) = prev;
	}
	*(int*) (node + 0x91) = 0;
	prev = *(int*) (ctx + 0x2641fc);
	*(int*) (node + 0x95) = prev;
	*(int*) (ctx + 0x2641fc) = (int) node;
}

/* Processes all queued commands in order. Dequeues each
 * command, dispatches to the appropriate Chk/Ex handler
 * pair, and writes response data back to clients. */

extern int (*cm_CommandDispatchTable[106])(unsigned char*, int); /* 0x1002c3f8 */
int cm_CheckCommandGroup(char* cmd_payload);

/* ADDRESS: SERVERDE 0x1000a1b0 */
int cm_ProcessCommandQueue(void* a)
{
	char* tab;
	char* pkt;
	char* held;
	char* next;
	char* slot;
	char** nextp;
	int i;
	int ok;
	unsigned char type;
	unsigned char t2;
#if defined(REBREW_SERVERDE)
	int tab_slot;
#endif

	(void) a;
#if defined(REBREW_SERVERDE)
	/* The German build indexes the per-slot queue tables by slot number. */
#define PQ_TAB(off) ((char*) srv_ConnectionSlots + tab_slot * 0x264264 + 0x2641f0 + (off))
	for (tab_slot = 0; tab_slot < 8; tab_slot++) {
#else
#define PQ_TAB(off) (tab + (off))
	for (tab = (char*) srv_ConnectionSlots + 0x2641f0; (int) tab < (int) srv_ConnectionSlots + 0x1585510;
		 tab += 0x264264) {
#endif
		pkt = *(char**) PQ_TAB(0);
		held = 0;
		while (pkt != 0) {
			next = *(char**) (pkt + 0x95);
			nextp = (char**) (pkt + 0x95);
			type = *(volatile unsigned char*) pkt;
			ok = 1;
			if (held == 0) {
				if (type == 5) {
					held = pkt;
				}
			}
			else if (type == 6) {
				if (cm_CheckCommandGroup(held) == 0) {
					ok = 0;
				}
				nextp = (char**) (held + 0x95);
				next = *nextp;
				pkt = held;
				held = 0;
			}
			if (held != 0) {
				ok = 0;
			}
			if (!ok) {
				goto advance;
			}
			/* Unlink pkt from the incoming queue head and push it onto the freelist. */
			if (pkt == *(char**) PQ_TAB(0)) {
				*(char**) PQ_TAB(0) = next;
			}
			else {
				*(char**) (*(char**) (pkt + 0x91) + 0x95) = *nextp;
				*(char**) (*nextp + 0x91) = *(char**) (pkt + 0x91);
			}
			*(char**) (pkt + 0x91) = 0;
			*nextp = *(char**) PQ_TAB(8);
			*(char**) PQ_TAB(8) = pkt;

			t2 = *(unsigned char*) pkt;
			if (t2 < 0x6a) {
				if (t2 == 0x20 && *(unsigned char*) (pkt + 0x10) == 0xe) {
					slot = (char*) &(
						(unsigned int*) srv_ConnectionSlots
					)[(unsigned int) *(unsigned char*) (pkt + 3) * 0x99099];
					if ((*(unsigned char*) slot & 0x40) != 0) {
						LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x72e, "Multisync!!!", 1);
					}
				}
				if (cm_CommandDispatchTable[*(unsigned char*) pkt](pkt, 0) == 0) {
					if (*(unsigned char*) pkt == 0x20 && *(unsigned char*) (pkt + 0x10) == 0xe) {
						slot = (char*) srv_ConnectionSlots + (unsigned int) *(unsigned char*) (pkt + 3) * 0x264264;
						memcpy(
							(char*) srv_ConnectionSlots + 0x264154 +
								(unsigned int) *(unsigned char*) (pkt + 3) * 0x264264,
							pkt,
							0x99
						);
						goto advance;
					}
					t2 = ((unsigned char*) srv_ConnectionSlots)[(unsigned int) *(unsigned char*) (pkt + 3) * 0x264264];
					slot = (char*) srv_ConnectionSlots + (unsigned int) *(unsigned char*) (pkt + 3) * 0x264264;
					if ((t2 & 1) != 0) {
						if (srv_PutConnSCommand((unsigned int*) slot, (unsigned char*) pkt) == -1) {
							return -1;
						}
					}
					*(int*) (pkt + 4) = -1;
					i = 0;
					slot = (char*) srv_ConnectionSlots;
					do {
						if (i != (int) *(unsigned char*) (pkt + 3) && (*(unsigned char*) slot & 1) != 0) {
							if (srv_PutConnSCommand((unsigned int*) slot, (unsigned char*) pkt) == -1) {
								return -1;
							}
						}
						slot += 0x264264;
						i++;
					} while ((int) slot < (int) srv_ConnectionSlots + 0x1321320);
					goto advance;
				}
			queued:
				if ((*(unsigned char*) &(
						 (unsigned int*) srv_ConnectionSlots
					 )[(unsigned int) *(unsigned char*) (pkt + 3) * 0x99099] &
					 1) != 0) {
					*(unsigned char*) pkt = 2;
					slot = (char*) &(
						(unsigned int*) srv_ConnectionSlots
					)[(unsigned int) *(unsigned char*) (pkt + 3) * 0x99099];
					if (srv_PutConnSCommand((unsigned int*) slot, (unsigned char*) pkt) == -1) {
						return -1;
					}
				}
			}
			else {
				LogMessageInternal(
					"D:\\Develop\\DieGildeAddOnServer\\server.c",
					0x756,
					"Command-Type out of Range!\n",
					1
				);
			}
		advance:
			pkt = next;
		}
	}
	return 0;
#undef PQ_TAB
}

/* ADDRESS: SERVERDE 0x1000a3c0 */
void srv_LogWinsockError(int err_code)
{
	char buf[256];

	switch (err_code) {
	case 0x276d:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x769, s_WSANOTINITIALISED, 1);
		return;
	case 0x2742:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x76b, s_WSAENETDOWN, 1);
		return;
	case 0x271e:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x76d, s_WSAEFAULT, 1);
		return;
	case 0x2749:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x76f, s_WSAENOTCONN, 1);
		return;
	case 0x2714:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x771, s_WSAEINTR, 1);
		return;
	case 0x2734:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x773, s_WSAEINPROGRESS, 1);
		return;
	case 0x2744:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x775, s_WSAENETRESET, 1);
		return;
	case 0x2736:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x777, s_WSAENOTSOCK, 1);
		return;
	case 0x273d:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x779, s_WSAEOPNOTSUPP, 1);
		return;
	case 0x274a:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x77b, s_WSAESHUTDOWN, 1);
		return;
	case 0x2733:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x77d, s_WSAEWOULDBLOCK, 1);
		return;
	case 0x2738:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x77f, s_WSAEMSGSIZE, 1);
		return;
	case 0x2726:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x781, s_WSAEINVAL, 1);
		return;
	case 0x2745:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x783, s_WSAECONNABORTED, 1);
		return;
	case 0x274c:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x785, s_WSAETIMEDOUT, 1);
		return;
	case 0x2746:
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x787, s_WSAECONNRESET, 1);
		return;
	default:
		sprintf(buf, s_Unknown_winsock_error_u, err_code);
		LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 0x789, buf, 1);
		return;
	}
}

/* Client-only statistic-dump formatters (the Gold T&L client's order).  No
 * server function calls them, so /OPT:REF discards them; their absolute
 * fixups still count toward LINK's .reloc reservation. */

void srv_FormatStatDumpBegin(void)
{
	char buf[0x400];

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 1749, "srv_FormatStatDumpBegin(): enter", 1);
#endif
	sprintf(buf, "++++++++++ Begin statistic dump in round %i +++++++++", gm_CurrentYear);
#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 1752, buf, 1);
#endif
}

#if !defined(REBREW_SERVER)
/* Name and unit inferred from the adjacent client statistic formatters. */
/* ADDRESS: GOLDDETL 0x004d3ab0 */
/* ADDRESS: GOLDDE 0x004e58e0 */
void srv_FormatStatIdentity(unsigned char* entity, char* out)
{
	char* name;

	if (entity[2] >= 10) {
		name = srv_EntityKindNames[10];
	}
	else {
		name = srv_EntityKindNames[entity[2]];
	}
	sprintf(
		out,
		"%i\t%i\t%i\t%s\t%s\t%i\t%s\t%i\t%s\t%s\t%s\t%s\t",
		gm_CurrentYear,
		*(int*) (entity + 4),
		*(unsigned short*) entity,
		name,
		entity + 0x30,
		entity[8],
		txt_TextEntries[1161 + entity[9]],
		*(unsigned short*) (entity + 0xa),
		txt_TextEntries[1158 + entity[0xc]],
		txt_TextEntries[276 + entity[0xd]],
		txt_TextEntries[304 + entity[0x164]],
		txt_TextEntries[525 + entity[0x165]]
	);
}
#endif

/* ADDRESS: GOLDDETL 0x004d3b50 */
/* ADDRESS: GOLDDE 0x004e5980 */
void srv_FormatStatAttributes(char* entity, char* out)
{
	unsigned int f;

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 1760, "srv_FormatStatAttributes(): enter", 1);
#endif
	sprintf(
		out,
		"%5.2f\t %5.2f\t %5.2f\t %5.2f\t %5.2f\t %5.2f\t %i\t",
		*(float*) (entity + 0x10),
		*(float*) (entity + 0x14),
		*(float*) (entity + 0x18),
		*(float*) (entity + 0x1c),
		*(float*) (entity + 0x20),
		*(int*) (entity + 0x24),
		*(short*) (entity + 0x28)
	);
	f = *(unsigned int*) (entity + 0x2c);
	sprintf(
		out + strlen(out),
		"%i\t %i\t %i\t %i\t %i\t %i\t %i\t %i\t %i\t",
		f & 0xf,
		(f >> 4) & 0xf,
		(f >> 8) & 0xf,
		(f >> 12) & 3,
		(f >> 14) & 7,
		(f >> 17) & 7,
		(f >> 20) & 7,
		(f >> 23) & 3,
		(f >> 25) & 0xf
	);
}

/* ADDRESS: GOLDDETL 0x004d3c10 */
/* ADDRESS: GOLDDE 0x004e5a40 */
void srv_FormatStatSkills(unsigned char* entity, char* out)
{
#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 1773, "srv_FormatStatSkills(): enter", 1);
#endif
	sprintf(out, "%i\t%i\t%i\t%i\t%i\t", entity[0x80], entity[0x81], entity[0x82], entity[0x83], entity[0x84]);
}

#if !defined(REBREW_SERVER)
/* Name and unit inferred from the adjacent client statistic formatters. */
/* ADDRESS: GOLDDETL 0x004d3c60 */
/* ADDRESS: GOLDDE 0x004e5a90 */
void srv_FormatStatAemter(unsigned char* entity, char* out)
{
	sprintf(
		out,
		"%s\t%s\t%s\t%s\t",
		txt_TextEntries[TXT_OFFICE_NAMES + entity[0x166]],
		txt_TextEntries[TXT_OFFICE_NAMES + entity[0x167]],
		txt_TextEntries[TXT_OFFICE_NAMES + entity[0x168]],
		txt_TextEntries[TXT_OFFICE_NAMES + entity[0x169]]
	);
}
#endif

#if !(defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT))
/* Name and unit inferred from the adjacent client statistic formatters. */
/* ADDRESS: GOLDDETL 0x004d3cc0 */
/* ADDRESS: GOLDDE 0x004e5af0 */
void srv_FormatStatTreasury(unsigned short* entity, char* out)
{
	int gm_AccumulateTyped2(char* entity);

	sprintf(
		out,
		"%i\t%i\t%i\t%i\t%i\t%i\t%i\t%i\t",
		*(int*) ((char*) entity + 0x190),
		*(int*) ((char*) entity + 0x194),
		*(int*) ((char*) entity + 0x198),
		*(int*) ((char*) entity + 0x19c),
		*(int*) ((char*) entity + 0x1a0),
		*(int*) ((char*) entity + 0x1a4),
		gm_AccumulateTyped2((char*) entity),
		gm_CalcPersonWealth(*entity)
	);
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004d3d20 */
/* ADDRESS: GOLDDE 0x004e5b50 */
void srv_FormatStatFamily(char* x, char* out)
{
	char buf[0x100];
	int* p;
	char* e;
	int i;

	p = (int*) (x + 0x5c);
	for (i = 0; i < 8; i++, p++) {
		e = gm_LookupEntityRecordById(*p);
		if (e != 0) {
			sprintf(buf, "%i\t%s", *(int*) (e + 4), e + 0x30);
		}
		else {
			sprintf(buf, "%i\t%s", -1, txt_TextEntries[1165]);
		}
		strcat(out, buf);
	}
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDDETL 0x004d3dc0 */
/* ADDRESS: GOLDDE 0x004e5bf0 */
void srv_FormatStatEntity(unsigned short* e)
{
	char buf[0x1fb8];

	if (e == 0 || *e == 0xffff) {
		return;
	}
	memset(buf, 0, sizeof(buf));
	srv_FormatStatIdentity((unsigned char*) e, buf + strlen(buf));
	srv_FormatStatAttributes((char*) e, buf + strlen(buf));
	srv_FormatStatSkills((unsigned char*) e, buf + strlen(buf));
	srv_FormatStatAemter((unsigned char*) e, buf + strlen(buf));
	srv_FormatStatTreasury(e, buf + strlen(buf));
	srv_FormatStatFamily((char*) e, buf + strlen(buf));
}
#endif

void srv_FormatStatDumpEnd(void)
{
	char buf[0x400];

#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 1782, "srv_FormatStatDumpEnd(): enter", 1);
#endif
	sprintf(buf, "++++++++++ End statistic dump in round %i +++++++++", gm_CurrentYear);
#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	LogMessageInternal("D:\\Develop\\DieGildeAddOnServer\\server.c", 1785, buf, 1);
#endif
}

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_10028b93[73];
unsigned char _dpad_10028bf8[297];
unsigned char _dpad_10028d24[121];
unsigned char _dpad_10028da0[155];
unsigned char _dpad_10028e3c[210];
unsigned char _dpad_10028f10[91];
unsigned char _dpad_10028f6c[91];
unsigned char _dpad_10028fc8[158];
unsigned char _dpad_10029068[249];
unsigned char _dpad_10029194[133];
unsigned char _dpad_1002921c[133];
unsigned char _dpad_100292a4[74];
unsigned char _dpad_1002931c[99];
unsigned char _dpad_100294d2[154];
unsigned char _dpad_10029594[260];
unsigned char _dpad_10029698[260];
unsigned char _dpad_100297a0[848];
unsigned char _dpad_10029af0[196];
unsigned char _dpad_101de9a0[260];
unsigned char _dpad_101deb18[20058888];
unsigned char _dpad_114ffe24[2507360];
#endif

#if !defined(REBREW_SERVER)
unsigned char _dpad_143a610[112] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
									0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
unsigned char _dpad_143a680[884] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char _dpad_143a9f4[280] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char _dpad_143ab0c[2252] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
#endif
