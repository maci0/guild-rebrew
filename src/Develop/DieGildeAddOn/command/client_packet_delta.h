#ifndef CLIENT_PACKET_DELTA_H
#define CLIENT_PACKET_DELTA_H

/* Entity value accessors used by the client dialog helpers.
 * cm_RequestTransferCurrencyNoKill returns int. */
void cm_BeginPacketFieldDelta(char* base, int entity_id);
void cm_AppendPacketFieldDelta(int a, int b, int off, void* value);
void cm_AppendPacketFieldValue(int a, int b, int off, void* value);
void cm_RequestChangeAttribute(void);
void cm_RequestCopyEntityData(int a, int b, int value, int flag);
int cm_RequestTransferCurrencyNoKill(int a, int b, unsigned char kind, int amount);

#endif
