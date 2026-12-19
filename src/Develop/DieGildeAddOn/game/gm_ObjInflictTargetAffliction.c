#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern short g_770aec;
extern char g_770b80[];
extern short g_a68d2c;
extern float g_5eb94c;
char* d2_RunCityScrollMapDialog(int a, int* b, char* c, int d, int e);
void io_FormatTextBuffer(char* buf, int fmt, ...);
void cm_SendCopyEntityData(char* msg);
void cm_BeginPacketFieldDelta(char* src, int id);
int cm_AppendPacketFieldDelta(unsigned char a, unsigned char b, unsigned short c, char* d);
void cm_RequestChangeAttribute(void);
unsigned short* gm_StartFilteredEntitySearch(int a, ...);
int gm_HasActiveSpecialObject(char* slot, int mode);
double gm_RandomFloat01(void);
int he_PostEntityMessage(int a, int b, char* buf, unsigned char c, int d, char* e);
int gm_ApplyRandomDisease(char* entity, unsigned int* selectionOut, float* valueOut);

typedef struct {
	short w[7];
} T14;

typedef struct {
	int h;
	unsigned char type;
	char p5[3];
	int id;
	int target;
	char p10[0x18];
	int y28;
	int y2c;
	int y30;
	short s34;
	char x36;
	char p37[0x21];
	int i58;
	char p5c[0x12];
	short s6e;
	char p70[0x88];
} Msg;
/* ADDRESS: GOLDTL 0x005dc270 */
/* ADDRESS: GOLDDETL 0x005bd810 */
/* ADDRESS: GOLD 0x005cfd50 */
int gm_ObjInflictTargetAffliction(char* cmd, char* action)
{
	int dlg[0x14];
	char txt[0x100];
	char line[0x800];
	char* esi;
	char* slot;
	short h;
	int i;

	if ((unsigned char) cmd[2] == 6) {
		memset(dlg, 0, 0x50);
		memset(&dlg[7], 0xff, 0x20);
		io_FormatTextBuffer(txt, 0x9a);
		dlg[0] = 1;
		dlg[1] = -1;
		dlg[4] = 6;
		dlg[2] = 4;
		esi = d2_RunCityScrollMapDialog(1, dlg, txt, 0, 0);
		if (esi == 0 || *(short*) (esi + 0x27) == 0) {
			return 0;
		}
		{
			Msg msg;

			msg.id = *(int*) (cmd + 4);
			msg.y28 = g_770ae0;
			msg.y2c = g_770ae4;
			msg.y30 = g_770ae8;
			msg.type = 0x76;
			msg.target = -1;
			msg.s34 = g_770aec;
			msg.x36 = 0xa;
			msg.i58 = *(int*) (esi + 1);
			msg.s6e = 0x177;
			cm_SendCopyEntityData((char*) &msg);
		}
		cm_BeginPacketFieldDelta(*(char**) action, *(int*) ((char*) *(char**) action + 2));
		h = *(short*) action;
		cm_AppendPacketFieldDelta(4, 1, h - g_a68d2c + 0x25, esi + 1);
		cm_RequestChangeAttribute();
		gm_ApplyRandomDisease(g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c, 0, 0);
		if ((g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 6 ||
			(g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 7) {
			io_FormatTextBuffer(line, 0xff1);
			he_PostEntityMessage(*(int*) (g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c + 4), -1, line, 0, 0x5fb, 0);
		}
		return 1;
	}
	esi = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (action + 4));
	if (esi == 0 || *(short*) (esi + 0x27) == 0) {
		return 0;
	}
	{
		Msg msg;

		msg.id = *(int*) (cmd + 4);
		msg.y28 = g_770ae0;
		msg.y2c = g_770ae4;
		msg.y30 = g_770ae8;
		msg.type = 0x76;
		msg.target = -1;
		msg.s34 = g_770aec;
		msg.x36 = 0xa;
		msg.i58 = *(int*) (esi + 1);
		msg.s6e = 0x177;
		cm_SendCopyEntityData((char*) &msg);
	}
	cm_BeginPacketFieldDelta(*(char**) action, *(int*) ((char*) *(char**) action + 2));
	h = *(short*) action;
	cm_AppendPacketFieldDelta(4, 1, h - g_a68d2c + 0x25, esi + 1);
	cm_RequestChangeAttribute();
	if (gm_HasActiveSpecialObject(g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c, 0x2c4) == 0 ||
		g_5eb94c < (float) gm_RandomFloat01()) {
		gm_ApplyRandomDisease(g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c, 0, 0);
	}
	if ((g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 6 ||
		(g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c)[2] == 7) {
		io_FormatTextBuffer(line, 0xff1);
		he_PostEntityMessage(*(int*) (g_770b80 + *(unsigned short*) (esi + 0x27) * 0x21c + 4), -1, line, 0, 0x5fb, 0);
	}
	return 1;
}
