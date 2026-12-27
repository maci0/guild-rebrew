/* The network unit, D:\develop\units\net\net.c in both client builds: the client's TCP connection
 * to the server (Europa1400Gold_TL.exe 0x4208a0..0x421347). The server links the same source but
 * calls none of its functions, so /OPT:REF discards the code; the winsock error text below, which
 * server.c shares, survives. The discarded code still loads the WS2_32 members only it calls
 * (connect, gethostbyname, gethostname, getsockopt, inet_addr, inet_ntoa, select) and its absolute
 * operands count into LINK's .reloc reservation (archived docs/msvc6-link-layout.md section 5d).
 *
 * The original links objects in file-name order and this run sits between m_alloc and trees, where
 * net sorts; no function here has a server address, so the TU is still placed by --first-va
 * (CMakeLists.txt). server.c reads the strings by name and must not spell the same text as a
 * literal, or the bytes are emitted twice. */

/* The shared network reporter calls the external logger in all three clients. */
#undef LogMessageInternal
#include "../Error/error.h"
#include "DieGildeAddOn/game/game_storage.h"

#include <winsock2.h>

#if !defined(REBREW_SERVER)
#include "Develop/Units/net/net.h"

#include <stdio.h>
#include <string.h>
#endif

#if defined(REBREW_SERVER)
char s_Unknown_winsock_error_u[] = "Unknown winsock error %u!!!";
#else
#define s_Unknown_winsock_error_u "Unknown winsock error %u!!!"
#endif

/* The English server retains named strings. The other builds pool these literals. */
#if defined(REBREW_SERVER) && !defined(REBREW_SERVERDE)

char s_WSAECONNRESET[] = "WSAECONNRESET: The virtual circuit was reset by the remote side executing a "
						 "hard or abortive close. The application should close the socket as it is no "
						 "longer usable. On a UPD-datagram socket this error would indicate that a "
						 "previous send operation resulted in an ICMP >Port Unreachable< message.";

char s_WSAETIMEDOUT[] = "WSAETIMEDOUT: The connection has been dropped because of a network failure or "
						"because the peer system failed to respond.";

char s_WSAECONNABORTED[] = "WSAECONNABORTED: The virtual circuit was terminated due to a time-out or other "
						   "failure. The application should close the socket as it is no longer usable.";

char s_WSAEINVAL[] = "WSAEINVAL: The socket has not been bound with bind, or an unknown flag was "
					 "specified, or MSG_OOB was specified for a socket with SO_OOBINLINE enabled or "
					 "(for byte stream sockets only) len was zero or negative.";

char s_WSAEMSGSIZE[] = "WSAEMSGSIZE: The message was too large to fit into the specified buffer and was truncated.";

char s_WSAEWOULDBLOCK[] = "WSAEWOULDBLOCK: The socket is marked as nonblocking and the receive operation would block.";

char s_WSAESHUTDOWN[] = "WSAESHUTDOWN: The socket has been shut down; it is not possible to receive on a "
						"socket after shutdown has been invoked with how set to SD_RECEIVE or SD_BOTH.";

char s_WSAEOPNOTSUPP[] = "WSAEOPNOTSUPP: MSG_OOB was specified, but the socket is not stream-style such "
						 "as type SOCK_STREAM, OOB data is not supported in the communication domain "
						 "associated with this socket, or the socket is unidirectional and supports only "
						 "send operations.";

char s_WSAENOTSOCK[] = "WSAENOTSOCK: The descriptor is not a socket.";

char s_WSAENETRESET[] = "WSAENETRESET: The connection has been broken due to the keep-alive activity "
						"detecting a failure while the operation was in progress.";

char s_WSAEINPROGRESS[] = "WSAEINPROGRESS: A blocking Windows Sockets 1.1 call is in progress, or the "
						  "service provider is still processing a callback function.";

char s_WSAEINTR[] = "WSAEINTR: The (blocking) call was canceled through WSACancelBlockingCall.";

char s_WSAENOTCONN[] = "WSAENOTCONN: The socket is not connected.";

char s_WSAEFAULT[] =
	"WSAEFAULT: The buf parameter is not completely contained in a valid part of the user address space";

char s_WSAENETDOWN[] = "WSAENETDOWN: The network subsystem has failed!";

char s_WSANOTINITIALISED[] = "WSANOTINITIALISED";

char s_Cant_set_SO_SNDBUF[] = "Can't set SO_SNDBUF on Socket";

char s_Cant_set_SO_RCVBUF[] = "Can't set SO_RCVBUF on Socket";

#else
#define s_WSAECONNRESET                                                                                                \
	"WSAECONNRESET: The virtual circuit was reset by the remote side executing a "                                     \
	"hard or abortive close. The application should close the socket as it is no "                                     \
	"longer usable. On a UPD-datagram socket this error would indicate that a "                                        \
	"previous send operation resulted in an ICMP >Port Unreachable< message."
