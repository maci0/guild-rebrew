#include "Develop/DieGildeAddOn/game/he_action.h"

#include <string.h>

/* Message object handed to cm_SendCopyEntityData. Field offsets and the 0xf8 extent
 * come from the reference stores and its `rep stosd` clear. */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct ACCIDENT_DEATH_MSG {
	int f0;           /* 0x00 */
	unsigned char f4; /* 0x04, 0x71 */
	char pad5[3];
	int f8; /* 0x08 */
	int fc; /* 0x0c, -1 */
	char pad10[0x18];
	int f28;            /* 0x28 */
	int f2c;            /* 0x2c */
	int f30;            /* 0x30 */
	unsigned short f34; /* 0x34 */
	unsigned char f36;  /* 0x36, 2 */
	char pad37[0x21];
	int f58; /* 0x58 */
	char pad5c[0x9c];
} ACCIDENT_DEATH_MSG;

extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int gm_EntityIdField[];
extern char s_6a5930[];
extern char s_6a594c[];
extern char s_6a5960[];
extern char s_6a5968[];
extern char s_6a597c[];

int evt_FindScriptById(int a);
void evt_RequestScriptExit(int a);
int cm_SendCopyEntityData(ACCIDENT_DEATH_MSG* msg);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
int ch_StartMovement(int a, int b, int c, int d, int e, char* text);
float gm_GetEntityMaxHealth(unsigned short* e);
void io_FormatTextBuffer(char* buf, int fmt, ...);
int he_MessageBoxQuickjump(int a, int b, char* text, int c, int d, int e, int f, int g, void* h);

/* ADDRESS: GOLDTL 0x00549580 */
/* ADDRESS: GOLDDETL 0x0052fac0 */
/* ADDRESS: GOLDDE 0x005414a0 */
void he_HandleAccidentOutcome(int action, char* subject, char* owner, char* home, float health, int silent)
{
	char* p;
	int home_building_id;
	int home_object_id;
	ACCIDENT_DEATH_MSG msg;
	char buf[0x800];
	int t;
	float f;

	p = subject;
	if (health <= 0.0f) {
		he_AssignActionSlot(0, 0, *(unsigned short*) p, 0);
		t = *(int*) (p + 0x184);
		if (t != 0) {
			t = *(int*) (t + 0x28);
			if (t != -1) {
				evt_RequestScriptExit(evt_FindScriptById(t));
			}
		}
		memset(&msg, 0, 0xf8);
		msg.f4 = 0x71;
		if (action) {
			msg.f8 = gm_EntityIdField[((HE_ACTION_RECORD*) action)->house * 0x87];
		}
		else {
			msg.f8 = *(int*) (owner + 4);
		}
		msg.f28 = gm_GameTime;
		msg.f2c = gm_GameTimeHour;
		msg.f30 = gm_GameTimeSliceDword;
		msg.fc = -1;
		msg.f34 = gm_GameTimeTailWord;
		msg.f36 = 2;
		msg.f58 = *(int*) (p + 4);
		cm_SendCopyEntityData(&msg);
		if (owner[2] != 6 && owner[2] != 7) {
			return;
		}
		if (silent) {
			return;
		}
		if (p[2] == 0x14) {
			io_FormatTextBuffer(buf, 0x414a, *(unsigned short*) p, home);
			he_MessageBoxQuickjump(
				*(int*) (owner + 4),
				*(int*) (home + 1),
				buf,
				0,
				0x60a,
				*(int*) (home + 1),
				-1,
				0,
				s_6a597c
			);
		}
		else {
			io_FormatTextBuffer(buf, 0x1bb0, *(unsigned short*) p, home);
			he_MessageBoxQuickjump(
				*(int*) (owner + 4),
				*(int*) (home + 1),
				buf,
				0,
				0x60a,
				*(int*) (home + 1),
				-1,
				0,
				s_6a5968
			);
		}
		return;
	}
	f = gm_GetEntityMaxHealth((unsigned short*) p) * 0.5f;
	if (health < f && he_GetEntityHomeTarget(p, &home_building_id, &home_object_id, 0) != 0 &&
		*(int*) (p + 0x184) != 0) {
		{
			{
				he_AssignActionSlot(0, 0, *(unsigned short*) p, 0);
				t = *(int*) (*(int*) (p + 0x184) + 0x28);
				if (t != -1) {
					evt_RequestScriptExit(evt_FindScriptById(t));
				}
				cm_RequestChangeBits(*(int*) (p + 4), 0x1c8, 4, 0x800, 0);
				if (home_object_id == -1) {
					ch_StartMovement(*(int*) (p + 4), home_building_id, home_object_id, 0, 1, s_6a5960);
				}
				else {
					ch_StartMovement(*(int*) (p + 4), home_building_id, home_object_id, 0, 0, s_6a5960);
				}
				if (owner[2] != 6 && owner[2] != 7) {
					return;
				}
				io_FormatTextBuffer(buf, 0x1baf, *(unsigned short*) p, home);
				he_MessageBoxQuickjump(
					*(int*) (owner + 4),
					*(int*) (home + 1),
					buf,
					0,
					0x60a,
					*(int*) (home + 1),
					-1,
					0,
					s_6a594c
				);
				return;
			}
		}
	}
	if (owner[2] != 6 && owner[2] != 7) {
		return;
	}
	if (p[2] == 0x14) {
		io_FormatTextBuffer(buf, 0x4149, *(unsigned short*) p, home);
		he_MessageBoxQuickjump(
			*(int*) (owner + 4),
			*(int*) (home + 1),
			buf,
			0,
			0x60a,
			*(int*) (home + 1),
			-1,
			0,
			s_6a5930
		);
	}
	else {
		io_FormatTextBuffer(buf, 0x1bae, *(unsigned short*) p, home);
		he_MessageBoxQuickjump(
			*(int*) (owner + 4),
			*(int*) (home + 1),
			buf,
			0,
			0x60a,
			*(int*) (home + 1),
			-1,
			0,
			s_6a594c
		);
	}
}
