#include "Develop/Units/net/net.h"
#include <windows.h>
#include <winsock2.h>
#include <string.h>

extern char nt_LocalIpString[];

/* ADDRESS: GOLDTL 0x00420d20 */
char *__cdecl nt_GetLocalIp(void)
{
    char host[512];
    WSADATA wsa;
    struct hostent *h;
    struct in_addr addr;

    if (!nt_LocalIpString[0]) {
        if (!nt_WsaInitialized)
            WSAStartup(2, &wsa);
        if (!gethostname(host, sizeof(host)) && (h = gethostbyname(host)) != 0) {
            addr = *(struct in_addr *)h->h_addr_list[0];
            strcpy(nt_LocalIpString, inet_ntoa(addr));
        }
        if (!nt_WsaInitialized)
            WSACleanup();
    }
    return nt_LocalIpString;
}