#define s_WSAETIMEDOUT                                                                                                 \
	"WSAETIMEDOUT: The connection has been dropped because of a network failure or "                                   \
	"because the peer system failed to respond."
#define s_WSAECONNABORTED                                                                                              \
	"WSAECONNABORTED: The virtual circuit was terminated due to a time-out or other "                                  \
	"failure. The application should close the socket as it is no longer usable."
#define s_WSAEINVAL                                                                                                    \
	"WSAEINVAL: The socket has not been bound with bind, or an unknown flag was "                                      \
	"specified, or MSG_OOB was specified for a socket with SO_OOBINLINE enabled or "                                   \
	"(for byte stream sockets only) len was zero or negative."
#define s_WSAEMSGSIZE "WSAEMSGSIZE: The message was too large to fit into the specified buffer and was truncated."
#define s_WSAEWOULDBLOCK "WSAEWOULDBLOCK: The socket is marked as nonblocking and the receive operation would block."
#define s_WSAESHUTDOWN                                                                                                 \
	"WSAESHUTDOWN: The socket has been shut down; it is not possible to receive on a "                                 \
	"socket after shutdown has been invoked with how set to SD_RECEIVE or SD_BOTH."
#define s_WSAEOPNOTSUPP                                                                                                \
	"WSAEOPNOTSUPP: MSG_OOB was specified, but the socket is not stream-style such "                                   \
	"as type SOCK_STREAM, OOB data is not supported in the communication domain "                                      \
	"associated with this socket, or the socket is unidirectional and supports only "                                  \
	"send operations."
#define s_WSAENOTSOCK "WSAENOTSOCK: The descriptor is not a socket."
#define s_WSAENETRESET                                                                                                 \
	"WSAENETRESET: The connection has been broken due to the keep-alive activity "                                     \
	"detecting a failure while the operation was in progress."
#define s_WSAEINPROGRESS                                                                                               \
	"WSAEINPROGRESS: A blocking Windows Sockets 1.1 call is in progress, or the "                                      \
	"service provider is still processing a callback function."
#define s_WSAEINTR "WSAEINTR: The (blocking) call was canceled through WSACancelBlockingCall."
#define s_WSAENOTCONN "WSAENOTCONN: The socket is not connected."
#define s_WSAEFAULT "WSAEFAULT: The buf parameter is not completely contained in a valid part of the user address space"
#define s_WSAENETDOWN "WSAENETDOWN: The network subsystem has failed!"
#define s_WSANOTINITIALISED "WSANOTINITIALISED"
#endif

/* Client state. The server image references none of it, so no server allocation is proven: each object
 * is selectany and leaves with the code. In the client, nt_WsaStarted..nt_SendBytes are the unit's
 * plain .bss (0x6b7d40..0x6b7d64, 36 bytes); the server's unreferenced 44 bytes at 0x10034644, between
 * m_alloc's .bss and the next unit's, are the likely remains. The connection block and the statistics
 * table are COMMON in the client (0x14cbc84..0x14cc360). cm_LastSyncCount is the client command.c's
 * (0xaecde0). */
#if defined(REBREW_SERVER)
__declspec(selectany) int nt_WsaStarted = 0;
__declspec(selectany) char nt_LocalIp[16] = {0};
__declspec(selectany) unsigned int nt_RecvBytes = 0;
__declspec(selectany) unsigned int nt_RecvPackets = 0;
__declspec(selectany) unsigned int nt_SendBytes = 0;
__declspec(selectany) unsigned int nt_SendPackets = 0;
__declspec(selectany) int nt_LastRequCount = 0;
__declspec(selectany) SOCKET nt_Socket = 0;
__declspec(selectany) unsigned char* nt_RecvCmd = 0;
__declspec(selectany) unsigned char* nt_SendCmd = 0;
__declspec(selectany) unsigned short nt_RecvDone = 0;
#if defined(REBREW_SERVERDE)
unsigned short nt_SendDone;
#else
__declspec(selectany) unsigned short nt_SendDone = 0;
#endif
__declspec(selectany) int nt_Closed = 0;
/* Per command type: received packets, received bytes, sent packets, sent bytes. */
__declspec(selectany) unsigned int nt_CmdStats[0x6a][4] = {0};
__declspec(selectany) int cm_LastSyncCount = 0;
#endif

/* A command starts with its type byte and its total length (unaligned word at offset 1). */
#define NT_CMD_LEN(cmd) (*(unsigned short*) ((cmd) + 1))
#define NT_CMD_HEADER 3

