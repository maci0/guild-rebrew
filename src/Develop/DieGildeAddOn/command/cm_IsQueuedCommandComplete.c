#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"

/* Queue link offsets in cm_ExecCommand below: prev +0x91, next +0x95. */
/* ADDRESS: GOLD 0x004c3850 */
/* ADDRESS: GOLDTL 0x004c41c0 */
/* ADDRESS: GOLDDE 0x004b1bd0 */
int cm_IsQueuedCommandComplete(CLIENT_QUEUED_PACKET* n)
{
	CLIENT_QUEUED_PACKET* p;
	CLIENT_QUEUED_PACKET* q;
	int len;
	int off;

	if (n->type == 7 || n->nextseq == 0)
		return 1;
	for (p = ((CLIENT_QUEUED_PACKET*)cm_CommandQueueHead); p != 0; p = p->next) {
		if (p->flag == n->flag && p->cur == n->nextseq)
			break;
	}
	if (p == 0)
		return 0;
	len = *(unsigned short*)p->data;
	q = p;
	for (off = 0x7e; off < len; off += 0x80) {
		for (p = ((CLIENT_QUEUED_PACKET*)cm_CommandQueueHead); p != 0; p = p->next) {
			if (p->flag == q->flag && p->cur == q->nextseq)
				break;
		}
		if (p == 0)
			return 0;
		q = p;
	}
	return 1;
}

/* Client-only; the German server compiles the functions above. */
#if !defined(REBREW_SERVERDE)
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/net/net.h"
extern int cm_LastRequCount;
#include "Develop/DieGildeAddOn/command/command_status_queue.h"

int sprintf(char*, const char*, ...);
void main_ExitToFrameHandler(int);

#if defined(REBREW_GOLD)
#define CM_EXEC_EXIT_HANDLER 0x53bd80
#define CM_EXEC_DISPATCH_TABLE 0x60bd78
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4b2510: addresses read from its body (D18) */
#define CM_EXEC_EXIT_HANDLER 0x52a150
#define CM_EXEC_DISPATCH_TABLE 0x635030
#else
#define CM_EXEC_EXIT_HANDLER 0x5438c0
#define CM_EXEC_DISPATCH_TABLE 0x68a9e0
#endif
/* ADDRESS: GOLD 0x004c4190 */
/* ADDRESS: GOLDTL 0x004c4b00 */
/* ADDRESS: GOLDDE 0x004b2510 */
int cm_ExecCommand(void)
{
	CLIENT_QUEUED_PACKET* node;
	CLIENT_QUEUED_PACKET* prev;
	CLIENT_QUEUED_PACKET* next;
	COMMAND_STATUS_SLOT* cell;
	char* p;
	int pass;
	int seq;
	int lastreq;
	char buf1[256];
	char buf2[256];
	char buf3[256];

	node = (CLIENT_QUEUED_PACKET*) cm_CommandQueueHead;
	if (nt_ConnectionClosed) {
		while (node) {
			if (node->cur != -1) {
				cell = &cm_CommandStatusQueue[node->cur & 0x7fff];
				cell->f0 = 2;
				cell->f1 = 0;
				cell->f6 = 0;
			}
			cm_RecycleCommandQueueNode((char*) node);
			node = (CLIENT_QUEUED_PACKET*) cm_CommandQueueHead;
		}
		p = (char*) cm_CommandStatusQueue;
		do {
			*p = 2;
			p += 10;
		} while ((int) p < (int) &cm_CommandQueueCount);
		if (!main_ExitGameLoopFlag) {
			main_ExitGameLoopFlag = 1;
			main_ExitToFrameHandler(CM_EXEC_EXIT_HANDLER);
			node = (CLIENT_QUEUED_PACKET*) cm_CommandQueueHead;
		}
	}
	prev = 0;
	if (node) {
		do {
			next = ((CLIENT_QUEUED_PACKET*) node)->next;
			pass = 1;
			if (!prev) {
				if (node->type == 5)
					prev = node;
			} else if (node->type == 6) {
				if (!cm_CheckCommandGroup((char*) prev))
					pass = 0;
				next = prev->next;
				node = prev;
				prev = 0;
			}
			if (prev)
				pass = 0;
			if (node->type != 7 && cm_IsQueuedCommandComplete(node) && pass) {
				if ((char*) node == cm_CommandQueueHead) {
					cm_CommandQueueHead = (char*) next;
				} else {
					node->prev->next = next;
					if (next)
						next->prev = node->prev;
				}
				node->prev = 0;
				node->next = (CLIENT_QUEUED_PACKET*) cm_CommandQueueFreeHead;
				cm_CommandQueueFreeHead = (char*) node;
				cm_ReassembleQueuedCommand(node);
				if (node->type < 0x6a) {
					if (node->cur == -1) {
						cell = 0;
					} else {
						lastreq = cm_LastRequCount;
						cell = &cm_CommandStatusQueue[node->cur & 0x7fff];
						cell->f0 = 2;
						cell->f1 = 0;
						cell->f6 = 0;
						seq = node->nextseq;
						if (seq == lastreq + 1) {
							cm_LastRequCount = seq;
						} else if (seq == cm_LastSyncCount) {
							sprintf(buf1,
								"cm_ExecCommand(): Received a Command with Count == cm_LastSyncCount, cmd->Count is %li, LastRequCnt is %li",
								seq, lastreq);
						} else if (node->type == 0x20 && node->data[0] == 0xe) {
							sprintf(buf2,
								"cm_ExecCommand(): Received Sync, cmd->Count is %li, LastRequCnt is %li",
								seq, lastreq);
						} else {
							sprintf(buf3,
								"cm_ExecCommand(): Lost a Command, cmd->Count is %li, cm_LastRequCount is %li",
								seq, lastreq);
							cm_LastRequCount = node->nextseq;
						}
					}
					(*(void (**) (char*, char*)) ((int) node->type * 4 + CM_EXEC_DISPATCH_TABLE))((char*) node, (char*) cell);
				}
			}
			node = next;
		} while (node);
	}
	return 0;
}
#endif
