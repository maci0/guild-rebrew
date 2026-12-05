#ifndef CLIENT_PACKET_QUEUE_H
#define CLIENT_PACKET_QUEUE_H

/* Reconstructed queue interface; original header path is unproved. */
extern unsigned char cm_IncomingPacketData[1024];
extern int cm_ReassembledCommandLen;

char* cut_AllocCutscene(void* source);

struct pkt99;
int cm_ReassembleQueuedCommand(struct pkt99* request);
int cm_EnqueueClientPacket(struct pkt99* packet);

#endif
