#ifndef CLIENT_QUEUED_PACKET_H
#define CLIENT_QUEUED_PACKET_H

#pragma pack(push, 1)
/* SIZE 0x99 */
typedef struct pkt99 {
	unsigned char type;
	unsigned short packet_size;
	unsigned char sender_connection_slot;
	int status_slot_index;
	int command_tick;
	int next_fragment_tick;
	unsigned char data[0x80];
	char f_90;
	struct pkt99* prev;
	struct pkt99* next;
} CLIENT_QUEUED_PACKET;
#pragma pack(pop)

#endif
