/*
 * Run one hotkey/command step for the current object (building or vehicle):
 * refresh the selected entity list, handle the "cut" action, then dispatch
 * the per-type handler and its associated window.
 */

#include <string.h>

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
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

typedef void (* cmd_handler)(void*, int);

typedef struct {
	cmd_handler f0;
	cmd_handler f4;
	unsigned char f8;
	char pad9[0xb];
} cmd_entry;
/* SIZE 0x14 */

extern unsigned char gm_ClientModeFlags;   /* 0x007747b0 */
extern int cut_EventLoopFlags;             /* 0x0068bfb8 */
extern int cut_TurnDurationTicks;             /* 0x0068bfbc */
extern int str_empty;             /* 0x006b5c60 */
extern int cut_ActivePlayerEntity;             /* 0x00772f24 */
extern int cut_DuelTurnPhase;             /* 0x00772f28 */
extern int cut_DuelTurnCounter;             /* 0x00772f2c */
extern int cut_CurrentTick;             /* 0x00772f30 */
extern int cut_ClockDeadline;             /* 0x00772f34 */
extern int cut_ClockExpired;             /* 0x00772f38 */
extern int cut_SkipMode;             /* 0x00772f3c */
extern int g_14ac5e8;            /* 0x014ac5e8 */
extern int g_14ac5ec;            /* 0x014ac5ec */

extern char cut_ParticipantSlots[];          /* 0x009b0e20 */
extern cmd_entry cut_CmdEntryTable[];     /* 0x009b0844 */

