#include <string.h>

#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#ifndef REBREW_SERVERDE
#include "Develop/Units/net/net.h"
#endif

char* cm_CommandQueueFreeHead;
char* cm_CommandQueueHead;
int ahm_GetCommandPayloadSize(unsigned char* packet);

/* ADDRESS: GOLD 0x004c4080 */
/* ADDRESS: GOLDTL 0x004c49f0 */
/* ADDRESS: GOLDDE 0x004b2400 */
int cm_EnqueueCommand(char* src)
{
    CLIENT_QUEUED_PACKET* node;
    CLIENT_QUEUED_PACKET* tail;

    node = (CLIENT_QUEUED_PACKET*)cm_CommandQueueFreeHead;
    if (node == 0) {
        if (nt_ClientSocket != -1)
            nt_CloseClientConnection();
        return 1;
    }
    cm_CommandQueueFreeHead = (char*)((CLIENT_QUEUED_PACKET*)cm_CommandQueueFreeHead)->next;
    memcpy(node, src, sizeof(*node));
    node->crc = ahm_GetCommandPayloadSize((unsigned char*)node);
    tail = (CLIENT_QUEUED_PACKET*)cm_CommandQueueHead;
    if (tail != 0) {
        while (tail->next != 0)
            tail = tail->next;
        node->prev = tail;
        node->next = 0;
        tail->next = node;
    } else {
        node->prev = 0;
        node->next = 0;
        cm_CommandQueueHead = (char*)node;
    }
    return 0;
}
