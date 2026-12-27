/* clang-format off */
#include <windows.h>
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include <stddef.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
/* clang-format on */

typedef struct VFS_DIR VFS_DIR;

/* One block of four effects, for assignment as a whole. */
typedef struct AM_EFFECTS {
	AM_EFFECT e[4];
} AM_EFFECTS;

typedef struct {
	unsigned char name;
	int x;
	int y;
	int rest[3];
} Position;

typedef int (*RateMethod)(float*, float*, int, unsigned char*, int, Position*, Position*);

typedef int (*PickMethod)(int, unsigned char*, int, Position*, Position*);

typedef struct {
	unsigned char kind;
	unsigned char padding[0x23];
	RateMethod rate;
	PickMethod pick;
	unsigned char reserved[0x64];
	unsigned int flags : 8;
} Method;

enum {
	METHOD_COUNT = 73
};

extern VFS_DIR* vfs_RootDir;
void* vfs_Tfopen(const char* name, const char* mode, VFS_DIR* root);
unsigned int vfs_fwrite(void* data, int size, int count, char* f);
unsigned int vfs_ReadData(char* buf, int size, int count, char* f);
void CloseVfsStream(char* f);
extern char* ai_FeudTargetEntity;
void cm_BeginSecondaryPacketDelta(void* entity);
void cm_BeginPacketFieldDelta(char* base, int entity_id);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
void cm_SendChangeDesire(void);
void cm_AppendDesireDelta(int, float);

char am_MethodIniPath[260];
int ai_ActiveMethodCount;
AI_METHOD_TABLES ai_method_Tables;

