#include <string.h>
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"

extern char* cm_CommandQueueHead;

/* ADDRESS: GOLD 0x00a68d40 */
/* ADDRESS: GOLDTL 0x00aed340 */
/* ADDRESS: GOLDDE 0x00a94f00 */
unsigned char cm_IncomingPacketData[1024];

/* ADDRESS: GOLD 0x00f81164 */
/* ADDRESS: GOLDTL 0x01005764 */
/* ADDRESS: GOLDDE 0x00fad324 */
int cm_ReassembledCommandLen;

/* ADDRESS: GOLD 0x004c38e0 */
/* ADDRESS: GOLDTL 0x004c4250 */
/* ADDRESS: GOLDDE 0x004b1c60 */
int cm_ReassembleQueuedCommand(CLIENT_QUEUED_PACKET* request)
{
    CLIENT_QUEUED_PACKET* part;
    CLIENT_QUEUED_PACKET* previous;
    int offset;

    if (!request->nextseq)
        return 0;
    part = (CLIENT_QUEUED_PACKET*)cm_CommandQueueHead;
    while (part) {
        if (part->flag == request->flag && part->cur == request->nextseq) {
            request->nextseq = 0;
            break;
        }
        part = part->next;
        if (!part)
            return 0;
    }
    if (!part)
        return 0;

    cm_ReassembledCommandLen = *(unsigned short*)part->data;
    memcpy(cm_IncomingPacketData, part->data + 2, 126);
    part->type = 0;
    offset = 126;
    previous = part;
    while (offset < cm_ReassembledCommandLen) {
        part = (CLIENT_QUEUED_PACKET*)cm_CommandQueueHead;
        if (!part)
            return 0;
        while (part->flag != previous->flag || part->cur != previous->nextseq) {
            part = part->next;
            if (!part)
                return 0;
        }
        previous->nextseq = 0;
        previous = part;
        memcpy(cm_IncomingPacketData + offset, part->data, 128);
        part->type = 0;
        offset += 128;
    }
    part->nextseq = 0;
    return cm_ReassembledCommandLen;
}
