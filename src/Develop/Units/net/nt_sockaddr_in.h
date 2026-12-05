#ifndef NT_SOCKADDR_IN_H
#define NT_SOCKADDR_IN_H

/* sockaddr_in layout; GOLDTL 0x1552000 is the UDP broadcast destination,
 * 0x1552010 the bound local address. */
struct NT_SOCKADDR_IN {
	short family;
	unsigned short port;
	unsigned long addr;
	char zero[8];
};

#endif
