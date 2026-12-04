#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_35.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern char s_67fb2c[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
char* __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);
unsigned short __cdecl gm_RandomMod(int n);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendCopyEntityData(char* msg);
void __cdecl cm_SendTraceEnd(char* s);
extern char s_67fb40[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
#include "Develop/DieGildeAddOn/game/spiel.h"
float __cdecl gm_RandomFloat01(void);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendCopyEntityData(char* msg);
void __cdecl cm_RequestModifyHealth(int id, int k);
void __cdecl cm_SendTraceEnd(char* s);
extern char s_67fb50[];

void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendCopyEntityData(char* msg);
void __cdecl cm_RequestModifyHealth(int id, int k);
void __cdecl cm_SendTraceEnd(char* s);

/* ADDRESS: GOLDTL 0x004aaa60 */
/* ADDRESS: GOLDDE 0x00498da0 */
int __cdecl aip_ExecPamphlet(char* actor, int a2, char* x)
{
	char msg[0xf8];
	ENTITY_SLOT* target;

	if (x[0] != 7) {
		return 0;
	}
	target = gm_LookupEntityRecordById(*(int*) (x + 4));
	if (!target) {
		return 0;
	}
	gm_StartFilteredEntitySearch(1, 5, 0xa);
	msg[4] = 0x35;
	msg[0x36] = 2;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_35*) msg)->f_58 = (*(int*)&gm_GameTime);
	((HE_MESSAGE_35*) msg)->f_5c = (*(int*)&gm_GameTimeHour);
	((HE_MESSAGE_35*) msg)->f_60 = gm_GameTimeSliceDword;
	((HE_MESSAGE_35*) msg)->f_64 = gm_GameTimeTailWord;
	msg[0x6d] = gm_RandomMod(0x1d);
	((HE_MESSAGE_35*) msg)->f_68 = target->entity_id.s32;
	cm_SendLogAction(s_67fb2c);
	cm_SendCopyEntityData(msg);
	cm_SendTraceEnd(s_67fb2c);
	return 1;
}

/* ADDRESS: GOLDTL 0x004aab30 */
/* ADDRESS: GOLDDE 0x00498e70 */
int __cdecl aip_ExecDrohen(char* actor, int a2, char* x)
{
	char msg[0xf8];
	float f;
	ENTITY_SLOT* target;

	if (x[0] != 7) {
		return 0;
	}
	target = gm_LookupEntityRecordById(*(int*) (x + 4));
	if (!target) {
		return 0;
	}
	cm_SendLogAction(s_67fb40);
	f = gm_CalcSkillDuelScore(actor, (char *) target, 4);
	if (gm_RandomFloat01() + f >= 1.0f) {
		msg[4] = 0x2e;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = target->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		msg[0x36] = 2;
		*(int*) (msg + 0x5c) = *(int*) (actor + 4);
		*(int*) (msg + 0x58) = target->entity_id.s32;
		cm_SendCopyEntityData(msg);
	}
	cm_RequestModifyHealth(*(int*) (actor + 4), -2);
	cm_SendTraceEnd(s_67fb40);
	return 1;
}

/* ADDRESS: GOLDTL 0x004aac00 */
/* ADDRESS: GOLDDE 0x00498f40 */
int __cdecl aip_ExecAnschwaerzen(char* actor, int a2, char* x)
{
	char msg[0xf8];

	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (x + 8);
	*(int*) (msg + 0x5c) = *(int*) (actor + 4);
	*(int*) (msg + 0x58) = *(int*) (x + 4);
	*(int*) (msg + 0x60) = *(int*) (x + 8);
	((HE_MESSAGE_HEADER*) msg)->f_28 = (*(int*)&gm_GameTime);
	msg[4] = 0x2f;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->f_34.s16 = gm_GameTimeTailWord;
	cm_SendLogAction(s_67fb50);
	cm_SendCopyEntityData(msg);
	cm_RequestModifyHealth(*(int*) (actor + 4), -3);
	cm_SendTraceEnd(s_67fb50);
	return 1;
}