/* ADDRESS: GOLDTL 0x004208a0 */
/* ADDRESS: GOLD 0x00424510 */
/* ADDRESS: GOLDDETL 0x0041d800 */
/* ADDRESS: GOLDDE 0x00424510 */
void nt_LogWinsockError(int err_code)
{
	char buf[256];

	switch (err_code) {
	case WSANOTINITIALISED:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x31, s_WSANOTINITIALISED, 1);
		return;
	case WSAENETDOWN:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x33, s_WSAENETDOWN, 1);
		return;
	case WSAEFAULT:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x35, s_WSAEFAULT, 1);
		return;
	case WSAENOTCONN:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x37, s_WSAENOTCONN, 1);
		return;
	case WSAEINTR:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x39, s_WSAEINTR, 1);
		return;
	case WSAEINPROGRESS:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x3b, s_WSAEINPROGRESS, 1);
		return;
	case WSAENETRESET:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x3d, s_WSAENETRESET, 1);
		return;
	case WSAENOTSOCK:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x3f, s_WSAENOTSOCK, 1);
		return;
	case WSAEOPNOTSUPP:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x41, s_WSAEOPNOTSUPP, 1);
		return;
	case WSAESHUTDOWN:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x43, s_WSAESHUTDOWN, 1);
		return;
	case WSAEWOULDBLOCK:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x45, s_WSAEWOULDBLOCK, 1);
		return;
	case WSAEMSGSIZE:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x47, s_WSAEMSGSIZE, 1);
		return;
	case WSAEINVAL:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x49, s_WSAEINVAL, 1);
		return;
	case WSAECONNABORTED:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x4b, s_WSAECONNABORTED, 1);
		return;
	case WSAETIMEDOUT:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x4d, s_WSAETIMEDOUT, 1);
		return;
	case WSAECONNRESET:
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x4f, s_WSAECONNRESET, 1);
		return;
	default:
		sprintf(buf, s_Unknown_winsock_error_u, err_code);
		LogMessageInternal("D:\\develop\\units\\net\\net.c", 0x51, buf, 1);
		return;
	}
}

#if defined(REBREW_SERVER)
#if defined(REBREW_LEGACY_SERVER_LAYOUT)
#define NT_LAYOUT_LOG LogMessageInternal
#else
#define NT_LAYOUT_LOG(file, line, msg, level) ((void) 0)
#endif

/* TL 0x420b70 */
void nt_ResetStats(void)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_ResetStats(): enter", 1);
	memset(nt_CmdStats, 0, sizeof(nt_CmdStats));
	nt_RecvPackets = 0;
	nt_RecvBytes = 0;
	nt_SendPackets = 0;
	nt_SendBytes = 0;
}

/* TL 0x420ba0 */
void nt_CountCmd(unsigned char* cmd, unsigned int len, char received)
{
	int col;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_CountCmd(): enter", 1);
	if (cmd != 0 && len > *cmd && *cmd < 0x6a) {
		col = received ? 0 : 2;
		nt_CmdStats[*cmd][col]++;
		nt_CmdStats[*cmd][col + 1] += len;
	}
}

/* TL 0x420bf0: formats the totals and each command type's share; the text is not printed. */
void nt_FormatStats(void)
{
	char line[256];
	char total[128];
	unsigned int type;

	sprintf(
		total,
		"Recv: %u Packets w/ %u bytes, Send: %u Packets w/ %u bytes",
		nt_RecvPackets,
		nt_RecvBytes,
		nt_SendPackets,
		nt_SendBytes
	);
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, total, 1);
	for (type = 0; type < 0x6a; type++) {
		sprintf(
			line,
			"%u. Recv: %u Packets (%02f%%) w/ %u bytes (%02f%%), Send: %u Packets (%02f%%) w/ %u bytes (%02f%%)",
			type,
			nt_CmdStats[type][0],
			(double) nt_CmdStats[type][0] * 100.0 / (double) nt_RecvPackets,
			nt_CmdStats[type][1],
			(double) nt_CmdStats[type][1] * 100.0 / (double) nt_RecvBytes,
			nt_CmdStats[type][2],
			(double) nt_CmdStats[type][2] * 100.0 / (double) nt_SendPackets,
			nt_CmdStats[type][3],
			(double) nt_CmdStats[type][3] * 100.0 / (double) nt_SendBytes
		);
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, line, 1);
	}
}

/* TL 0x420d20: the local host's address as dotted text, resolved once. */
char* nt_GetLocalIp(void)
{
	char host[512];
	WSADATA wsa;
	struct hostent* h;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_GetLocalIp(): enter", 1);
	if (nt_LocalIp[0] == 0) {
		if (nt_WsaStarted == 0) {
			WSAStartup(2, &wsa);
		}
		if (gethostname(host, sizeof(host)) == 0) {
			h = gethostbyname(host);
			if (h != 0) {
				strcpy(nt_LocalIp, inet_ntoa(*(struct in_addr*) h->h_addr_list[0]));
			}
		}
		if (nt_WsaStarted == 0) {
			WSACleanup();
		}
	}
	return nt_LocalIp;
}

