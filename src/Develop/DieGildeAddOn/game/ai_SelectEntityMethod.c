#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include <stddef.h>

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

extern AM_METHOD am_Methods[];
extern const float flt_0_0;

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

	entity = (unsigned char*) gm_EntitySlotTable + entityId * 0x21c;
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
	method = (Method*) am_Methods;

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
				 (int) ((unsigned int) am_Methods + METHOD_COUNT * sizeof(AM_METHOD) + offsetof(AM_METHOD, start)));

	if (firstScore != flt_0_0 && firstScore >= secondScore) {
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
