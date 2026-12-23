typedef struct Small3i {
	int operation_code;
	int actor_entity_id;
	int meeting_entity_id;
} Small3i;
/* SIZE 0xc */

void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestJoinLeaveElection(Small3i* actor);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0048dff0 */
/* ADDRESS: GOLDDE 0x0049fb80 */
int ai_RunStammtisch(char* actor, char* request)
{
	Small3i msg;

	if (*(int*) (request + 8) == 0x6a6f696e) {
		msg.operation_code = *(int*) (request + 8);
		msg.actor_entity_id = *(int*) (actor + 4);
		msg.meeting_entity_id = *(int*) (request + 4);
		cm_SendLogAction("stammtisch join AI-Plr");
		cm_RequestJoinLeaveElection(&msg);
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		cm_SendTraceEnd("stammtisch join AI-Plr");
		return 0x35;
	}
	if (*(int*) (request + 8) == 0x6c656176) {
		msg.operation_code = *(int*) (request + 8);
		msg.actor_entity_id = *(int*) (actor + 4);
		msg.meeting_entity_id = *(int*) (request + 4);
		cm_SendLogAction("stammtisch leave AI-Plr");
		cm_RequestJoinLeaveElection(&msg);
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		cm_SendTraceEnd("stammtisch leave AI-Plr");
		return 0x35;
	}
	if (*(int*) (request + 8) == 0x6e6f6f70) {
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		return 0x35;
	}
	return 0;
}