/* TL 0x420db0: opens a non-blocking TCP connection to host:port, waiting up to 16 half-second select
 * rounds; returns the socket or -1. */
int nt_Connect(char* host, int port)
{
	WSADATA wsa;
	fd_set fds;
	char buf[128];
	struct sockaddr_in addr;
	struct timeval tv;
	struct hostent* h;
	int len;
	int opt;
	SOCKET s;
	int i;
	int r;
	int res;

	nt_ResetStats();
	res = -1;
	nt_Socket = res;
	nt_RecvCmd = 0;
	nt_SendCmd = 0;
	nt_RecvDone = 0;
	nt_SendDone = 0;
	nt_Closed = 0;
	if (host == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Connect(): host == NULL", 1);
		goto done;
	}
	WSAStartup(2, &wsa);
	nt_WsaStarted = 1;
	s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (s != INVALID_SOCKET) {
		opt = 1;
		if (setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (char*) &opt, 4) == SOCKET_ERROR) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			NT_LAYOUT_LOG(
				"D:\\develop\\units\\net\\net.c",
				__LINE__,
				"nt_Connect(): setsockopt SO_REUSEADDR failed",
				1
			);
			goto fail;
		}
		opt = 1;
		if (setsockopt(s, SOL_SOCKET, SO_DONTLINGER, (char*) &opt, 4) == SOCKET_ERROR) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			NT_LAYOUT_LOG(
				"D:\\develop\\units\\net\\net.c",
				__LINE__,
				"nt_Connect(): setsockopt SO_DONTLINGER failed",
				1
			);
			goto fail;
		}
		opt = 0x40000;
		if (setsockopt(s, SOL_SOCKET, SO_RCVBUF, (char*) &opt, 4) == SOCKET_ERROR) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Connect(): setsockopt SO_RCVBUF failed", 1);
			goto fail;
		}
		opt = 0x20000;
		if (setsockopt(s, SOL_SOCKET, SO_SNDBUF, (char*) &opt, 4) == SOCKET_ERROR) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Connect(): setsockopt SO_SNDBUF failed", 1);
			goto fail;
		}
		opt = 1;
		if (ioctlsocket(s, FIONBIO, (unsigned long*) &opt) == SOCKET_ERROR) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Connect(): ioctlsocket FIONBIO failed", 1);
			goto fail;
		}
		addr.sin_family = AF_INET;
		addr.sin_addr.s_addr = inet_addr(host);
		if (addr.sin_addr.s_addr == INADDR_NONE) {
			h = gethostbyname(host);
			if (h == 0) {
				/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
				NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Connect(): Unknown host", 1);
				goto fail;
			}
			addr.sin_addr.s_addr = *(unsigned long*) h->h_addr_list[0];
		}
		addr.sin_port = htons((unsigned short) port);
		if (connect(s, (struct sockaddr*) &addr, 16) != 0 && WSAGetLastError() != WSAEWOULDBLOCK) {
			nt_LogWinsockError(WSAGetLastError());
			goto fail;
		}
		tv.tv_sec = 0;
		tv.tv_usec = 500000;
		for (i = 0; i < 16; i++) {
			fds.fd_array[0] = s;
			fds.fd_count = 1;
			r = select(1, 0, &fds, 0, &tv);
			if (r == SOCKET_ERROR) {
				break;
			}
			if (r != 0) {
				goto connected;
			}
		}
		nt_LogWinsockError(WSAGetLastError());
	fail:
		shutdown(s, 2);
		closesocket(s);
	}
	nt_WsaStarted = 0;
	WSACleanup();
	goto done;
connected:
	len = 4;
	if (getsockopt(s, SOL_SOCKET, SO_SNDBUF, (char*) &opt, &len) != SOCKET_ERROR) {
		sprintf(buf, "getsockopt SO_SNDBUF: %d", opt);
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, buf, 1);
	}
	len = 4;
	if (getsockopt(s, SOL_SOCKET, SO_RCVBUF, (char*) &opt, &len) != SOCKET_ERROR) {
		sprintf(buf, "getsockopt SO_RCVBUF: %d", opt);
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, buf, 1);
	}
	nt_Socket = s;
	res = s;
done:
	return res;
}

