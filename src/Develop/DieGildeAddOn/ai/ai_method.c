/* clang-format off */
#include <windows.h>
#include "Units/vfs/vfs.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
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

/* A block of four effects copied as a single record. */
typedef struct AM_EFFECTS {
	AM_EFFECT e[4];
} AM_EFFECTS;

typedef struct {
	unsigned char type;
	int x;
	int y;
	int reserved_0c[3];
} AM_METHOD_POSITION;

typedef int (*AM_RATE_METHOD)(float*, float*, int, unsigned char*, int, AM_METHOD_POSITION*, AM_METHOD_POSITION*);

typedef int (*AM_PICK_METHOD)(int, unsigned char*, int, AM_METHOD_POSITION*, AM_METHOD_POSITION*);

/* The selector reads only the low byte of the native flags word. */
typedef struct {
	unsigned char kind;
	unsigned char reserved_01[0x23];
	AM_RATE_METHOD rate;
	AM_PICK_METHOD pick;
	unsigned char reserved_2c[0x64];
	unsigned int flags : 8;
} AM_METHOD_SELECTION_VIEW;

enum {
	METHOD_COUNT = 73
};

unsigned int vfs_fread(char* buf, int size, int count, char* f);
extern char* ai_FeudTargetEntity;
void cm_BeginSecondaryPacketDelta(void* entity);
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
int am_Open(void)
{
	AM_METHOD loaded_method;
	unsigned int written_count;
	int file_signature;
	unsigned int loaded_count;
	char* output_file;
	char* input_file;
	int method_index;
	unsigned int record_index;

	loaded_count = METHOD_COUNT;
	memset(ai_method_Tables.am_Methods, 0, sizeof(AM_METHOD) * METHOD_COUNT);
	file_signature = 0x6144466e;
	if (am_MethodInitScriptBuffer != 0) {
		written_count = METHOD_COUNT;
		GetModuleFileNameA(*(HMODULE*) app_RuntimeRecords.main_AppInstance, am_MethodIniPath, 0x104);
		strrchr(am_MethodIniPath, '\\')[1] = 0;
		strcat(am_MethodIniPath, "ai_method_addon.ini");
		if (am_Open1(am_MethodInitScriptBuffer) == 0) {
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
		output_file = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "wb", vfs_RootDir);
		if (output_file == 0) {
			goto bad;
		}
		if (vfs_fwrite(&file_signature, 4, 1, output_file) <= 0) {
			vfs_fclose(output_file);
			goto bad;
		}
		if (vfs_fwrite(&written_count, 4, 1, output_file) <= 0) {
			vfs_fclose(output_file);
			goto bad;
		}
		for (method_index = 0; method_index < METHOD_COUNT; method_index++) {
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(ai_method_Tables.am_Methods[method_index].name, 0x20, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[0].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[0].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[1].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[1].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[2].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[2].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[3].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].effects[3].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[0].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[0].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[1].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[1].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[2].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[2].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[3].type, 1, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
			if (vfs_fwrite(&ai_method_Tables.am_Methods[method_index].other_effects[3].value, 4, 1, output_file) <= 0) {
				vfs_fclose(output_file);
				goto bad;
			}
		}
		vfs_fclose(output_file);
		return 1;
	}
	input_file = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "rb", vfs_RootDir);
	if (input_file == 0) {
		goto bad;
	}
	if (am_Open1(am_MethodInitScriptBuffer) == 0 || ai_RegisterGraveyardMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterDomizilMethods(am_MethodInitScriptBuffer) == 0 ||
		ai_RegisterSocialMethods(am_MethodInitScriptBuffer) == 0) {
		vfs_fclose(input_file);
		goto bad;
	}
	if (vfs_fread((char*) &file_signature, 4, 1, input_file) <= 0) {
		vfs_fclose(input_file);
		goto bad;
	}
	if (file_signature != 0x6144466e) {
		goto bad;
	}
	if (vfs_fread((char*) &loaded_count, 4, 1, input_file) <= 0) {
		vfs_fclose(input_file);
		goto bad;
	}
	for (record_index = 0; record_index < loaded_count; record_index++) {
		if (vfs_fread((char*) &loaded_method.type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread(loaded_method.name, 0x20, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[0].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[0].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[1].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[1].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[2].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[2].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[3].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.effects[3].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[0].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[0].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[1].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[1].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[2].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[2].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[3].type, 1, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		if (vfs_fread((char*) &loaded_method.other_effects[3].value, 4, 1, input_file) <= 0) {
			vfs_fclose(input_file);
			goto bad;
		}
		memmove(loaded_method.saved_effects, loaded_method.effects, sizeof(loaded_method.saved_effects));
		if (loaded_method.type < METHOD_COUNT) {
			ai_method_Tables.am_Methods[loaded_method.type].type = loaded_method.type;
			strcpy(ai_method_Tables.am_Methods[loaded_method.type].name, loaded_method.name);
			*(AM_EFFECTS*) ai_method_Tables.am_Methods[loaded_method.type].effects =
				*(AM_EFFECTS*) loaded_method.effects;
			*(AM_EFFECTS*) ai_method_Tables.am_Methods[loaded_method.type].other_effects =
				*(AM_EFFECTS*) loaded_method.other_effects;
			*(AM_EFFECTS*) ai_method_Tables.am_Methods[loaded_method.type].saved_effects =
				*(AM_EFFECTS*) loaded_method.saved_effects;
		}
	}
	vfs_fclose(input_file);
	return 1;
bad:
	return 0;
}

/* ADDRESS: GOLDTL 0x00494ed0 */
/* ADDRESS: GOLDDETL 0x00483990 */
/* ADDRESS: GOLDDE 0x00495520 */
int am_RegisterMethod(AM_METHOD* method, char* read_profile)
{
	char key[64];
	char value[128];
	int effect_index;
	int has_effect;
	char* profile_section;
	if (method->type > 0 && method->type < METHOD_COUNT) {
		if (read_profile != 0) {
			profile_section = method->name;
			for (effect_index = 0; effect_index < 4; effect_index++) {
				sprintf(key, "ShortDesire%li", effect_index + 1);
				if (GetPrivateProfileStringA(profile_section, key, "", value, 128, am_MethodIniPath)) {
					method->effects[effect_index].type = amt_GetDesireByName(value);
					sprintf(key, "ShortChange%li", effect_index + 1);
					GetPrivateProfileStringA(profile_section, key, "", value, 128, am_MethodIniPath);
					method->effects[effect_index].value = atof(value);
				}
				else {
					method->effects[effect_index].type = 0xff;
					method->effects[effect_index].value = 0;
				}
				sprintf(key, "LongDesire%li", effect_index + 1);
				if (GetPrivateProfileStringA(profile_section, key, "", value, 128, am_MethodIniPath)) {
					method->other_effects[effect_index].type = amt_GetDesireByName(value);
					sprintf(key, "LongChange%li", effect_index + 1);
					GetPrivateProfileStringA(profile_section, key, "", value, 128, am_MethodIniPath);
					method->other_effects[effect_index].value = atof(value);
				}
				else {
					method->other_effects[effect_index].type = 0xff;
					method->other_effects[effect_index].value = 0;
				}
			}
			has_effect = 0;
			for (effect_index = 0; !has_effect; effect_index++) {
				if (effect_index >= 4) {
					if (!has_effect) {
						sprintf(
							value,
							"am_RegisterMethod(): Methode '%s' hat keinerlei Auswirkungen!!!",
							profile_section
						);
					}
					break;
				}
				if ((method->effects[effect_index].type != -1 && method->effects[effect_index].value != 0) ||
					(method->other_effects[effect_index].type != -1 &&
					 method->other_effects[effect_index].value != 0)) {
					has_effect = 1;
				}
			}
			memmove(method->saved_effects, method->effects, sizeof(method->saved_effects));
		}
		else {
			for (effect_index = 0; effect_index < 4; effect_index++) {
				method->effects[effect_index].type = 0xff;
				method->effects[effect_index].value = 0;
				method->other_effects[effect_index].type = 0xff;
				method->other_effects[effect_index].value = 0;
				method->saved_effects[effect_index].type = 0xff;
				method->saved_effects[effect_index].value = 0;
			}
		}
		ai_method_Tables.am_Methods[method->type] = *method;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00495760 */
/* ADDRESS: GOLDTL 0x00495120 */
/* ADDRESS: GOLDDETL 0x00483be0 */
/* ADDRESS: GOLDDE 0x00495770 */
void ai_PushActiveMethod(int methodType)
{
	int stack_index;

	stack_index = ai_ActiveMethodCount;
	ai_method_Tables.ai_ActiveMethodStack[stack_index] = methodType;
	ai_ActiveMethodCount = stack_index + 1;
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
int ai_IsMethodActive(int method_type)
{
	int stack_index;
	int active_count;

	active_count = ai_ActiveMethodCount;
	for (stack_index = 0; stack_index < active_count; stack_index++) {
		if (ai_method_Tables.ai_ActiveMethodStack[stack_index] == method_type) {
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
	AM_METHOD_POSITION secondPos;
	AM_METHOD_POSITION firstPos;
	AM_METHOD_POSITION firstOther;
	AM_METHOD_POSITION secondBest;
	AM_METHOD_POSITION firstBest;
	AM_METHOD_POSITION secondOther;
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
	AM_METHOD_SELECTION_VIEW* method;
	int result;

	entity = (unsigned char*) &((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[entityId];
	firstScore = -1.0e30f;
	secondScore = -1.0e30f;
	firstKind = 0;
	secondKind = 0;
	firstResult = 0;
	secondResult = 0;
	firstBest.type = 0;
	secondBest.type = 0;
	firstOther.type = 0;
	secondOther.type = 0;
	index = 0;
	method = (AM_METHOD_SELECTION_VIEW*) ai_method_Tables.am_Methods;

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

		firstPos.type = 0;
		firstPos.x = 0;
		firstPos.y = 0;
		secondPos.type = 0;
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
			 (int) ((unsigned int) ++method + offsetof(AM_METHOD_SELECTION_VIEW, pick)) <
				 (int) ((unsigned int) ai_method_Tables.am_Methods + METHOD_COUNT * sizeof(AM_METHOD) +
						offsetof(AM_METHOD, start)));

	if (firstScore != 0.0f && firstScore >= secondScore) {
		((ENTITY_RECORD*) entity)->current_method = (unsigned char) firstKind;
		*(AM_METHOD_POSITION*) (entity + 0x134) = firstBest;
		((ENTITY_RECORD*) entity)->saved_method = (unsigned char) firstResult;
		*(AM_METHOD_POSITION*) (entity + 0x14c) = firstOther;
	}
	else {
		((ENTITY_RECORD*) entity)->current_method = (unsigned char) secondKind;
		*(AM_METHOD_POSITION*) (entity + 0x134) = secondBest;
		((ENTITY_RECORD*) entity)->saved_method = (unsigned char) secondResult;
		*(AM_METHOD_POSITION*) (entity + 0x14c) = secondOther;
	}
	return ((ENTITY_RECORD*) entity)->saved_method;
}

/* ADDRESS: GOLDDETL 0x00483ec0 */
/* ADDRESS: GOLDDE 0x00495a50 */
int ai_SelectBestMethod(int requesting_method, int entity_index, int callback_arg, void* out1_p, void* out2_p)
{
	AM_METHOD_RESULT* out1;
	AM_METHOD_RESULT* out2;
	float best_primary_score;
	float best_secondary_score;
	float primary_score;
	float secondary_score;
	int method_index;
	int secondary_result;
	int primary_result;
	AM_METHOD_RESULT first_candidate;
	AM_METHOD_RESULT second_candidate;
	AM_METHOD_RESULT primaryFirst;
	AM_METHOD_RESULT primarySecond;
	AM_METHOD_RESULT secondaryFirst;
	AM_METHOD_RESULT secondarySecond;
	ENTITY_RECORD* entity;
	AM_METHOD* method;
	int start_result;

	out1 = out1_p;
	out2 = out2_p;

	best_primary_score = -1e30f;
	best_secondary_score = -1e30f;
	primary_result = 0;
	secondary_result = 0;
	primaryFirst.type = 0;
	secondaryFirst.type = 0;
	entity = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[entity_index]);
	primarySecond.type = 0;
	secondarySecond.type = 0;
	if (ai_IsMethodActive(requesting_method) != 0) {
		return 0;
	}
	if (entity->method_eligibility_mask == 0) {
		entity->method_eligibility_mask = 1;
	}
	for (method_index = 0; method_index < 73; method_index++) {
		method = &ai_method_Tables.am_Methods[method_index];
		if (method->type == am_METHOD_NONE || method->type == entity->saved_method ||
			ai_IsMethodActive(method->type) != 0) {
			continue;
		}
		ai_PushActiveMethod(ai_method_Tables.am_Methods[method_index].type);
		first_candidate = *out1;
		second_candidate = *out2;
		if (method->score != 0) {
			((int (*)(float*, float*, int, ENTITY_RECORD*, int, AM_METHOD_RESULT*, AM_METHOD_RESULT*)) method->score)(
				&primary_score,
				&secondary_score,
				method_index,
				entity,
				callback_arg,
				&first_candidate,
				&second_candidate
			);
		}
		if (primary_score >= best_primary_score || secondary_score >= best_secondary_score) {
			if (method->start != 0) {
				start_result = ((
									int (*)(int, ENTITY_RECORD*, int, AM_METHOD_RESULT*, AM_METHOD_RESULT*)
				) method->start)(requesting_method, entity, callback_arg, &first_candidate, &second_candidate);
				if (start_result != 0) {
					if (primary_score >= best_primary_score) {
						best_primary_score = primary_score;
						primary_result = start_result;
						primaryFirst = first_candidate;
						primarySecond = second_candidate;
					}
					if (secondary_score >= best_secondary_score) {
						best_secondary_score = secondary_score;
						secondary_result = start_result;
						secondaryFirst = first_candidate;
						secondarySecond = second_candidate;
					}
				}
			}
		}
		ai_PopActiveMethod();
	}
	if (best_primary_score != 0.0f && best_primary_score >= best_secondary_score) {
		*out1 = primaryFirst;
		*out2 = primarySecond;
		return primary_result;
	}
	*out1 = secondaryFirst;
	*out2 = secondarySecond;
	return secondary_result;
}

/* ADDRESS: GOLDTL 0x00495690 */
/* ADDRESS: GOLDDETL 0x00484150 */
/* ADDRESS: GOLDDE 0x00495ce0 */
int am_ExecMethod(int entity_idx)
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
					cm_AppendPacketFieldValue(1, 1, offsetof(ENTITY_RECORD_VIEW, unk_215), &entity_idx);
					cm_RequestChangeAttribute();
				}
			}
			else {
				cm_AppendDesireDelta(0xd, 250.0f);
				if (ai_FeudTargetEntity && *(int*) (ai_FeudTargetEntity + 4) == entity->relationship_id) {
					*(unsigned char*) &entity_idx = 1;
					cm_BeginPacketFieldDelta((char*) entity, entity->entity_id);
					cm_AppendPacketFieldValue(1, 1, offsetof(ENTITY_RECORD_VIEW, unk_215), &entity_idx);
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
		cm_AppendPacketFieldValue(1, 1, offsetof(ENTITY_RECORD_VIEW, unk_215), &entity_idx);
		cm_RequestChangeAttribute();
	}
	return 0;
}
