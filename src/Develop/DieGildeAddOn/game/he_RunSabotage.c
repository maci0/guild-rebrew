#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern unsigned char gm_ActiveTownIndex;
extern int d3_CurrentContextIndex;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern float flt_1_0;
extern float flt_32_0;


extern int lpGebaeudePROT;
extern char str_Sabotage[];
extern char str_NACHRICHTEN_HS_18[];
extern char str_NACHRICHTEN_HS_17[];
extern char ch_PickupAnimName[];
extern char str_Explosion[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/command/command.h"
int __cdecl cm_GetCommandResult(int);
ENTITY_TABLE_ENTRY*__cdecl gm_GetEntityTableEntry(void *);
void __cdecl he_AssignActionSlot(int, int, int, void *);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
BUILDING_RECORD*__cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl ch_StartMovement(int, int, int, int, int, char *);
ENTITY_SLOT*__cdecl gm_LookupEntityRecordById(int);
void __cdecl gm_AddTime(void *, int, int, int);
int __cdecl he_DetectNearbyPatrolAction(void *);
int __cdecl gm_TryRecordCrime(int, int, int, int, int);
int __cdecl gm_CompareGameTime(void *, int *);
float __cdecl gm_CalcSkillDuelScore(void *, void *, int);
float __cdecl gm_RandomFloat01(void);
int __cdecl gm_HasActiveSpecialObject(void *, int);
void __cdecl io_FormatTextBuffer(char *, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char *, int, int, int, int, int, char *);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
void __cdecl gm_ModifyHealth(int, int);
void __cdecl he_PostEntityMessage(int, int, char *, int, int, char *);
HE_ACTION_RECORD*__cdecl he_StartHandlungSearch(int, int, int);
void __cdecl he_FreeAction(void *);
void __cdecl d3_SelectSceneContext(int, int);
int __cdecl sb_PrepareVoice(int, char *);
void __cdecl d3snd_PlayObjectSound(int, int, int, int);
void *__cdecl d3_FindSceneObject(void *, int, int, char *);
void __cdecl d3_TransformPoint(char *, char *, float *);
void __cdecl cm_SendCopyEntityData(void *);
void __cdecl d3_CreateSmokeEmitter(int, float *, int, float, float, float, float, float, float, float *, int, int, int);
void __cdecl d3_SpawnRockDebrisEffect(int, float *, int, float, float, float, float, float, float, float, float, int);
void __cdecl d3_CreateExplosionEmitter(int, float *, int, float, float, float, float, int);
unsigned short __cdecl gm_RandomMod(unsigned short);
#include "Develop/DieGildeAddOn/game/entity_record.h"
#pragma pack(push, 1)
typedef struct {
	int field_00;
	int field_04;
	int field_08;
	unsigned short field_0c;
} MSGCOLOR;
#pragma pack(pop)

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x547550: addresses read from its body (D18) */
#define ADDR_7F4CA0 0x79cd40
#define ADDR_7F4CA4 0x79cd44
#define ADDR_85A0A4 0x802144
#else
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_7F4CA4 0x7f4ca4
#define ADDR_85A0A4 0x85a0a4
#endif
/* ADDRESS: GOLDTL 0x00561380 */
/* ADDRESS: GOLDDE 0x00547550 */
void __cdecl he_RunSabotage(void *action)
{
	unsigned char *p;
	char text[0x400];
	unsigned char msg[0xf8];
	float pos[8];

	p = action;
	if (((HE_ACTION_RECORD*) p)->f_c8.s32 != -1 && !cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_c8.s32))
		return;
	switch (((HE_ACTION_RECORD*) p)->f_70) {
	case 0:
		{
			unsigned char *hand;
			unsigned char *e;

			if (((HE_ACTION_RECORD*) p)->f_c8.s32 != -1 && !cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_c8.s32))
				return;
			hand = (unsigned char *)cm_GetCommandResult(((HE_ACTION_RECORD*) p)->f_c8.s32);
			if (hand != 0) {
				e = (unsigned char *)gm_GetEntityTableEntry((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house]);
				if (e != 0)
					*(int *)(e + 0x28) = *(int *)(e + 0x28) + ((HE_ACTION_RECORD*) p)->f_d0.s32;
				((HE_ACTION_RECORD*) p)->f_c4.s32 = *(int *)(hand + 4);
				he_AssignActionSlot(0, 0, *(unsigned short *)hand, p);
				cm_RequestTransferCurrencyNoKill(-1, *(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house] + 4), gm_ActiveTownIndex, ((HE_ACTION_RECORD*) p)->f_d0.s32);
				((HE_ACTION_RECORD*) p)->f_c8.s32 = -1;
				((HE_ACTION_RECORD*) p)->f_70 = ((HE_ACTION_RECORD*) p)->f_70 + 1;
				return;
			}
			((HE_ACTION_RECORD*) p)->f_c4.s32 = -1;
		}
	label_56148f:
		((HE_ACTION_RECORD*) p)->f_70 = -1;
		return;
	case 1:
		{
			unsigned char *r;

			r = (unsigned char *)gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) p)->f_ac.s32);
			if (r == 0) {
				((HE_ACTION_RECORD*) p)->f_70 = -1;
				return;
			}
			((HE_ACTION_RECORD*) p)->f_c8.s32 = ch_StartMovement(((HE_ACTION_RECORD*) p)->f_c4.s32, *(int *)(r + 1), -1, 0, 1, str_Sabotage);
			((HE_ACTION_RECORD*) p)->f_70 = ((HE_ACTION_RECORD*) p)->f_70 + 1;
			return;
		}
	case 2:
		{
			unsigned char *r;

			((HE_ACTION_RECORD*) p)->f_c8.s32 = -1;
			r = (unsigned char *)gm_LookupEntityRecordById(((HE_ACTION_RECORD*) p)->f_c4.s32);
			if (r == 0) {
				((HE_ACTION_RECORD*) p)->f_70 = -1;
				return;
			}
			if (*(int *)(*(int *)(r + 0x184) + 0x128) == 0)
				goto label_561b4d;
			*(MSGCOLOR *)(p + 0x52) = *(MSGCOLOR *)&gm_GameTime;
			gm_AddTime((p + 0x52), 0, 4, 0);
			((HE_ACTION_RECORD*) p)->f_70 = 2;
			return;
		}
	case 3:
		{
			unsigned char *r;
			unsigned char *q;

			r = (unsigned char *)gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) p)->f_ac.s32);
			if (r == 0 || *(unsigned short *)(r + 0x27) == 0xffff)
				goto label_56148f;
			*(void **)pos = r;
			pos[1] = 4000.0f;
			*(void **)(pos + 2) = p;
			pos[3] = 0.0f;
			if (he_DetectNearbyPatrolAction(pos) != 0) {
				q = (p + 0x52);
				((HE_ACTION_RECORD*) p)->f_c8.s32 = gm_TryRecordCrime(0x18, 1,
					*(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house] + 4),
					*(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[*(unsigned short*)(r + 0x27)] + 4),
					((HE_ACTION_RECORD*) p)->f_ac.s32);
				*(int *)(q + 0x7a) = *(int *)(*(unsigned char **)(pos + 3) + 4);
				*(int *)(q + 0x1e) = 7;
				*(MSGCOLOR *)q = *(MSGCOLOR *)&gm_GameTime;
				return;
			}
			cm_RequestPlayAnimation(((HE_ACTION_RECORD*) p)->f_c4.s32, ch_PickupAnimName, 1);
			ch_StartMovement(((HE_ACTION_RECORD*) p)->f_c4.s32, ((HE_ACTION_RECORD*) p)->f_10, -1, 0, 1, str_Sabotage);
			((HE_ACTION_RECORD*) p)->f_70 = ((HE_ACTION_RECORD*) p)->f_70 + 1;
			return;
		}
	case 7:
		{
			unsigned char *r;
			unsigned char *e;
			unsigned char *hand;
			unsigned char *query;

			if (((HE_ACTION_RECORD*) p)->f_c8.s32 != -1 && !cm_GetCommandStatus(((HE_ACTION_RECORD*) p)->f_c8.s32))
				return;
			r = (unsigned char *)gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) p)->f_ac.s32);
			e = (unsigned char *)he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) p)->f_cc.s32);
			if (r == 0 || e == 0 || *(int *)(e + 0xd4) != ((HE_ACTION_RECORD*) p)->serial || ((HE_ACTION_RECORD*) p)->f_c8.s32 == -1)
				goto label_56148f;
			query = (unsigned char *)gm_LookupEntityRecordById(((HE_ACTION_RECORD*) p)->f_cc.s32);
			hand = (unsigned char *)cm_GetCommandResult(((HE_ACTION_RECORD*) p)->f_c8.s32);
			if (hand != 0 && query != 0)
				cm_RequestLinkEvidence(*(int *)hand, *(int *)(query + 4));
			((HE_ACTION_RECORD*) p)->f_70 = 8;
			gm_AddTime((p + 0x52), 0, 10, 0);
			return;
		}
	case 8:
		{
			unsigned char *r;

			r = (unsigned char *)he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) p)->f_cc.s32);
			if (r == 0) {
				((HE_ACTION_RECORD*) p)->f_70 = -1;
				return;
			}
			if (*(int *)(r + 0xd4) == ((HE_ACTION_RECORD*) p)->serial) {
				gm_AddTime((p + 0x52), 0, 6, 0);
				return;
			}
			ch_StartMovement(((HE_ACTION_RECORD*) p)->f_c4.s32, ((HE_ACTION_RECORD*) p)->f_10, -1, 0, 1, str_Sabotage);
			*(MSGCOLOR *)(p + 0x52) = *(MSGCOLOR *)&gm_GameTime;
			gm_AddTime((p + 0x52), 0, 4, 0);
			((HE_ACTION_RECORD*) p)->f_70 = 6;
			return;
		}
	case 4:
		{
			unsigned char *q;
			float dist;
			ENTITY_SLOT* recB;
			ENTITY_SLOT* recA;
			unsigned char *r;
			unsigned char *v22;

			q = (p + 0x52);
			if (gm_CompareGameTime(q, &gm_GameTime) >= 0)
				return;
			p[0xc2] = 0;
			r = (unsigned char *)gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) p)->f_ac.s32);
			if (r == 0 || *(unsigned short *)(r + 0x27) == 0xffff)
				goto label_56148f;
			recA = (ENTITY_SLOT*) &((ENTITY_RECORD*)ADDR_7F4CA0)[*(unsigned short*)(r + 0x27)];
			recB = (ENTITY_SLOT*) &((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house];
			dist = gm_CalcSkillDuelScore(recB, recA, 2);
			if (!(gm_RandomFloat01() + dist >= 1.0f))
				goto label_561a7a;
			if (gm_HasActiveSpecialObject(recA, 0x2c0) == 0) {
			io_FormatTextBuffer(text, 0x1735, recA->entity_index.u16, r);
			he_MessageBoxQuickjump(recB->entity_id.s32, -1, text, 0, 0x5f0, *(int *)(r + 1), -1, 0, 0);
			if (*(unsigned short *)(r + 0x27) != 0xffff) {
				if (recA->entity_state.u8 != 6 && recA->entity_state.u8 != 7)
					cm_RequestCopyEntityData(recB->entity_id.s32, recA->entity_id.s32, -0x19, 1);
				else {
					io_FormatTextBuffer(text, 0x1736, r);
					he_MessageBoxQuickjump(recA->entity_id.s32, -1, text, 0, 0x5f0, *(int *)(r + 1), -1, 0, str_NACHRICHTEN_HS_18);
				}
				gm_TryRecordCrime(0x18, 1,
					*(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house] + 4),
					*(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[*(unsigned short*)(r + 0x27)] + 4),
					*(int *)(r + 1));
			}
			v22 = (unsigned char *)ADDR_7F4CA4;
			do {
				if ((*(v22 - 2) == 6 || *(v22 - 2) == 7)
					&& *(int *)v22 != recA->entity_id.s32
					&& *(int *)v22 != recB->entity_id.s32) {
					io_FormatTextBuffer(text, 0x1737, recA->entity_index.u16, r);
					he_MessageBoxQuickjump(*(int *)v22, -1, text, 0, 0x5f0, *(int *)(r + 1), -1, 0, 0);
				}
				v22 = v22 + 0x87 * 4;
			} while ((int)v22 < (int)ADDR_85A0A4);
			((HE_ACTION_RECORD*) p)->f_70 = ((HE_ACTION_RECORD*) p)->f_70 + 1;
			*(MSGCOLOR *)q = *(MSGCOLOR *)&gm_GameTime;
			gm_AddTime(q, 0, 10, 0);
			return;
			}
		label_561a7a:
			recA = (ENTITY_SLOT*) &((ENTITY_RECORD*)ADDR_7F4CA0)[*(unsigned short*)(r + 0x27)];
			recB = (ENTITY_SLOT*) &((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house];
			if (gm_HasActiveSpecialObject(recA, 0x2c0)) {
				gm_ModifyHealth(recB->entity_id.s32, -1);
				if (recB->entity_state.u8 == 6 || recB->entity_state.u8 == 7) {
					io_FormatTextBuffer(text, 0x1013, recA->entity_index.u16, r);
					he_PostEntityMessage(recB->entity_id.s32, -1, text, 0, 0x5fa, 0);
				}
				if (recA->entity_state.u8 == 6 || recA->entity_state.u8 == 7) {
					io_FormatTextBuffer(text, 0x1011, r);
					he_PostEntityMessage(recA->entity_id.s32, -1, text, 0, 0x5fb, str_NACHRICHTEN_HS_17);
				}
			label_561b4d:
				((HE_ACTION_RECORD*) p)->f_70 = ((HE_ACTION_RECORD*) p)->f_70 + 1;
				return;
			}
			io_FormatTextBuffer(text, 0x1738, *(unsigned short *)(r + 0x27), r);
			he_MessageBoxQuickjump(recB->entity_id.s32, -1, text, 0, 0x5f0, *(int *)(r + 1), -1, 0, 0);
			if (*(unsigned short *)(r + 0x27) != 0xffff) {
				io_FormatTextBuffer(text, 0x1739, r);
				he_MessageBoxQuickjump(recA->entity_id.s32, -1, text, 0, 0x5f0, *(int *)(r + 1), -1, 0, 0);
				gm_TryRecordCrime(0x18, 1,
					*(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house] + 4),
					*(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[*(unsigned short*)(r + 0x27)] + 4),
					*(int *)(r + 1));
				((HE_ACTION_RECORD*) p)->f_70 = -1;
				return;
			}
			((HE_ACTION_RECORD*) p)->f_70 = -1;
			return;
		}
	case 5:
		{
			int v10;
			float v24;

			if (p[0xc2] >= 1)
				goto label_56211d;

			{
			char names[3][64] = {"dummy_TUER", "dummy_FAHNE", "dummy_RAUCH_0"};
			unsigned char *r;
			unsigned char *model;
			unsigned char *query;
			unsigned char color[4];
			int n;

			v10 = d3_CurrentContextIndex;
			pos[0] = -243.0f;
			pos[1] = -90.0f;
			pos[2] = 190.0f;
			pos[3] = 0.0f;
			pos[4] = -50.0f;
			*(int *)(pos + 5) = 0;
			pos[6] = 38.0f;
			*(int *)(pos + 7) = 0;
			v24 = 1.0f;
			r = (unsigned char *)gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) p)->f_ac.s32);
			if (r == 0) {
				((HE_ACTION_RECORD*) p)->f_70 = -1;
				return;
			}
			if (p[0xc2] == 0 && d3_CurrentContextIndex == 0) {
				n = sb_PrepareVoice(0, str_Explosion);
				if (n != 0)
					d3snd_PlayObjectSound(n, *(int *)(r + 0x61), 0x6b, 0x463ea000);
				v24 = 3.0f;
			}
			d3_SelectSceneContext(0, 1);
			model = (unsigned char *)*(int *)(r + 0x61);
			if (model == 0)
				goto label_562049;
			if (p[0xc2] == 0) {
				query = (unsigned char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*r];
				msg[4] = 0x4f;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int *)((unsigned char*)&((ENTITY_RECORD*)ADDR_7F4CA0)[((HE_ACTION_RECORD*) p)->house] + 4);
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				((HE_MESSAGE_HEADER*) msg)->f_28 = gm_GameTime;
				((HE_MESSAGE_HEADER*) msg)->f_2c.s32 = gm_GameTimeHour;
				((HE_MESSAGE_HEADER*) msg)->f_30 = gm_GameTimeSliceDword;
				((HE_MESSAGE_HEADER*) msg)->f_34.u16 = gm_GameTimeTailWord;
				msg[0x36] = 2;
				*(int *)(msg + 0x58) = *(int *)(r + 1);
				msg[0xb0] = 0;
				*(int *)(msg + 0x5c) = (gm_RandomMod(0x10) & 0xffff) - query[0x247] * 3 + 0x14;
				cm_SendCopyEntityData(msg);
			} else {
				n = gm_RandomMod(3) & 0xffff;
				model = d3_FindSceneObject((void *)*(int *)(r + 0x61), 0x100, 0, &names[n][0]);
				if (model != 0)
					d3_TransformPoint((char *)model, (char *)model + 0x4c, pos);
				else
					model = d3_FindSceneObject((void *)*(int *)(r + 0x61), 0x100, 0, "dummy_TUER");
			}
			if (model == 0 || v10 != 0)
				goto label_562049;
			d3_TransformPoint((char *)model, (char *)model + 0x4c, pos);
			pos[0] = (float)(gm_RandomMod(0x40) & 0xffff) + pos[0] - 32.0f;
			pos[1] = (float)(gm_RandomMod(0x40) & 0xffff) + pos[1];
			pos[2] = (float)(gm_RandomMod(0x40) & 0xffff) + pos[2] - 32.0f;
			color[3] = 0x3f;
			color[2] = 0xc0;
			color[1] = 0xc0;
			color[0] = 0xc0;
			d3_CreateSmokeEmitter(v10, pos, 0x1e, 15.0f, 50.0f, 100.0f, 150.0f, 140.0f, 35.0f,
				pos + 4, 400, 6, *(int *)color);
			d3_SpawnRockDebrisEffect(v10, pos, 0x1e, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f, 7.0f, 8.0f,
				*(int *)color);
			d3_CreateExplosionEmitter(v10, pos, (v24 * 40.0f), v24 * 140.0f, v24 * 100.0f,
				20.0f, 60.0f, 0x50);
		label_562049:
			*(MSGCOLOR *)(p + 0x52) = *(MSGCOLOR *)&gm_GameTime;
			gm_AddTime((p + 0x52), 0, gm_RandomMod(2) & 0xffff, 0);
			p[0xc2] = p[0xc2] + 1;
			d3_SelectSceneContext(v10, 1);
			return;
			}
		}
	case 6:
		{
			unsigned char *r;

			r = (unsigned char *)gm_LookupEntityRecordById(((HE_ACTION_RECORD*) p)->f_c4.s32);
			if (r == 0) {
				((HE_ACTION_RECORD*) p)->f_70 = -1;
				return;
			}
			if (*(int *)(*(int *)(r + 0x184) + 0x128) != 0) {
				*(MSGCOLOR *)(p + 0x52) = *(MSGCOLOR *)&gm_GameTime;
				gm_AddTime((p + 0x52), 0, 4, 0);
				goto label_56211d;
			}
			((HE_ACTION_RECORD*) p)->f_70 = -1;
			return;
		}
	case -2:
	case -1:
		if (((HE_ACTION_RECORD*) p)->f_c4.s32 != -1)
			cm_RequestKillSpieler(((HE_ACTION_RECORD*) p)->f_c4.s32, 1);
		he_FreeAction(p);
		return;
	default:
		return;
	}
label_56211d:
	((HE_ACTION_RECORD*) p)->f_70 = 6;
	return;
}
unsigned char _dpad_6f2578[517488];