/* TL 0x421050 */
void nt_Disconnect(void)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Disconnect(): enter", 1);
	if (nt_Socket != INVALID_SOCKET) {
		shutdown(nt_Socket, 2);
		closesocket(nt_Socket);
		nt_Socket = INVALID_SOCKET;
		nt_Closed = 1;
	}
	WSACleanup();
	nt_WsaStarted = 0;
}

/* TL 0x4210a0: reads the pending command into nt_RecvCmd, header first. Returns 1 when the connection
 * is gone, else 0. */
int nt_Recv(void)
{
	char buf[256];
	unsigned char* cmd;
	int n;
	int err;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Recv(): enter", 1);
	if (nt_Socket == INVALID_SOCKET) {
		return 1;
	}
	if (nt_RecvCmd == 0) {
		return 0;
	}
	if (nt_RecvDone < NT_CMD_HEADER) {
		n = recv(nt_Socket, (char*) nt_RecvCmd + nt_RecvDone, NT_CMD_HEADER - nt_RecvDone, 0);
		if (n == 0) {
			nt_Disconnect();
			return 1;
		}
		if (n == SOCKET_ERROR) {
			goto error;
		}
		nt_RecvDone += n;
		nt_RecvBytes += n;
		if (nt_RecvDone < NT_CMD_HEADER) {
			return 0;
		}
	}
	n = recv(nt_Socket, (char*) nt_RecvCmd + nt_RecvDone, NT_CMD_LEN(nt_RecvCmd) - nt_RecvDone, 0);
	if (n == 0) {
		nt_Disconnect();
		return 1;
	}
	if (n == SOCKET_ERROR) {
	error:
		err = WSAGetLastError();
		if (err == WSAEWOULDBLOCK) {
			return 0;
		}
		nt_LogWinsockError(err);
		nt_Disconnect();
		return 1;
	}
	nt_RecvBytes += n;
	nt_RecvDone += n;
	if (nt_RecvDone == NT_CMD_LEN(nt_RecvCmd)) {
		cmd = nt_RecvCmd;
		if (*(int*) (cmd + 4) != -1) {
			if (*(int*) (cmd + 8) == nt_LastRequCount + 1) {
				nt_LastRequCount = *(int*) (cmd + 8);
			}
#if defined(REBREW_SERVER)
			else if (*(int*) (cmd + 8) == cm_LastSyncCount) {
#else
			else if (*(int*) (cmd + 8) == command_FrontStore.cm_LastSyncCount) {
#endif
				sprintf(
					buf,
					"nt_Recv(): Received a Command with Count == cm_LastSyncCount, cmd->Count is %li, LastRequCnt is "
					"%li",
					*(int*) (cmd + 8),
#if defined(REBREW_SERVER)
					cm_LastSyncCount
#else
					command_FrontStore.cm_LastSyncCount
#endif
				);
				/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
				NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, buf, 1);
			}
			else if (cmd[0] == 0x20 && cmd[0x10] == 0xe) {
				sprintf(
					buf,
					"nt_Recv(): Received Sync, cmd->Count is %li, LastRequCnt is %li",
					*(int*) (cmd + 8),
					nt_LastRequCount
				);
				/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
				NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, buf, 1);
			}
			else {
				sprintf(
					buf,
					"nt_Recv(): Lost a Command, cmd->Count is %li, nt_LastRequCount is %li",
					*(int*) (cmd + 8),
					nt_LastRequCount
				);
				/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
				NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, buf, 1);
				nt_LastRequCount = *(int*) (cmd + 8);
			}
		}
		nt_CountCmd(nt_RecvCmd, nt_RecvDone, 1);
		nt_RecvCmd = 0;
		nt_RecvDone = 0;
	}
	return 0;
}
/* TL 0x421290: sends the rest of nt_SendCmd. Returns 1 when the connection is gone, else 0. */
int nt_Send(void)
{
	int n;
	int err;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	NT_LAYOUT_LOG("D:\\develop\\units\\net\\net.c", __LINE__, "nt_Send(): enter", 1);
	if (nt_Socket == INVALID_SOCKET) {
		return 1;
	}
	if (nt_SendCmd == 0) {
		return 0;
	}
	n = send(nt_Socket, (char*) nt_SendCmd + nt_SendDone, NT_CMD_LEN(nt_SendCmd) - nt_SendDone, 0);
	if (n == SOCKET_ERROR) {
		err = WSAGetLastError();
		if (err == WSAEWOULDBLOCK) {
			return 0;
		}
		nt_LogWinsockError(err);
		nt_Disconnect();
		return 1;
	}
	nt_SendDone += n;
	nt_SendBytes += n;
	if (nt_SendDone == NT_CMD_LEN(nt_SendCmd)) {
		nt_CountCmd(nt_SendCmd, nt_SendDone, 0);
		nt_SendCmd = 0;
		nt_SendDone = 0;
	}
	return 0;
}

