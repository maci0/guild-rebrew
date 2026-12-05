#ifndef CLIENT_PACKET_BUILDER_H
#define CLIENT_PACKET_BUILDER_H

typedef struct {
    int id;
    unsigned char count;
    unsigned char data[0x77];
} COMMAND_PACKET_DELTA;

extern COMMAND_PACKET_DELTA cm_AttributePacketData;
extern COMMAND_PACKET_DELTA cm_SecondaryPacketDelta;
extern unsigned int cm_AttributePacketBytes;
extern unsigned int cm_SecondaryPacketBytes;

/* ADDRESS: GOLDTL 0x00aed32c */
/* ADDRESS: GOLD 0x00a68d2c */
/* ADDRESS: GOLDDE 0x00a94eec */
extern char* cm_PacketDeltaBase;

void cm_BeginPacketFieldDelta(char* base, int entity_id);

#endif
