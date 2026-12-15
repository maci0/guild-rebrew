typedef struct Small3i {
	int code;
	int a;
	int b;
} Small3i;
/* SIZE 0xc */

extern char str_stammtisch_join_AI_Plr[];
extern char str_stammtisch_leave_AI_Plr[];

void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestJoinLeaveElection(Small3i* actor);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDE 0x0048dff0 */
int ai_RunStammtisch(char* actor, char* request)
{
	Small3i msg;

	if (*(int*) (request + 8) == 0x6a6f696e) {
		msg.code = *(int*) (request + 8);
		msg.a = *(int*) (actor + 4);
		msg.b = *(int*) (request + 4);
		cm_SendLogAction(str_stammtisch_join_AI_Plr);
		cm_RequestJoinLeaveElection(&msg);
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		cm_SendTraceEnd(str_stammtisch_join_AI_Plr);
		return 0x35;
	}
	if (*(int*) (request + 8) == 0x6c656176) {
		msg.code = *(int*) (request + 8);
		msg.a = *(int*) (actor + 4);
		msg.b = *(int*) (request + 4);
		cm_SendLogAction(str_stammtisch_leave_AI_Plr);
		cm_RequestJoinLeaveElection(&msg);
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		cm_SendTraceEnd(str_stammtisch_leave_AI_Plr);
		return 0x35;
	}
	if (*(int*) (request + 8) == 0x6e6f6f70) {
		cm_RequestChangeBits(*(int*) (actor + 4), 0x1c8, 4, 0x2000000, 0);
		return 0x35;
	}
	return 0;
}
