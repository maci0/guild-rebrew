/*
 * Run one hotkey/command step for the current object (building or vehicle):
 * refresh the selected entity list, handle the "cut" action, then dispatch
 * the per-type handler and its associated window.
 */

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern char gm_EntityIdField[];
extern char gm_EntitySlotTable[];

typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	char f14;
	char pad15[0x347];
} rec35c;
/* SIZE 0x35c */

typedef void (*cmd_handler)(void*, int);

typedef struct {
	cmd_handler f0;
	cmd_handler f4;
	unsigned char f8;
	char pad9[0xb];
} cmd_entry;
/* SIZE 0x14 */

extern unsigned char gm_ClientModeFlags; /* 0x007747b0 */
extern int cut_EventLoopFlags;           /* 0x0068bfb8 */
extern int cut_TurnDurationTicks;        /* 0x0068bfbc */
extern int str_empty;                    /* 0x006b5c60 */
extern int cut_ActivePlayerEntity;       /* 0x00772f24 */
extern int cut_DuelTurnPhase;            /* 0x00772f28 */
extern int cut_DuelTurnCounter;          /* 0x00772f2c */
extern int cut_CurrentTick;              /* 0x00772f30 */
extern int cut_ClockDeadline;            /* 0x00772f34 */
extern int cut_ClockExpired;             /* 0x00772f38 */
extern int cut_SkipMode;                 /* 0x00772f3c */
#include "Develop/Units/vfs/txt_text_ids.h"

extern char cut_ParticipantSlots[]; /* 0x009b0e20 */
extern char he_EventCallbacks[];    /* 0x009b0840 */
/* The second and third callback and the flag of every event kind. */
#define cut_CmdEntryTable ((cmd_entry*) (he_EventCallbacks + 4))

extern char s_68d580[]; /* "cut_type:%i" */