#else

#pragma intrinsic(memcpy, memset)

int nt_WsaInitialized = 0;
char nt_LocalIpString[16] = {0};
unsigned int nt_ReceivedBytes = 0;
unsigned int nt_ReceivedPacketCount = 0;
unsigned int nt_SentBytes = 0;
unsigned int nt_SentPacketCount = 0;

int nt_LastRecvSequence;
NT_CONNECTION nt_Connection;
/* Per packet type: received packets, received bytes, sent packets, sent bytes. */
unsigned int nt_PacketCounts[0x6a][4];

/* ADDRESS: GOLDDETL 0x0041dad0 */
/* ADDRESS: GOLDDE 0x004247e0 */
void nt_ResetPacketStats(void)
{
	memset(nt_PacketCounts, 0, sizeof(nt_PacketCounts));
	nt_ReceivedPacketCount = 0;
	nt_ReceivedBytes = 0;
	nt_SentPacketCount = 0;
	nt_SentBytes = 0;
}

/* ADDRESS: GOLDDETL 0x0041db00 */
/* ADDRESS: GOLDDE 0x00424810 */
void nt_RecordPacketStats(unsigned char* packetData, unsigned int packetLength, char wasReceived)
{
	int packet_count_column;

	if (packetData != 0 && packetLength > *packetData && *packetData < 0x6a) {
		packet_count_column = wasReceived ? 0 : 2;
		nt_PacketCounts[*packetData][packet_count_column]++;
		nt_PacketCounts[*packetData][packet_count_column + 1] += packetLength;
	}
}

/* Formats the totals and each command type's share; the text is not printed. */
/* ADDRESS: GOLDTL 0x00420bf0 */
/* ADDRESS: GOLDDETL 0x0041db50 */
/* ADDRESS: GOLDDE 0x00424860 */
void nt_FormatPacketStats(void)
{
	unsigned int packetType;
	char statsLine[256];

	sprintf(
		statsLine,
		"Recv: %u Packets w/ %u bytes, Send: %u Packets w/ %u bytes",
		nt_ReceivedPacketCount,
		nt_ReceivedBytes,
		nt_SentPacketCount,
		nt_SentBytes
	);
	for (packetType = 0; packetType < 0x6a; packetType++) {
		sprintf(
			statsLine,
			"%u. Recv: %u Packets (%02f%%) w/ %u bytes (%02f%%), Send: %u Packets (%02f%%) w/ %u bytes (%02f%%)",
			packetType,
			nt_PacketCounts[packetType][0],
			((double) nt_PacketCounts[packetType][0] * 100.0) / nt_ReceivedPacketCount,
			nt_PacketCounts[packetType][1],
			((double) nt_PacketCounts[packetType][1] * 100.0) / nt_ReceivedBytes,
			nt_PacketCounts[packetType][2],
			((double) nt_PacketCounts[packetType][2] * 100.0) / nt_SentPacketCount,
			nt_PacketCounts[packetType][3],
			((double) nt_PacketCounts[packetType][3] * 100.0) / nt_SentBytes
		);
	}
}

/* The local host's address as dotted text, resolved once. */
/* ADDRESS: GOLDTL 0x00420d20 */
char* nt_GetLocalIp(void)
{
	char host[512];
	WSADATA wsa;
	struct hostent* h;
	struct in_addr addr;

	if (!nt_LocalIpString[0]) {
		if (!nt_WsaInitialized) {
			WSAStartup(2, &wsa);
		}
		if (!gethostname(host, sizeof(host)) && (h = gethostbyname(host)) != 0) {
			addr = *(struct in_addr*) h->h_addr_list[0];
			strcpy(nt_LocalIpString, inet_ntoa(addr));
		}
		if (!nt_WsaInitialized) {
			WSACleanup();
		}
	}
	return nt_LocalIpString;
}

/* Opens a non-blocking TCP connection to host:port, waiting up to 16
 * half-second select rounds; returns the socket or -1. */
