#ifndef NT_SESSION_INFO_H
#define NT_SESSION_INFO_H

/* A session as a server announces it. The struct and field names are inferred. */
struct NT_SESSION_INFO {
	short a;
	short b;
	short record_size;
	char player_name[0x20];
	unsigned char player_count;
	char pad;
	short server_port;
	char rest[0x40];
};
/* SIZE 0x6a */

#endif
