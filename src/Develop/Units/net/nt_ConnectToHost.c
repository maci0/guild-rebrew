#include "Develop/Units/net/net.h"
#include <windows.h>
#include <winsock.h>
#include <stdio.h>

extern int nt_WsaInitialized;
extern int nt_ClientSocket;
extern char* nt_RecvBuffer;
extern unsigned char* nt_SendBuffer;
extern unsigned short nt_RecvOffset;
extern unsigned short nt_SendOffset;
extern int nt_ConnectionClosed;


/*
 * This aggregate pins the stack layout observed in the disassembly.
 * Base is at [esp+0x10] (above the four saved registers).
 */
struct NtConnectLocals {
    unsigned long value;          /* +0x00 */
    int length;                   /* +0x04 */
    struct timeval timeout;       /* +0x08 */
    struct sockaddr_in address;   /* +0x10 */
    char text[128];               /* +0x20 */
    fd_set writable;              /* +0xA0 */
    WSADATA startup;              /* +0x1A4 */
};
/* ADDRESS: GOLD 0x00424990 */
int nt_ConnectToHost(char *host, int port)
{
    struct NtConnectLocals l;
    SOCKET sock;
    struct hostent *resolved;
    int i;
    int ready;
    int (WINAPI *setopt)(SOCKET, int, int, const char *, int);
    int (WINAPI *getopt)(SOCKET, int, int, char *, int *);
    int (WINAPI *waitwrite)(int, fd_set *, fd_set *, fd_set *, const struct timeval *);
    int (WINAPI *lasterror)(void);

    nt_ResetPacketStats();
    sock = (SOCKET)-1;
    nt_ClientSocket = sock;
    nt_RecvBuffer = 0;
    nt_SendBuffer = 0;
    nt_RecvOffset = 0;
    nt_SendOffset = 0;
    nt_ConnectionClosed = 0;
    if (host == 0)
        return sock;

    WSAStartup(2, &l.startup);
    nt_WsaInitialized = 1;
    sock = socket(2, 1, 6);
    if (sock == (SOCKET)-1)
        goto cleanup;

    setopt = setsockopt;
    l.value = 1;
    if (setopt(sock, 0xffff, 4, (char *)&l.value, 4) == -1)
        goto fail;
    l.value = 1;
    if (setopt(sock, 0xffff, -129, (char *)&l.value, 4) == -1)
        goto fail;
    l.value = 0x40000;
    if (setopt(sock, 0xffff, 0x1002, (char *)&l.value, 4) == -1)
        goto fail;
    l.value = 0x20000;
    if (setopt(sock, 0xffff, 0x1001, (char *)&l.value, 4) == -1)
        goto fail;
    l.value = 1;
    if (ioctlsocket(sock, 0x8004667e, &l.value) == -1)
        goto fail;

    l.address.sin_family = 2;
    l.address.sin_addr.s_addr = inet_addr(host);
    if (l.address.sin_addr.s_addr == -1) {
        resolved = gethostbyname(host);
        if (resolved == 0)
            goto fail;
        l.address.sin_addr.s_addr = *(unsigned long *)resolved->h_addr_list[0];
    }
    l.address.sin_port = htons(port);
    if (connect(sock, (struct sockaddr *)&l.address, 16) != 0) {
        lasterror = WSAGetLastError;
        if (lasterror() != 10035) {
            nt_ReportWinsockError(lasterror());
            goto fail;
        }
    }

    waitwrite = select;
    i = 0;
    l.timeout.tv_sec = 0;
    l.timeout.tv_usec = 500000;
poll:
    l.writable.fd_array[0] = sock;
    l.writable.fd_count = 1;
    ready = waitwrite(1, 0, &l.writable, 0, &l.timeout);
    if (ready == -1)
        goto report;
    if (ready == 0) {
        i++;
        if (i < 16)
            goto poll;
        goto report;
    }

    getopt = getsockopt;
    l.length = 4;
    if (getopt(sock, 0xffff, 0x1001, (char *)&l.value, &l.length) != -1)
        sprintf(l.text, "getsockopt SO_SNDBUF: %d", l.value);
    l.length = 4;
    if (getopt(sock, 0xffff, 0x1002, (char *)&l.value, &l.length) != -1)
        sprintf(l.text, "getsockopt SO_RCVBUF: %d", l.value);
    nt_ClientSocket = sock;
    return sock;

report:
    nt_ReportWinsockError(WSAGetLastError());

fail:
    shutdown(sock, 2);
    closesocket(sock);

cleanup:
    nt_WsaInitialized = 0;
    WSACleanup();
    return -1;
}