/* ADDRESS: GOLDTL 0x00420db0 */
/* ADDRESS: GOLDDETL 0x0041dc80 */
/* ADDRESS: GOLD 0x00424990 */
/* ADDRESS: GOLDDE 0x00424990 */
int nt_ConnectTcp(char* host, int port)
{
	WSADATA startup_data;
	fd_set writable_set;
	char option_log_buffer[0x80];
	struct sockaddr_in server_address;
	struct timeval poll_timeout;
	struct hostent* host_entry;
	int option_length;
	int option_value;
	SOCKET socket_handle;
	int select_poll_count;
	int select_result;
	int(__stdcall * get_last_error)(void);

	nt_ResetPacketStats();
	socket_handle = INVALID_SOCKET;
	nt_ClientSocket = socket_handle;
	nt_RecvBuffer = 0;
	nt_SendBuffer = 0;
	nt_RecvOffset = 0;
	nt_SendOffset = 0;
	nt_ConnectionClosed = 0;
	if (host == 0) {
		return socket_handle;
	}
	WSAStartup(2, &startup_data);
	nt_WsaInitialized = 1;
	socket_handle = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (socket_handle == INVALID_SOCKET) {
		goto cleanup;
	}
	option_value = 1;
	if (setsockopt(socket_handle, SOL_SOCKET, SO_REUSEADDR, (char*) &option_value, 4) == SOCKET_ERROR) {
		goto fail;
	}
	option_value = 1;
	if (setsockopt(socket_handle, SOL_SOCKET, SO_DONTLINGER, (char*) &option_value, 4) == SOCKET_ERROR) {
		goto fail;
	}
	option_value = 0x40000;
	if (setsockopt(socket_handle, SOL_SOCKET, SO_RCVBUF, (char*) &option_value, 4) == SOCKET_ERROR) {
		goto fail;
	}
	option_value = 0x20000;
	if (setsockopt(socket_handle, SOL_SOCKET, SO_SNDBUF, (char*) &option_value, 4) == SOCKET_ERROR) {
		goto fail;
	}
	option_value = 1;
	if (ioctlsocket(socket_handle, FIONBIO, (unsigned long*) &option_value) == SOCKET_ERROR) {
		goto fail;
	}
	server_address.sin_family = AF_INET;
	server_address.sin_addr.s_addr = inet_addr(host);
	if (server_address.sin_addr.s_addr == INADDR_NONE) {
		host_entry = gethostbyname(host);
		if (host_entry == 0) {
			goto fail;
		}
		server_address.sin_addr.s_addr = *(unsigned long*) host_entry->h_addr_list[0];
	}
	server_address.sin_port = htons((unsigned short) port);
	if (connect(socket_handle, (struct sockaddr*) &server_address, 16) != 0) {
		get_last_error = WSAGetLastError;
		if (get_last_error() != WSAEWOULDBLOCK) {
			nt_LogWinsockError(get_last_error());
			goto fail;
		}
	}
	select_poll_count = 0;
	poll_timeout.tv_sec = 0;
	poll_timeout.tv_usec = 500000;
poll:
	writable_set.fd_array[0] = socket_handle;
	writable_set.fd_count = 1;
	select_result = select(1, 0, &writable_set, 0, &poll_timeout);
	if (select_result == SOCKET_ERROR) {
		goto report;
	}
	if (select_result == 0) {
		select_poll_count++;
		if (select_poll_count < 16) {
			goto poll;
		}
		goto report;
	}
	option_length = 4;
	if (getsockopt(socket_handle, SOL_SOCKET, SO_SNDBUF, (char*) &option_value, &option_length) != SOCKET_ERROR) {
		sprintf(option_log_buffer, "getsockopt SO_SNDBUF: %d", option_value);
	}
	option_length = 4;
	if (getsockopt(socket_handle, SOL_SOCKET, SO_RCVBUF, (char*) &option_value, &option_length) != SOCKET_ERROR) {
		sprintf(option_log_buffer, "getsockopt SO_RCVBUF: %d", option_value);
	}
	nt_ClientSocket = socket_handle;
	return socket_handle;
report:
	nt_LogWinsockError(WSAGetLastError());
fail:
	shutdown(socket_handle, 2);
	closesocket(socket_handle);
cleanup:
	nt_WsaInitialized = 0;
	WSACleanup();
	return -1;
}

/* ADDRESS: GOLD 0x00424c30 */
/* ADDRESS: GOLDTL 0x00421050 */
/* ADDRESS: GOLDDETL 0x0041df20 */
/* ADDRESS: GOLDDE 0x00424c30 */
void nt_CloseClientConnection(void)
{
	if (nt_ClientSocket != -1) {
		shutdown(nt_ClientSocket, 2);
		closesocket(nt_ClientSocket);
		nt_ClientSocket = -1;
		nt_ConnectionClosed = 1;
	}
	WSACleanup();
	nt_WsaInitialized = 0;
}

