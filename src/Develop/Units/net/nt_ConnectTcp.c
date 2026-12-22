#include <stdio.h>

/* SIZE 0x104 */
typedef struct {
	unsigned int fd_count;
	unsigned int fd_array[64];
} FdSet_420db0;

/* SIZE 0x8 */
typedef struct {
	long tv_sec;
	long tv_usec;
} TimeVal_420db0;

/* SIZE 0x10 */
typedef struct {
	short sin_family;
	unsigned short sin_port;
	unsigned long sin_addr;
	char sin_zero[8];
} SockAddrIn_420db0;

/* SIZE 0x10 */
typedef struct {
	char* h_name;
	char** h_aliases;
	short h_addrtype;
	short h_length;
	char** h_addr_list;
} HostEnt_420db0;

__declspec(dllimport) int __stdcall WSAStartup(unsigned short ver, void* data);
__declspec(dllimport) int __stdcall WSACleanup(void);
__declspec(dllimport) int __stdcall WSAGetLastError(void);
__declspec(dllimport) unsigned int __stdcall socket(int af, int type, int proto);
__declspec(dllimport) int __stdcall setsockopt(unsigned int s, int level, int name, const char* val, int len);
__declspec(dllimport) int __stdcall getsockopt(unsigned int s, int level, int name, char* val, int* len);
__declspec(dllimport) int __stdcall ioctlsocket(unsigned int s, long cmd, unsigned long* arg);
__declspec(dllimport) unsigned long __stdcall inet_addr(const char* cp);
__declspec(dllimport) HostEnt_420db0* __stdcall gethostbyname(const char* name);
__declspec(dllimport) unsigned short __stdcall htons(unsigned short v);
__declspec(dllimport) int __stdcall connect(unsigned int s, const void* addr, int len);
__declspec(dllimport) int __stdcall select(
	int n,
	FdSet_420db0* r,
	FdSet_420db0* w,
	FdSet_420db0* e,
	const TimeVal_420db0* tv
);
__declspec(dllimport) int __stdcall shutdown(unsigned int s, int how);
__declspec(dllimport) int __stdcall closesocket(unsigned int s);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"

/* Opens a non-blocking TCP connection to host:port, waiting up to 16
 * half-second select rounds; returns the socket or -1. */
/* ADDRESS: GOLDTL 0x00420db0 */
/* ADDRESS: GOLDDETL 0x0041dc80 */
/* ADDRESS: GOLD 0x00424990 */
/* ADDRESS: GOLDDE 0x00424990 */
int nt_ConnectTcp(char* host, int port)
{
	char startup_data[0x190];
	FdSet_420db0 writable_set;
	char option_log_buffer[0x80];
	SockAddrIn_420db0 server_address;
	TimeVal_420db0 poll_timeout;
	HostEnt_420db0* host_entry;
	int option_length;
	int option_value;
	unsigned int socket_handle;
	int select_poll_count;
	int select_result;
	int(__stdcall * get_last_error)(void);

	nt_ResetPacketStats();
	socket_handle = (unsigned int) -1;
	nt_ClientSocket = socket_handle;
	nt_RecvBuffer = 0;
	nt_SendBuffer = 0;
	nt_RecvOffset = 0;
	nt_SendOffset = 0;
	nt_ConnectionClosed = 0;
	if (host == 0) {
		return socket_handle;
	}
	WSAStartup(2, startup_data);
	nt_WsaInitialized = 1;
	socket_handle = socket(2, 1, 6);
	if (socket_handle == (unsigned int) -1) {
		goto cleanup;
	}
	option_value = 1;
	if (setsockopt(socket_handle, 0xffff, 4, (char*) &option_value, 4) == -1) {
		goto fail;
	}
	option_value = 1;
	if (setsockopt(socket_handle, 0xffff, ~0x80, (char*) &option_value, 4) == -1) {
		goto fail;
	}
	option_value = 0x40000;
	if (setsockopt(socket_handle, 0xffff, 0x1002, (char*) &option_value, 4) == -1) {
		goto fail;
	}
	option_value = 0x20000;
	if (setsockopt(socket_handle, 0xffff, 0x1001, (char*) &option_value, 4) == -1) {
		goto fail;
	}
	option_value = 1;
	if (ioctlsocket(socket_handle, 0x8004667e, (unsigned long*) &option_value) == -1) {
		goto fail;
	}
	server_address.sin_family = 2;
	server_address.sin_addr = inet_addr(host);
	if (server_address.sin_addr == 0xffffffff) {
		host_entry = gethostbyname(host);
		if (host_entry == 0) {
			goto fail;
		}
		server_address.sin_addr = **(unsigned long**) host_entry->h_addr_list;
	}
	server_address.sin_port = htons(port);
	if (connect(socket_handle, &server_address, 16) != 0) {
		get_last_error = WSAGetLastError;
		if (get_last_error() != 0x2733) {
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
	if (select_result == -1) {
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
	if (getsockopt(socket_handle, 0xffff, 0x1001, (char*) &option_value, &option_length) != -1) {
		sprintf(option_log_buffer, "getsockopt SO_SNDBUF: %d", option_value);
	}
	option_length = 4;
	if (getsockopt(socket_handle, 0xffff, 0x1002, (char*) &option_value, &option_length) != -1) {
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
