/* Reconstructed client network statistics read/write views.
 * 106 rows of four Win32 integer words are accessed (0x6a0 bytes).
 * These declarations allocate no storage. Backing allocation and owner unresolved.
 * Columns0/1 count received packets/bytes; columns2/3 count sent packets/bytes.
 * Header name and placement are reconstructed from network users. */
#ifndef CLIENT_NET_STATS_H
#define CLIENT_NET_STATS_H
extern int nt_PacketStats[0x6a][4];
extern unsigned int nt_ReceivedPacketCount;
extern int nt_ReceivedBytes;
extern int nt_SentPacketCount;
extern int nt_SentBytes;
void nt_SendBroadcast(int buf, int len);
#ifndef REBREW_SERVER
int nt_FlushSend(void);
#endif


extern int nt_ClientSocket;
void nt_LogWinsockError(int err_code);
extern char s_Cant_set_SO_RCVBUF[];
extern char s_Cant_set_SO_SNDBUF[];
extern char s_Unknown_winsock_error_u[];
extern char s_WSAECONNABORTED[];
extern char s_WSAECONNRESET[];
extern char s_WSAEFAULT[];
extern char s_WSAEINPROGRESS[];
extern char s_WSAEINTR[];
extern char s_WSAEINVAL[];
extern char s_WSAEMSGSIZE[];
extern char s_WSAENETDOWN[];
extern char s_WSAENETRESET[];
extern char s_WSAENOTCONN[];
extern char s_WSAENOTSOCK[];
extern char s_WSAEOPNOTSUPP[];
extern char s_WSAESHUTDOWN[];
extern char s_WSAETIMEDOUT[];
extern char s_WSAEWOULDBLOCK[];
extern char s_WSANOTINITIALISED[];

#ifndef REBREW_SERVER
struct sin_402220;
extern struct sin_402220 nt_BroadcastAddr;
extern int nt_BroadcastSocket;
void nt_CloseBroadcastSocket(void);
void nt_CloseClientConnection(void);
void nt_FormatPacketStats(void);
extern char nt_IniHostName[128];
extern unsigned int nt_LocalShardIndex;
void nt_RecordPacketStats(unsigned char* p, unsigned int n, char flag);
void nt_ReportWinsockError(int err_code);
void nt_ResetPacketStats(void);
extern int nt_WsaInitialized;
#endif


extern int nt_ClientSocket;
void __cdecl nt_LogWinsockError(int err_code);
extern char s_Cant_set_SO_RCVBUF[];
extern char s_Cant_set_SO_SNDBUF[];
extern char s_Unknown_winsock_error_u[];
extern char s_WSAECONNABORTED[];
extern char s_WSAECONNRESET[];
extern char s_WSAEFAULT[];
extern char s_WSAEINPROGRESS[];
extern char s_WSAEINTR[];
extern char s_WSAEINVAL[];
extern char s_WSAEMSGSIZE[];
extern char s_WSAENETDOWN[];
extern char s_WSAENETRESET[];
extern char s_WSAENOTCONN[];
extern char s_WSAENOTSOCK[];
extern char s_WSAEOPNOTSUPP[];
extern char s_WSAESHUTDOWN[];
extern char s_WSAETIMEDOUT[];
extern char s_WSAEWOULDBLOCK[];
extern char s_WSANOTINITIALISED[];

#ifndef REBREW_SERVER
struct sin_402220;
extern struct sin_402220 nt_BroadcastAddr;
extern int nt_BroadcastSocket;
void __cdecl nt_CloseBroadcastSocket(void);
void __cdecl nt_CloseClientConnection(void);
void __cdecl nt_FormatPacketStats(void);
extern char nt_IniHostName[128];
extern unsigned int nt_LocalShardIndex;
void __cdecl nt_RecordPacketStats(unsigned char* p, unsigned int n, char flag);
void __cdecl nt_ReportWinsockError(int err_code);
void __cdecl nt_ResetPacketStats(void);
extern int nt_WsaInitialized;
#endif

#endif
