#include "Develop/DieGildeAddOn/game/entity_record.h"
/* Settlement/party interaction step: resolves the current interaction entity,
 * scores the houses around the actor on the 0x90e0a0/0x869480 influence
 * matrices, then raises the script events (0x210..0x218) and the ambient
 * dialogue for the chosen house. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"

#include <stdlib.h>
extern int gm_DifficultyLevel;

int gm_IsNpcEntityState(void*);
int amt_GetEffectiveRoleLevel(unsigned short, int);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned short gm_RandomMod(int);
void cm_BeginPacketFieldDelta(int, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_RequestCopyEntityData(int, int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int he_NotifyFeudDeclared(void*, void*);
void* he_NotifyFeudEscalated(void*, void*);
void he_NotifyFeudEnded(void*, void*);

typedef struct AI_TURN_ENTITY AI_TURN_ENTITY;

#define FEUD_SLOTS ((ENTITY_SLOT*) gm_EntitySlotTable)
#define FEUD_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define FEUD_MIN(a, b) (((a) < (b)) ? (a) : (b))

/* ADDRESS: GOLD 0x0047dde0 */
/* ADDRESS: GOLDTL 0x0047d2a0 */
/* ADDRESS: GOLDDETL 0x0046c260 */
/* ADDRESS: GOLDDE 0x0047ddf0 */
AI_TURN_ENTITY* ai_UpdateEntityFeud(AI_TURN_ENTITY* entityArg)
{
	ENTITY_SLOT* entity;
	ENTITY_SLOT* other;
	int best;
	float bestscore;
	int i;
	int d;
	float f;
	unsigned short self;
	int action;

	entity = (ENTITY_SLOT*) entityArg;
	if (entity->patrol_target == -1) {
		best = -1;
		bestscore = 128.0f;
		if (!(entity->f_166.c != 0 || entity->grade.c != 0 || entity->entity_state.c == 5)) {
			return (0);
		}
		for (i = 0; i < 0x300; i++) {
			self = entity->entity_index.u16;
			if ((i != self && FEUD_SLOTS[i].entity_state.c == 6) || FEUD_SLOTS[i].entity_state.c == 7 ||
				(gm_IsNpcEntityState(&FEUD_SLOTS[i]) != 0 &&
				 (FEUD_SLOTS[i].f_166.c != 0 || FEUD_SLOTS[i].grade.c != 0))) {
				d = abs(amt_GetEffectiveRoleLevel(i, 0) - amt_GetEffectiveRoleLevel(self, 0));
				f = (10.0f - (float) d * 0.5f) * 0.1f;
				if ((float) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f < bestscore) {
					if (gm_CalcEntityFavor(i, entity->entity_index.u16, 1) < 34.0f) {
						bestscore = (float) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f;
						best = i;
					}
				}
			}
		}
		if (best == -1) {
			return 0;
		}
		d = gm_EntityRelationMatrix[best][entity->entity_index.u16] / 2 +
			gm_RelationDeltaMatrix[best][entity->entity_index.u16];
		if (d < -50 - gm_RandomMod(0x20)) {
			unsigned char b;

			b = 0;
			cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
			b = abs((int) bestscore) / 3 + 1;
			b = FEUD_MAX(FEUD_MIN(b, gm_DifficultyLevel * 2 + 0x23), gm_DifficultyLevel * 2 + 0xf);
			cm_AppendPacketFieldDelta(1, 1, 0x216, &b);
			cm_AppendPacketFieldDelta(4, 1, 0x210, &FEUD_SLOTS[best].entity_id);
			cm_AppendPacketFieldDelta(1, 1, 0x214, &gm_RelationDeltaMatrix[best][entity->entity_index.u16]);
			cm_RequestChangeAttribute();
			cm_RequestCopyEntityData(FEUD_SLOTS[best].entity_id.s32, entity->entity_id.s32, 0, 2);
			he_NotifyFeudDeclared(entity, &FEUD_SLOTS[best]);
		}
		return 0;
	}
	other = gm_LookupEntityRecordById(entity->patrol_target);
	/* action: 0 = end the feud, 1 = escalate, 2 = keep level 1, 3 = raise the level */
	if ((entity->f_166.c != 0 || entity->grade.c != 0 || entity->entity_state.c == 5) && other != 0 &&
		(other->grade.c != 0 || other->f_166.c != 0 || other->entity_state.c == 6 || other->entity_state.c == 7 ||
		 other->entity_state.c == 5) &&
		entity->f_215.u8 <= entity->f_216.u8 + 5) {
		if (entity->f_215.u8 >= entity->f_216.u8) {
			action = 2;
		}
		else if (gm_RelationDeltaMatrix[other->entity_index.u16][entity->entity_index.u16] + entity->f_214 > 0) {
			action = 3;
		}
		else {
			action = 1;
		}
	}
	else {
		action = 0;
	}
	if (action == 0) {
		unsigned char b;
		int none;
		char delta;

		b = 0;
		delta = 0;
		none = -1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
		cm_AppendPacketFieldDelta(1, 1, 0x216, &b);
		cm_AppendPacketFieldDelta(4, 1, 0x210, &none);
		cm_AppendPacketFieldDelta(1, 1, 0x214, &delta);
		b = 1;
		cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
		cm_RequestChangeAttribute();
		if (other != 0) {
			cm_RequestCopyEntityData(entity->patrol_target, entity->entity_id.s32, 0x3c, 2);
			he_NotifyFeudEnded(entity, other);
		}
		goto zero;
	}
	/*2*/ if (action == 2) {
		unsigned char b;

		b = 1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, 0x215, &b);
		b = 1;
		cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
		cm_RequestChangeAttribute();
		goto zero;
	}
	/*3*/ if (action == 3) {
		unsigned char b;

		b = entity->f_216.u8 + 1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
		b = 1;
		cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
		cm_RequestChangeAttribute();
		goto zero;
	}
	if (entity->f_215.u8 > 3) {
		goto done;
	}
	/*1*/ {
		unsigned char b;

		b = gm_RandomMod(2) + 1;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, 0x215, &b);
		if (entity->f_215.u8 + b > 3) {
			cm_AppendPacketFieldDelta(1, 1, 0x218, &entity->f_217);
		}
		cm_RequestChangeAttribute();
		if (entity->f_215.u8 + b > 3) {
			he_NotifyFeudEscalated(entity, other);
		}
		else {
			other = 0;
		}
		goto done;
	}

zero:
	other = 0;
done:
	return (AI_TURN_ENTITY*) other;
}
unsigned char _dpad_7747b4[76];