extern char s_68d580[]; /* "cut_type:%i" */
extern char s_68b300[]; /* 0x0068b300 */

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

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4d1a20: addresses read from its body (D18) */
#define ADDR_9B084C 0x9586cc
#else
#define ADDR_9B084C 0x9b084c
#endif
/* ADDRESS: GOLDTL 0x004e51d0 */
/* ADDRESS: GOLDDE 0x004d1a20 */
void cut_RunTurnRound(unsigned char* cutscene, int id)
{
	rec35c c1;
	rec35c c2;
	struct {
		int head;
		char text[120];
	} msg;
	int saved;
	int i;
	unsigned char kind;
	int h;
	int ent;
	int pos;
	int found;
	rec35c* rec;
	int* ids;
	int* p8;

	saved = cut_GetRandSeed();
	cut_ResetEventSlots(cutscene);
	if (gm_ClientModeFlags & 4) {
		if (*(int*) (cutscene + 0xc) == *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
			if (cut_SkipMode != 0) {
				goto label_4e526f;
			}
			memset(&msg, 0, sizeof(msg));
			msg.head = *(int*) cutscene;
			sprintf(msg.text, s_68d580, cutscene[8]);
			cm_RequestSysMessage(0x11, &msg);
		}
	label_4e526f:
		if (cut_SkipMode == 0) {
			cm_WaitNetworkSyncBanner(g_14ac5e8);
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
				(cut_CmdEntryTable)[cutscene[8]].f0(rec, id);
			}
			else if ((cut_CmdEntryTable)[cutscene[8]].f4 != 0) {
				(cut_CmdEntryTable)[cutscene[8]].f4(rec, id);
			}
			d2_SetForm(*(int*) (cutscene + 0x2c), 0);
			io_AppendText((char*) ((int) ((char*) rec + 0x14)));
			io_AppendText((char*) ((int) s_68b300));
		}
	}
	else if (gm_ClientModeFlags & 4) {
		cut_ActivePlayerEntity = (int) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
		kind = *(unsigned char*) ((unsigned int) cutscene[8] * 0x14 + ADDR_9B084C);
		if (kind == 1) {
			if (*(int*) (cutscene + 0xc) == *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
				ids = (int*) (cutscene + 0x34);
				rec = (rec35c*) cut_ParticipantSlots;
				for (i = 0; i < (int) cutscene[0x30]; i++, ids++, rec++) {
					ent = gm_LookupEntityRecordById(*ids);
					if (ent != 0 && *(unsigned char*) (ent + 2) != 6 && *(unsigned char*) (ent + 2) != 7 &&
						rec->f8 == 0) {
						c1 = *rec;
						cut_ActivePlayerEntity = ent;
						if ((cut_CmdEntryTable)[cutscene[8]].f4 != 0) {
							(cut_CmdEntryTable)[cutscene[8]].f4(&c1, id);
						}
						c1.f8 = 1;
						c1.fc = 0;
						cm_StageRawPacketPayload(0x35c, &c1);
						h = cm_RequestSendCutInfo(*(int*) (ent + 4), *(int*) cutscene);
						while (cm_GetCommandStatus(h) == 0) {
							cm_StepCommandQueue();
						}
						d2_AppendPendingPlayerNames(cutscene);
						main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
					}
				}
			}
			cut_ActivePlayerEntity = (int) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
			for (i = 0; i < (int) cutscene[0x30]; i++) {
				ent = *(int*) (cut_ActivePlayerEntity + 4);
				if (*(int*) (cutscene + 0x34 + i * 4) == ent) {
					c1 = ((rec35c*) cut_ParticipantSlots)[i];
					cut_ClockDeadline = cut_TurnDurationTicks + cut_CurrentTick;
					cut_ClockExpired = 0;
					(cut_CmdEntryTable)[cutscene[8]].f0(&c1, id);
					c1.f8 = 1;
					c1.fc = 0;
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
				d2_ShowStatusBanner(g_14ac5ec);
				main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
			}
		}
		else if (kind == 0) {
			msg.head = -1;
			found = -1;
			ids = (int*) (cutscene + 0x34);
			for (i = 0; i < (int) cutscene[0x30]; i++, ids++) {
				if (*ids == *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c)) {
					msg.head = i;
					if (msg.head != -1) {
						found = cut_FindPrevActiveSlot(cutscene, msg.head);
					}
					break;
				}
			}
			while (cut_AreAllPlayersDone(cutscene) == 0) {
				d2_AppendPendingPlayerNames(cutscene);
				main_RunFrameLoop(0, cut_EventLoopFlags | 0x8000);
				if (msg.head != -1 && (msg.head == 0 || ((rec35c*) cut_ParticipantSlots)[found].f8 == 1) &&
					((rec35c*) cut_ParticipantSlots)[msg.head].f8 == 0) {
					cut_DuelTurnPhase = msg.head;
					c1 = ((rec35c*) cut_ParticipantSlots)[msg.head];
					cut_ActivePlayerEntity = gm_LookupEntityRecordById(*(int*) (cutscene + 0x34 + msg.head * 4));
					d2_AppendPendingPlayerNames(cutscene);
					cut_ClockDeadline = cut_TurnDurationTicks + cut_CurrentTick;
					cut_ClockExpired = 0;
					(cut_CmdEntryTable)[cutscene[8]].f0(&c1, id);
					c1.f8 = 1;
					c1.fc = 0;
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
					rec = (rec35c*) cut_ParticipantSlots;
					p8 = (int*) ((char*) cut_ParticipantSlots + 8);
					ids = (int*) (cutscene + 0x34);
					for (i = 0; i < (int) cutscene[0x30]; i++, ids++, rec++, p8++) {
						ent = gm_LookupEntityRecordById(*ids);
						if (ent != 0 && *(unsigned char*) (ent + 2) != 6 && *(unsigned char*) (ent + 2) != 7 &&
							(p8 == (int*) ((char*) cut_ParticipantSlots + 8) ||
							 ((rec35c*) cut_ParticipantSlots)[cut_FindPrevActiveSlot(cutscene, i)].f8 == 1) &&
							*p8 == 0) {
							c2 = ((rec35c*) cut_ParticipantSlots)[i];
							cut_DuelTurnPhase = i;
							cut_ActivePlayerEntity = ent;
							if ((cut_CmdEntryTable)[cutscene[8]].f4 != 0) {
								(cut_CmdEntryTable)[cutscene[8]].f4(&c2, id);
							}
							c2.f8 = 1;
							c2.fc = 0;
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
