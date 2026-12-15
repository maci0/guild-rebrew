/* Reconstructed client network statistics read/write views.
 * 106 rows of four Win32 integer words are accessed (0x6a0 bytes).
 * These declarations allocate no storage. Backing allocation and owner unresolved.
 * Columns0/1 count received packets/bytes; columns2/3 count sent packets/bytes.
 * Header name and placement are reconstructed from network users. */
#ifndef CLIENT_NET_STATS_H
#define CLIENT_NET_STATS_H
extern unsigned int nt_PacketStats[0x6a][4];
extern unsigned int nt_ReceivedPacketCount;
extern unsigned int nt_ReceivedBytes;
extern unsigned int nt_SentPacketCount;
extern unsigned int nt_SentBytes;
void nt_SendBroadcast(int packetBuffer, int packetLength);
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
struct NT_SOCKADDR_IN;
extern struct NT_SOCKADDR_IN nt_BroadcastAddr;
extern int nt_BroadcastSocket;
void nt_CloseBroadcastSocket(void);
void nt_CloseClientConnection(void);
void nt_FormatPacketStats(void);
extern char nt_IniHostName[128];
extern unsigned int nt_LocalShardIndex;
void nt_RecordPacketStats(unsigned char* packetData, unsigned int packetLength, char wasReceived);
void nt_ReportWinsockError(int err_code);
void nt_ResetPacketStats(void);
extern int nt_WsaInitialized;
#endif

extern int cm_LastSyncCount;
void nt_Disconnect(void);
int nt_Send(void);

#ifdef REBREW_SERVERDE
extern int nt_Closed;
extern unsigned char* nt_SendCmd;
#endif

#ifndef REBREW_SERVER
struct NT_SOCKADDR_IN;
struct netslot;
extern struct NT_SOCKADDR_IN nt_BroadcastBindAddr;
extern int nt_ConnectionClosed;
extern int nt_LastRecvSequence;
extern char nt_LocalIpString[];
extern struct netslot nt_PublishedSessionSlot;
extern char* nt_RecvBuffer;
extern unsigned short nt_RecvOffset;
extern unsigned char* nt_SendBuffer;
extern unsigned short nt_SendOffset;
extern int nt_ServerDllHandle;
extern char nt_ServerDllPath[];
#endif

#endif