int cut_GetRandSeed(void);
void cut_ResetEventSlots(unsigned char*);
int gm_LookupEntityRecordById(int);
int cm_RequestSysMessage(int, void*);
void cm_WaitNetworkSyncBanner(int);
int d2_ShowStatusBanner(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int cm_StageRawPacketPayload(int, rec35c*);
int cm_RequestSendCutInfo(int, int);
int cm_GetCommandStatus(int);
void cm_StepCommandQueue(void);
int cut_AreAllPlayersDone(unsigned char*);
int main_RunFrameLoop(int, int);
int cut_FindPrevActiveSlot(unsigned char*, int);
void cut_SetRandSeed(int);
int sprintf(char*, const char*, ...);

/* ADDRESS: GOLDTL 0x004e51d0 */
/* ADDRESS: GOLDDETL 0x004d1a20 */
/* ADDRESS: GOLD 0x004e3830 */
/* ADDRESS: GOLDDE 0x004e3830 */
void cut_RunTurnRound(unsigned char* cutscene, int id)
{
	struct {
		int head;
		char text[120];
	} msg;
	int saved;
	int i;
	unsigned char kind;
	int h;
	int ent;
	int found;
	int turn;
	int* ids;
	rec35c* rec;

	saved = cut_GetRandSeed();
	cut_ResetEventSlots(cutscene);
	if (gm_ClientModeFlags & 4) {
		if (*(int*) (cutscene + 0xc) == *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
			if (cut_SkipMode != 0) {
				goto wait_for_turn_sync;
			}
			memset(&msg, 0, sizeof(msg));
			msg.head = *(int*) cutscene;
			sprintf(msg.text, s_68d580, cutscene[8]);
			cm_RequestSysMessage(0x11, &msg);
		}
	wait_for_turn_sync:
		if (cut_SkipMode == 0) {
			cm_WaitNetworkSyncBanner((int) txt_TextEntries[7346]);
		}
	}
	d2_ShowStatusBanner((int) &str_empty);
	if (gm_ClientModeFlags & 8) {
		for (i = 0; i < (int) cutscene[0x30]; i++) {
			cut_DuelTurnPhase = i;
			if (*(int*) (cutscene + 0x34 + i * 4) == -1) {
				continue;
			}
			cut_ActivePlayerEntity = gm_LookupEntityRecordById(*(int*) (cutscene + 0x34 + i * 4));
			if (cut_ActivePlayerEntity == 0) {
				*(int*) (cutscene + 0x34 + i * 4) = -1;
				continue;
			}
			rec = &((rec35c*) cut_ParticipantSlots)[i];
			if (*(unsigned char*) (cut_ActivePlayerEntity + 2) == 6) {
				cut_ClockDeadline = cut_CurrentTick + cut_TurnDurationTicks;
				cut_ClockExpired = 0;
				cut_CmdEntryTable[cutscene[8]].f0(rec, id);
			}
			else if (cut_CmdEntryTable[cutscene[8]].f4 != 0) {
				cut_CmdEntryTable[cutscene[8]].f4(rec, id);
			}
			d2_SetForm(*(int*) (cutscene + 0x2c), 0);
			io_AppendText((char*) ((int) ((char*) rec + 0x14)));
			io_AppendText("$A");
		}
	}
	else if (gm_ClientModeFlags & 4) {
		cut_ActivePlayerEntity = (int) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
		kind = cut_CmdEntryTable[cutscene[8]].f8;
		if (kind == 1) {
			if (*(int*) (cutscene + 0xc) == *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
				i = 0;
				if (cutscene[0x30] > 0) {
					ids = (int*) (cutscene + 0x34);
					rec = (rec35c*) cut_ParticipantSlots;
					do {
						int* next;

						next = ids + 1;
						ent = gm_LookupEntityRecordById(*ids);
						if (ent != 0 && *(unsigned char*) (ent + 2) != 6 && *(unsigned char*) (ent + 2) != 7 &&
							rec->f8 == 0) {
							rec35c c1;

							c1 = *rec;
							cut_ActivePlayerEntity = ent;
							if (cut_CmdEntryTable[cutscene[8]].f4 != 0) {
								cut_CmdEntryTable[cutscene[8]].f4(&c1, id);
							}
							c1.f8 = 1;
							c1.f4 = 0;
							cm_StageRawPacketPayload(0x35c, &c1);
							h = cm_RequestSendCutInfo(*(int*) (ent + 4), *(int*) cutscene);
							while (cm_GetCommandStatus(h) == 0) {
								cm_StepCommandQueue();
							}
							d2_AppendPendingPlayerNames(cutscene);
							main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
						}
						i++;
						ids = next;
						rec++;
					} while (i < (int) cutscene[0x30]);
				}
			}
			cut_ActivePlayerEntity = (int) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
			for (i = 0; i < (int) cutscene[0x30]; i++) {
				if (((int*) (cutscene + 0x34))[i] == *(int*) (cut_ActivePlayerEntity + 4)) {
					rec35c c1;

					c1 = ((rec35c*) cut_ParticipantSlots)[i];
					cut_ClockDeadline = cut_TurnDurationTicks + cut_CurrentTick;
					cut_ClockExpired = 0;
					cut_CmdEntryTable[cutscene[8]].f0(&c1, id);
					c1.f8 = 1;
					c1.f4 = 0;
					cm_StageRawPacketPayload(0x35c, &c1);
					h = cm_RequestSendCutInfo(*(int*) (cut_ActivePlayerEntity + 4), *(int*) cutscene);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					break;
				}
			}
			while (cut_AreAllPlayersDone(cutscene) == 0) {
				d2_AppendPendingPlayerNames(cutscene);
				d2_ShowStatusBanner((int) txt_TextEntries[7347]);
				main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
			}
		}
		else if (kind == 0) {
			turn = -1;
			found = -1;
			for (i = 0; i < (int) cutscene[0x30]; i++) {
				if (((int*) (cutscene + 0x34))[i] ==
					*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
					turn = i;
					if (turn != -1) {
						found = cut_FindPrevActiveSlot(cutscene, turn);
					}
					break;
				}
			}
			while (cut_AreAllPlayersDone(cutscene) == 0) {
				d2_AppendPendingPlayerNames(cutscene);
				main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
				if (turn != -1 && (turn == 0 || ((rec35c*) cut_ParticipantSlots)[found].f8 == 1) &&
					((rec35c*) cut_ParticipantSlots)[turn].f8 == 0) {
					rec35c c1;

					c1 = ((rec35c*) cut_ParticipantSlots)[turn];
					cut_DuelTurnPhase = turn;
					cut_ActivePlayerEntity = gm_LookupEntityRecordById(*(int*) (cutscene + 0x34 + turn * 4));
					d2_AppendPendingPlayerNames(cutscene);
					cut_ClockDeadline = cut_TurnDurationTicks + cut_CurrentTick;
					cut_ClockExpired = 0;
					cut_CmdEntryTable[cutscene[8]].f0(&c1, id);
					c1.f8 = 1;
					c1.f4 = 0;
					cm_StageRawPacketPayload(0x35c, &c1);
					h = cm_RequestSendCutInfo(*(int*) (cut_ActivePlayerEntity + 4), *(int*) cutscene);
					while (cm_GetCommandStatus(h) == 0) {
						cm_StepCommandQueue();
					}
					d2_AppendPendingPlayerNames(cutscene);
					main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
				}
				if (*(int*) (cutscene + 0xc) ==
					*(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
					for (i = 0; i < (int) cutscene[0x30]; i++) {
						ent = gm_LookupEntityRecordById(((int*) (cutscene + 0x34))[i]);
						if (ent != 0 && *(unsigned char*) (ent + 2) != 6 && *(unsigned char*) (ent + 2) != 7 &&
							(i == 0 || ((rec35c*) cut_ParticipantSlots)[cut_FindPrevActiveSlot(cutscene, i)].f8 == 1) &&
							((rec35c*) cut_ParticipantSlots)[i].f8 == 0) {
							rec35c c2;

							c2 = ((rec35c*) cut_ParticipantSlots)[i];
							cut_DuelTurnPhase = i;
							cut_ActivePlayerEntity = ent;
							if (cut_CmdEntryTable[cutscene[8]].f4 != 0) {
								cut_CmdEntryTable[cutscene[8]].f4(&c2, id);
							}
							c2.f8 = 1;
							c2.f4 = 0;
							cm_StageRawPacketPayload(0x35c, &c2);
							h = cm_RequestSendCutInfo(*(int*) (ent + 4), *(int*) cutscene);
							while (cm_GetCommandStatus(h) == 0) {
								cm_StepCommandQueue();
							}
							break;
						}
					}
				}
			}
			d2_AppendPendingPlayerNames(cutscene);
			main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
		}
	}
	cut_DuelTurnCounter += 1;
	cut_SetRandSeed(saved);
}