/* Reads the pending command into nt_RecvBuffer, header first. Returns 1 when the connection is gone, else 0. */
/* ADDRESS: GOLDTL 0x004210a0 */
/* ADDRESS: GOLD 0x00424c80 */
/* ADDRESS: GOLDDETL 0x0041df70 */
/* ADDRESS: GOLDDE 0x00424c80 */
int nt_Recv(void)
{
	int(__stdcall * receiveBytes)(SOCKET, char*, int, int);
	char sequenceMessage[256];
	int receivedCount;
	int err;
	char* packet;

	if (nt_ClientSocket == -1) {
		goto ret_one;
	}
	if (nt_RecvBuffer == 0) {
		return 0;
	}
	receiveBytes = recv;
	if (nt_RecvOffset < NT_CMD_HEADER) {
		receivedCount = receiveBytes(nt_ClientSocket, nt_RecvBuffer + nt_RecvOffset, NT_CMD_HEADER - nt_RecvOffset, 0);
		if (receivedCount == 0) {
			goto fail;
		}
		if (receivedCount == SOCKET_ERROR) {
			goto got_error;
		}
		nt_ReceivedBytes += receivedCount;
		nt_RecvOffset = nt_RecvOffset + receivedCount;
		if (nt_RecvOffset < NT_CMD_HEADER) {
			return 0;
		}
	}
	receivedCount =
		receiveBytes(nt_ClientSocket, nt_RecvBuffer + nt_RecvOffset, NT_CMD_LEN(nt_RecvBuffer) - nt_RecvOffset, 0);
	if (receivedCount == 0) {
		nt_CloseClientConnection();
		return 1;
	}
	if (receivedCount == SOCKET_ERROR) {
	got_error:
		err = WSAGetLastError();
		if (err == WSAEWOULDBLOCK) {
			return 0;
		}
		nt_LogWinsockError(err);
	fail:
		nt_CloseClientConnection();
	ret_one:
		return 1;
	}
	nt_ReceivedBytes += receivedCount;
	nt_RecvOffset = nt_RecvOffset + receivedCount;
	packet = nt_RecvBuffer;
	if (nt_RecvOffset != NT_CMD_LEN(packet)) {
		return 0;
	}
	if (*(int*) (packet + 4) != -1) {
		if (*(int*) (packet + 8) != nt_LastRecvSequence + 1) {
#if defined(REBREW_SERVER)
			if (*(int*) (packet + 8) == cm_LastSyncCount) {
#else
			if (*(int*) (packet + 8) == command_FrontStore.cm_LastSyncCount) {
#endif
				sprintf(
					sequenceMessage,
					"nt_Recv(): Received a Command with Count == cm_LastSyncCount, cmd->Count is %li, LastRequCnt is "
					"%li",
					*(int*) (nt_RecvBuffer + 8),
#if defined(REBREW_SERVER)
					cm_LastSyncCount
#else
					command_FrontStore.cm_LastSyncCount
#endif
				);
				goto purge;
			}
			if (*nt_RecvBuffer == ' ' && nt_RecvBuffer[0x10] == 0x0e) {
				sprintf(
					sequenceMessage,
					"nt_Recv(): Received Sync, cmd->Count is %li, LastRequCnt is %li",
					*(int*) (nt_RecvBuffer + 8),
					nt_LastRecvSequence
				);
				goto purge;
			}
			sprintf(
				sequenceMessage,
				"nt_Recv(): Lost a Command, cmd->Count is %li, nt_LastRequCount is %li",
				*(int*) (nt_RecvBuffer + 8),
				nt_LastRecvSequence
			);
			nt_LastRecvSequence = *(int*) (nt_RecvBuffer + 8);
		}
		else {
			nt_LastRecvSequence = *(int*) (packet + 8);
		}
	}
purge:
	nt_RecordPacketStats((unsigned char*) nt_RecvBuffer, nt_RecvOffset, 1);
	nt_RecvBuffer = 0;
	nt_RecvOffset = 0;
	return 0;
}

/* Sends the rest of nt_SendBuffer. Returns 1 when the connection is gone, else 0. */
/* ADDRESS: GOLDDETL 0x0041e160 */
/* ADDRESS: GOLDDE 0x00424e70 */
int nt_FlushSend(void)
{
	int bytes_sent;
	int socket_error;

	if (nt_ClientSocket == -1) {
		return 1;
	}
	if (nt_SendBuffer == 0) {
		return 0;
	}
	bytes_sent =
		send(nt_ClientSocket, (char*) nt_SendBuffer + nt_SendOffset, NT_CMD_LEN(nt_SendBuffer) - nt_SendOffset, 0);
	if (bytes_sent == SOCKET_ERROR) {
		socket_error = WSAGetLastError();
		if (socket_error == WSAEWOULDBLOCK) {
			return 0;
		}
		nt_LogWinsockError(socket_error);
		nt_CloseClientConnection();
		return 1;
	}
	nt_SendOffset += bytes_sent;
	nt_SentBytes += bytes_sent;
	if (nt_SendOffset == NT_CMD_LEN(nt_SendBuffer)) {
		nt_RecordPacketStats(nt_SendBuffer, nt_SendOffset, 0);
		nt_SendBuffer = 0;
		nt_SendOffset = 0;
	}
	return 0;
}
#endif
