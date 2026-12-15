#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"

/* ADDRESS: GOLD 0x004c3850 */
/* ADDRESS: GOLDTL 0x004c41c0 */
/* ADDRESS: GOLDDE 0x004b1bd0 */
int cm_IsQueuedCommandComplete(CLIENT_QUEUED_PACKET* n)
{
	CLIENT_QUEUED_PACKET* p;
	CLIENT_QUEUED_PACKET* q;
	int len;
	int off;

	if (n->type == 7 || n->next_fragment_tick == 0) {
		return 1;
	}
	for (p = ((CLIENT_QUEUED_PACKET*) cm_CommandQueueHead); p != 0; p = p->next) {
		if (p->sender_connection_slot == n->sender_connection_slot && p->command_tick == n->next_fragment_tick) {
			break;
		}
	}
	if (p == 0) {
		return 0;
	}
	len = *(unsigned short*) p->data;
	q = p;
	for (off = 0x7e; off < len; off += 0x80) {
		for (p = ((CLIENT_QUEUED_PACKET*) cm_CommandQueueHead); p != 0; p = p->next) {
			if (p->sender_connection_slot == q->sender_connection_slot && p->command_tick == q->next_fragment_tick) {
				break;
			}
		}
		if (p == 0) {
			return 0;
		}
		q = p;
	}
	return 1;
}

/* Client-only; the German server compiles the functions above. */
#if !defined(REBREW_SERVERDE)
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/net.h"
#include "Develop/client_types.h"
extern int cm_LastRequCount;
#include "Develop/DieGildeAddOn/command/command_status_queue.h"

#include <stdio.h>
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
	char* node;
	char* prev;
	char* next;
	char* slot;
	CM_COMMAND_STATUS_SLOT* cell;
	char* p;
	int pass;
	int seq;
	int lastreq;
	char buf1[256];
	char buf2[256];
	char buf3[256];

	node = cm_CommandQueueHead;
	if (nt_ConnectionClosed) {
		while (node) {
			if (*(int*) (node + 4) != -1) {
				cell = &cm_CommandStatusQueue[*(int*) (node + 4) & 0x7fff];
				cell->status = 2;
				cell->f1 = 0;
				cell->result = 0;
			}
			cm_RecycleCommandQueueNode(node);
			node = cm_CommandQueueHead;
		}
		p = (char*) cm_CommandStatusQueue;
		do {
			*p = 2;
			p += 10;
		} while ((int) p < (int) &cm_ClientPacketQueueHead);
		if (!main_ExitGameLoopFlag) {
			main_ExitGameLoopFlag = 1;
			main_ExitToFrameHandler(CM_EXEC_EXIT_HANDLER);
			node = cm_CommandQueueHead;
		}
	}
	prev = 0;
	if (node) {
		do {
			slot = node + 0x95;
			next = *(char**) slot;
			pass = 1;
			if (!prev) {
				if (*node == 5) {
					prev = node;
				}
			}
			else if (*node == 6) {
				if (!cm_CheckCommandGroup(prev)) {
					pass = 0;
				}
				slot = prev + 0x95;
				next = *(char**) slot;
				node = prev;
				prev = 0;
			}
			if (prev) {
				pass = 0;
			}
			if (*node != 7 && cm_IsQueuedCommandComplete((CLIENT_QUEUED_PACKET*) node) && pass) {
				if (node == cm_CommandQueueHead) {
					cm_CommandQueueHead = next;
				}
				else {
					*(char**) (*(char**) (node + 0x91) + 0x95) = *(char**) slot;
					if (*(char**) slot) {
						*(char**) (*(char**) slot + 0x91) = *(char**) (node + 0x91);
					}
				}
				*(int*) (node + 0x91) = 0;
				*(char**) slot = cm_CommandQueueFreeHead;
				cm_CommandQueueFreeHead = node;
				cm_ReassembleQueuedCommand((struct pkt99*) node);
				if ((unsigned char) *node < 0x6a) {
					if (*(int*) (node + 4) == -1) {
						cell = 0;
					}
					else {
						lastreq = cm_LastRequCount;
						cell = &cm_CommandStatusQueue[*(int*) (node + 4) & 0x7fff];
						cell->status = 2;
						cell->f1 = 0;
						cell->result = 0;
						seq = *(int*) (node + 8);
						if (seq == lastreq + 1) {
							cm_LastRequCount = seq;
						}
						else if (seq == cm_LastSyncCount) {
							sprintf(
								buf1,
								"cm_ExecCommand(): Received a Command with Count == cm_LastSyncCount, cmd->Count is "
								"%li, LastRequCnt is %li",
								seq,
								lastreq
							);
						}
						else if (*node == 0x20 && node[0x10] == 0xe) {
							sprintf(
								buf2,
								"cm_ExecCommand(): Received Sync, cmd->Count is %li, LastRequCnt is %li",
								seq,
								lastreq
							);
						}
						else {
							sprintf(
								buf3,
								"cm_ExecCommand(): Lost a Command, cmd->Count is %li, cm_LastRequCount is %li",
								seq,
								lastreq
							);
							cm_LastRequCount = *(int*) (node + 8);
						}
					}
					(*(void (**)(char*, char*))((int) (unsigned char) *node * 4 + CM_EXEC_DISPATCH_TABLE))(
						node,
						(char*) cell
					);
				}
			}
			node = next;
		} while (node);
	}
	return 0;
}
#endif
