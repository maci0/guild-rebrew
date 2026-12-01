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
void __cdecl nt_SendBroadcast(int buf, int len);
#ifndef REBREW_SERVER
int __cdecl nt_FlushSend(void);
#endif

#endif
