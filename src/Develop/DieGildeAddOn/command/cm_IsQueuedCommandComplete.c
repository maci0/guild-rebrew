#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern void main_RunGameLoop(int skipBuildingInit);

/* ADDRESS: GOLD 0x004c3850 */
/* ADDRESS: GOLDTL 0x004c41c0 */
/* ADDRESS: GOLDDETL 0x004b1bd0 */
/* ADDRESS: GOLDDE 0x004c3850 */
int cm_IsQueuedCommandComplete(CLIENT_QUEUED_PACKET* command)
{
	CLIENT_QUEUED_PACKET* candidate_fragment;
	CLIENT_QUEUED_PACKET* previous_fragment;
	int payload_length;
	int payload_offset;

	if (command->type == 7 || command->next_fragment_tick == 0) {
		return 1;
	}
	for (candidate_fragment = ((CLIENT_QUEUED_PACKET*) cm_CommandQueueHead); candidate_fragment != 0;
		 candidate_fragment = candidate_fragment->next) {
		if (candidate_fragment->sender_connection_slot == command->sender_connection_slot &&
			candidate_fragment->command_tick == command->next_fragment_tick) {
			break;
		}
	}
	if (candidate_fragment == 0) {
		return 0;
	}
	payload_length = *(unsigned short*) candidate_fragment->data;
	previous_fragment = candidate_fragment;
	for (payload_offset = 0x7e; payload_offset < payload_length; payload_offset += 0x80) {
		for (candidate_fragment = ((CLIENT_QUEUED_PACKET*) cm_CommandQueueHead); candidate_fragment != 0;
			 candidate_fragment = candidate_fragment->next) {
			if (candidate_fragment->sender_connection_slot == previous_fragment->sender_connection_slot &&
				candidate_fragment->command_tick == previous_fragment->next_fragment_tick) {
				break;
			}
		}
		if (candidate_fragment == 0) {
			return 0;
		}
		previous_fragment = candidate_fragment;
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
#define CM_EXEC_EXIT_HANDLER ((int) main_RunGameLoop)
#define CM_EXEC_DISPATCH_TABLE 0x60bd78
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4b2510: addresses read from its body (D18) */
#define CM_EXEC_EXIT_HANDLER ((int) main_RunGameLoop)
#define CM_EXEC_DISPATCH_TABLE 0x635030
#else
#define CM_EXEC_EXIT_HANDLER ((int) main_RunGameLoop)
#define CM_EXEC_DISPATCH_TABLE 0x68a9e0
#endif
/* ADDRESS: GOLD 0x004c4190 */
/* ADDRESS: GOLDTL 0x004c4b00 */
/* ADDRESS: GOLDDETL 0x004b2510 */
/* ADDRESS: GOLDDE 0x004c4190 */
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
