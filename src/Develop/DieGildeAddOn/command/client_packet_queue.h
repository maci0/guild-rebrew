#ifndef CLIENT_PACKET_QUEUE_H
#define CLIENT_PACKET_QUEUE_H

/* Reconstructed queue interface; original header path is unproved. */
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

int cm_ReassembleQueuedCommand(CLIENT_QUEUED_PACKET* request);
int cm_EnqueueClientPacket(CLIENT_QUEUED_PACKET* packet);

#endif
