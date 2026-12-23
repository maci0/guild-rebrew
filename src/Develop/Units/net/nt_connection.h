#ifndef NT_CONNECTION_H
#define NT_CONNECTION_H

#ifndef REBREW_SERVER
/*
 * The client's TCP connection. One object in every client (GOLDTL 0x014cbca0,
 * GOLD 0x01460ae0): nt_Recv loads its fields in the native order only as
 * members. The macros keep the names that the server uses for its own globals.
 */
typedef struct NT_CONNECTION {
	int socket;
	char* recv_buffer;
	unsigned char* send_buffer;
	unsigned short recv_offset;
	unsigned short send_offset;
	int closed;
	unsigned int local_shard_index;
} NT_CONNECTION;

extern NT_CONNECTION nt_Connection;

#define nt_ClientSocket (nt_Connection.socket)
#define nt_RecvBuffer (nt_Connection.recv_buffer)
#define nt_SendBuffer (nt_Connection.send_buffer)
#define nt_RecvOffset (nt_Connection.recv_offset)
#define nt_SendOffset (nt_Connection.send_offset)
#define nt_ConnectionClosed (nt_Connection.closed)
#define nt_LocalShardIndex (nt_Connection.local_shard_index)

#endif

#endif