/* ADDRESS: GOLDTL 0x00494820 */
/* ADDRESS: GOLDDETL 0x004832e0 */
/* ADDRESS: GOLD 0x00494e60 */
/* ADDRESS: GOLDDE 0x00494e70 */
int am_InitMethods(void)
{
	AM_METHOD tmp;
	unsigned int nmeth;
	int sig;
	unsigned int count;
	char* f;
	char* in;
	int i;
	unsigned int n;

	count = 0x49;
	memset(ai_method_Tables.am_Methods, 0, sizeof(AM_METHOD) * 0x49);
	sig = 0x6144466e;
	if (am_MethodInitScriptBuffer != 0) {
		nmeth = 0x49;
		GetModuleFileNameA(*(HMODULE*) app_RuntimeRecords.main_AppInstance, am_MethodIniPath, 0x104);
		strrchr(am_MethodIniPath, '\\')[1] = 0;
		strcat(am_MethodIniPath, "ai_method_addon.ini");
		if (am_RegisterGameMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		if (ai_RegisterGraveyardMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		if (ai_RegisterDomizilMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		if (ai_RegisterSocialMethods(am_MethodInitScriptBuffer) == 0) {
			goto bad;
		}
		f = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "wb", vfs_RootDir);
		if (f == 0) {
			goto bad;
		}
		if (vfs_fwrite(&sig, 4, 1, f) <= 0) {
			CloseVfsStream(f);
			goto bad;
		}
		if (vfs_fwrite(&nmeth, 4, 1, f) <= 0) {
			CloseVfsStream(f);
			goto bad;
		}
		for (i = 0; i < 0x49; i++) {
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(ai_method_Tables.am_Methods[i].name, 0x20, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[0].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[0].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[1].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[1].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[2].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[2].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[3].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].effects[3].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[0].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[0].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[1].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[1].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[2].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[2].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[3].type, 1, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[i].other_effects[3].value, 4, 1, f) <= 0) {
				CloseVfsStream(f);
				goto bad;
			}
		}
		CloseVfsStream(f);
		return 1;
	}
	in = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "rb", vfs_RootDir);
	if (in == 0) {
		goto bad;
	}
	if (am_RegisterGameMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterGraveyardMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterDomizilMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterSocialMethods(am_MethodInitScriptBuffer) == 0) {
		CloseVfsStream(in);
		goto bad;
	}
	if (vfs_ReadData((char*) &sig, 4, 1, in) <= 0) {
		CloseVfsStream(in);
		goto bad;
	}
	if (sig != 0x6144466e) {
		goto bad;
	}
	if (vfs_ReadData((char*) &count, 4, 1, in) <= 0) {
		CloseVfsStream(in);
		goto bad;
	}
	for (n = 0; n < count; n++) {
		if (vfs_ReadData((char*) &tmp.type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData(tmp.name, 0x20, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[0].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[0].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[1].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[1].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[2].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[2].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[3].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.effects[3].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[0].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[0].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[1].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[1].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[2].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[2].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[3].type, 1, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		if (vfs_ReadData((char*) &tmp.other_effects[3].value, 4, 1, in) <= 0) {
			CloseVfsStream(in);
			goto bad;
		}
		memmove(tmp.saved_effects, tmp.effects, 0x20);
		if (tmp.type < 0x49) {
			ai_method_Tables.am_Methods[tmp.type].type = tmp.type;
			strcpy(ai_method_Tables.am_Methods[tmp.type].name, tmp.name);
			*(AM_EFFECTS*) ai_method_Tables.am_Methods[tmp.type].effects = *(AM_EFFECTS*) tmp.effects;
			*(AM_EFFECTS*) ai_method_Tables.am_Methods[tmp.type].other_effects = *(AM_EFFECTS*) tmp.other_effects;
			*(AM_EFFECTS*) ai_method_Tables.am_Methods[tmp.type].saved_effects = *(AM_EFFECTS*) tmp.saved_effects;
		}
	}
	CloseVfsStream(in);
	return 1;
bad:
	return 0;
}

/* ADDRESS: GOLDTL 0x00494ed0 */
/* ADDRESS: GOLDDETL 0x00483990 */
/* ADDRESS: GOLDDE 0x00495520 */
int am_RegisterMethod(AM_METHOD* d, char* ini)
{
	char key[64];
	char value[128];
	int i;
	int present;
	char* name;
	if (d->type > 0 && d->type < 0x49) {
		if (ini != 0) {
			name = d->name;
			for (i = 0; i < 4; i++) {
				sprintf(key, "ShortDesire%li", i + 1);
				if (GetPrivateProfileStringA(name, key, "", value, 128, am_MethodIniPath)) {
					d->effects[i].type = amt_GetDesireByName(value);
					sprintf(key, "ShortChange%li", i + 1);
					GetPrivateProfileStringA(name, key, "", value, 128, am_MethodIniPath);
					d->effects[i].value = atof(value);
				}
				else {
					d->effects[i].type = 0xff;
					d->effects[i].value = 0;
				}
				sprintf(key, "LongDesire%li", i + 1);
				if (GetPrivateProfileStringA(name, key, "", value, 128, am_MethodIniPath)) {
					d->other_effects[i].type = amt_GetDesireByName(value);
					sprintf(key, "LongChange%li", i + 1);
					GetPrivateProfileStringA(name, key, "", value, 128, am_MethodIniPath);
					d->other_effects[i].value = atof(value);
				}
				else {
					d->other_effects[i].type = 0xff;
					d->other_effects[i].value = 0;
				}
			}
			present = 0;
			for (i = 0; !present; i++) {
				if (i >= 4) {
					if (!present) {
						sprintf(value, "am_RegisterMethod(): Methode '%s' hat keinerlei Auswirkungen!!!", name);
					}
					break;
				}
				if ((d->effects[i].type != -1 && d->effects[i].value != 0) ||
					(d->other_effects[i].type != -1 && d->other_effects[i].value != 0)) {
					present = 1;
				}
			}
			memmove(d->saved_effects, d->effects, 32);
		}
		else {
			for (i = 0; i < 4; i++) {
				d->effects[i].type = 0xff;
				d->effects[i].value = 0;
				d->other_effects[i].type = 0xff;
				d->other_effects[i].value = 0;
				d->saved_effects[i].type = 0xff;
				d->saved_effects[i].value = 0;
			}
		}
		ai_method_Tables.am_Methods[d->type] = *d;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00495760 */
/* ADDRESS: GOLDTL 0x00495120 */
/* ADDRESS: GOLDDETL 0x00483be0 */
/* ADDRESS: GOLDDE 0x00495770 */
void ai_PushActiveMethod(int methodType)
{
	int i;

	i = ai_ActiveMethodCount;
	ai_method_Tables.ai_ActiveMethodStack[i] = methodType;
	ai_ActiveMethodCount = i + 1;
}

/* ADDRESS: GOLDTL 0x00495140 */
/* ADDRESS: GOLDDETL 0x00483c00 */
/* ADDRESS: GOLDDE 0x00495790 */
void ai_PopActiveMethod(void)
{
	ai_ActiveMethodCount--;
}

/* ADDRESS: GOLD 0x00495790 */
/* ADDRESS: GOLDTL 0x00495150 */
/* ADDRESS: GOLDDETL 0x00483c10 */
/* ADDRESS: GOLDDE 0x004957a0 */
int ai_IsMethodActive(int value)
{
	int i;
	int n;

	n = ai_ActiveMethodCount;
	for (i = 0; i < n; i++) {
		if (ai_method_Tables.ai_ActiveMethodStack[i] == value) {
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00483c40 */
/* ADDRESS: GOLDTL 0x00495180 */
/* ADDRESS: GOLDDE 0x004957d0 */
int ai_SelectEntityMethod(int entityId)
{
	Position secondPos;
	Position firstPos;
	Position firstOther;
	Position secondBest;
	Position firstBest;
	Position secondOther;
	float firstScore;
	float secondScore;
	float firstValue;
	float secondValue;
	int index;
	int secondKind;
	int firstKind;
	int firstResult;
	int secondResult;
	unsigned char* entity;
	Method* method;
	int result;

	entity = (unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + entityId * 0x21c;
	firstScore = -1.0e30f;
	secondScore = -1.0e30f;
	firstKind = 0;
	secondKind = 0;
	firstResult = 0;
	secondResult = 0;
	firstBest.name = 0;
	secondBest.name = 0;
	firstOther.name = 0;
	secondOther.name = 0;
	index = 0;
	method = (Method*) ai_method_Tables.am_Methods;

	do {
		if (method->kind == 0) {
			continue;
		}
		if (method->kind == ((ENTITY_RECORD*) entity)->saved_method) {
			continue;
		}
		if ((((const ENTITY_RECORD*) entity)->method_eligibility_mask & method->flags) == 0) {
			continue;
		}

		firstPos.name = 0;
		firstPos.x = 0;
		firstPos.y = 0;
		secondPos.name = 0;
		secondPos.x = 0;
		secondPos.y = 0;
		if (method->rate == 0) {
			continue;
		}
		result = method->rate(&firstValue, &secondValue, index, entity, 0, &firstPos, &secondPos);
		if (0 == result) {
			index += result;
			continue;
		}
		if (firstValue >= firstScore || secondValue >= secondScore) {
			if (method->pick == 0) {
				continue;
			}
			result = method->pick(0, entity, 0, &firstPos, &secondPos);
			if (result == 0) {
				continue;
			}
			if (firstValue >= firstScore) {
				firstBest = firstPos;
				firstScore = firstValue;
				firstKind = method->kind;
				firstOther = secondPos;
				firstResult = result;
			}
			if (secondValue >= secondScore) {
				secondScore = secondValue;
				secondKind = method->kind;
				secondBest = firstPos;
				secondResult = result;
				secondOther = secondPos;
			}
		}
	} while (++index,
			 (int) ((unsigned int) ++method + offsetof(Method, pick)) <
				 (int) ((unsigned int) ai_method_Tables.am_Methods + METHOD_COUNT * sizeof(AM_METHOD) +
						offsetof(AM_METHOD, start)));

	if (firstScore != 0.0f && firstScore >= secondScore) {
		((ENTITY_RECORD*) entity)->current_method = (unsigned char) firstKind;
		*(Position*) (entity + 0x134) = firstBest;
		((ENTITY_RECORD*) entity)->saved_method = (unsigned char) firstResult;
		*(Position*) (entity + 0x14c) = firstOther;
	}
	else {
		((ENTITY_RECORD*) entity)->current_method = (unsigned char) secondKind;
		*(Position*) (entity + 0x134) = secondBest;
		((ENTITY_RECORD*) entity)->saved_method = (unsigned char) secondResult;
		*(Position*) (entity + 0x14c) = secondOther;
	}
	return ((ENTITY_RECORD*) entity)->saved_method;
}

/* ADDRESS: GOLDDETL 0x00483ec0 */
/* ADDRESS: GOLDDE 0x00495a50 */
int ai_SelectBestMethod(int who, int idx, int arg, void* out1_p, void* out2_p)
{
	AM_METHOD_RESULT* out1;
	AM_METHOD_RESULT* out2;
	float best1;
	float best2;
	float s1;
	float s2;
	int i;
	int res2;
	int res1;
	AM_METHOD_RESULT p1;
	AM_METHOD_RESULT p2;
	AM_METHOD_RESULT primaryFirst;
	AM_METHOD_RESULT primarySecond;
	AM_METHOD_RESULT secondaryFirst;
	AM_METHOD_RESULT secondarySecond;
	ENTITY_RECORD* me;
	AM_METHOD* pl;
	int r;

	out1 = out1_p;
	out2 = out2_p;

	best1 = -1e30f;
	best2 = -1e30f;
	res1 = 0;
	res2 = 0;
	primaryFirst.type = 0;
	secondaryFirst.type = 0;
	me = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[idx]);
	primarySecond.type = 0;
	secondarySecond.type = 0;
	if (ai_IsMethodActive(who) != 0) {
		return 0;
	}
	if (me->method_eligibility_mask == 0) {
		me->method_eligibility_mask = 1;
	}
	for (i = 0; i < 73; i++) {
		pl = &ai_method_Tables.am_Methods[i];
		if (pl->type == am_METHOD_NONE || pl->type == me->saved_method || ai_IsMethodActive(pl->type) != 0) {
			continue;
		}
		ai_PushActiveMethod(ai_method_Tables.am_Methods[i].type);
		p1 = *out1;
		p2 = *out2;
		if (pl->score != 0) {
			((int (*)(float*, float*, int, ENTITY_RECORD*, int, AM_METHOD_RESULT*, AM_METHOD_RESULT*))
				 pl->score)(&s1, &s2, i, me, arg, &p1, &p2);
		}
		if (s1 >= best1 || s2 >= best2) {
			if (pl->start != 0) {
				r = ((int (*)(int, ENTITY_RECORD*, int, AM_METHOD_RESULT*, AM_METHOD_RESULT*))
						 pl->start)(who, me, arg, &p1, &p2);
				if (r != 0) {
					if (s1 >= best1) {
						best1 = s1;
						res1 = r;
						primaryFirst = p1;
						primarySecond = p2;
					}
					if (s2 >= best2) {
						best2 = s2;
						res2 = r;
						secondaryFirst = p1;
						secondarySecond = p2;
					}
				}
			}
		}
		ai_PopActiveMethod();
	}
	if (best1 != 0.0f && best1 >= best2) {
		*out1 = primaryFirst;
		*out2 = primarySecond;
		return res1;
	}
	*out1 = secondaryFirst;
	*out2 = secondarySecond;
	return res2;
}

/* ADDRESS: GOLDTL 0x00495690 */
/* ADDRESS: GOLDDETL 0x00484150 */
/* ADDRESS: GOLDDE 0x00495ce0 */
int ai_RunSelectedMethod(int entity_idx)
{
	ENTITY_RECORD* entity;
	void* run_method;
	int i;

	entity = &((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_idx];
	if (entity->saved_method) {
		run_method = ai_method_Tables.am_Methods[entity->saved_method].run;
		if (run_method &&
			((int (*)(void*, void*, void*)) run_method)(entity, (char*) entity + 0x134, (char*) entity + 0x14c)) {
			cm_BeginSecondaryPacketDelta(entity);
			for (i = 0; i < 4; i++) {
				if (ai_method_Tables.am_Methods[entity->current_method].effects[i].type < 0xe) {
					cm_AppendDesireDelta(
						ai_method_Tables.am_Methods[entity->current_method].effects[i].type,
						ai_method_Tables.am_Methods[entity->current_method].effects[i].value * -0.5f
					);
				}
			}
			for (i = 0; i < 4; i++) {
				if (ai_method_Tables.am_Methods[entity->saved_method].effects[i].type < 0xe) {
					cm_AppendDesireDelta(
						ai_method_Tables.am_Methods[entity->saved_method].saved_effects[i].type,
						ai_method_Tables.am_Methods[entity->saved_method].saved_effects[i].value * -0.5f
					);
				}
			}
			if (entity->current_method == entity->saved_method) {
				cm_AppendDesireDelta(0xd, 500.0f);
				if (ai_FeudTargetEntity && *(int*) (ai_FeudTargetEntity + 4) == entity->relationship_id) {
					*(unsigned char*) &entity_idx = 2;
					cm_BeginPacketFieldDelta((char*) entity, entity->entity_id);
					cm_AppendPacketFieldValue(1, 1, 0x215, &entity_idx);
					cm_RequestChangeAttribute();
				}
			}
			else {
				cm_AppendDesireDelta(0xd, 250.0f);
				if (ai_FeudTargetEntity && *(int*) (ai_FeudTargetEntity + 4) == entity->relationship_id) {
					*(unsigned char*) &entity_idx = 1;
					cm_BeginPacketFieldDelta((char*) entity, entity->entity_id);
					cm_AppendPacketFieldValue(1, 1, 0x215, &entity_idx);
					cm_RequestChangeAttribute();
				}
			}
			cm_SendChangeDesire();
			memmove(
				ai_method_Tables.am_Methods[entity->saved_method].saved_effects,
				ai_method_Tables.am_Methods[entity->saved_method].effects,
				0x20
			);
			return 1;
		}
	}
	if (ai_FeudTargetEntity && *(int*) (ai_FeudTargetEntity + 4) == entity->relationship_id) {
		*(unsigned char*) &entity_idx = 3;
		cm_BeginPacketFieldDelta((char*) entity, entity->entity_id);
		cm_AppendPacketFieldValue(1, 1, 0x215, &entity_idx);
		cm_RequestChangeAttribute();
	}
	return 0;
}
