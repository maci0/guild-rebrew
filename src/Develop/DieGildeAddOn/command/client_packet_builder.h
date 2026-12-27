#ifndef CLIENT_PACKET_BUILDER_H
#define CLIENT_PACKET_BUILDER_H

typedef struct {
	int id;
	unsigned char count;
	unsigned char data[0x77];
} COMMAND_PACKET_DELTA;

void cm_BeginPacketFieldDelta(char* base, int entity_id);

#endif
