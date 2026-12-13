#include "Develop/DieGildeAddOn/game/entity_record.h"
/* Settlement/party interaction step: resolves the current interaction entity,
 * scores the houses around the actor on the 0x90e0a0/0x869480 influence
 * matrices, then raises the script events (0x210..0x218) and the ambient
 * dialogue for the chosen house. */
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char g_entity_base[];
extern int gm_DifficultyLevel;

int gm_IsNpcEntityState(void*);
int amt_GetEffectiveRoleLevel(int, int);
float gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);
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

/* ADDRESS: GOLDTL 0x0047d2a0 */
/* ADDRESS: GOLDDE 0x0046c260 */
AI_TURN_ENTITY* ai_UpdateEntityFeud(AI_TURN_ENTITY* entityArg)
{
	ENTITY_SLOT* entity;
	register char* h;
	register ENTITY_SLOT* other;
	int best;
	float bestscore;
	register int i;
	int d;
	float f;
	unsigned char b;
	unsigned char b2;
	char* idp;
	int hi;
	int lo;

	entity = (ENTITY_SLOT*) entityArg;
	if (entity->patrol_target == -1) {
		if (entity->f_166.c == 0 && entity->grade.c == 0 && entity->entity_state.c != 5) {
			return (0);
		}
		best = -1;
		bestscore = 128.0f;
		h = (char*) gm_EntitySlotTable + 2;
		i = 0;
		do {
			if (!((i != entity->entity_index.u16 && h[0] == 6) || h[0] == 7)) {
				if (gm_IsNpcEntityState(h - 2) == 0 || (h[0x164] == 0 && h[0x167] == 0)) {
					goto loop_next;
				}
			}
			d = abs(amt_GetEffectiveRoleLevel(i, 0) - amt_GetEffectiveRoleLevel(entity->entity_index.u16, 0));
			f = (10.0f - (float) d * 0.5f) * 0.1f;
			if ((float) (signed char) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f < bestscore) {
				if (gm_CalcEntityFavor(i, entity->entity_index.u16, 1) < 34.0f) {
					best = i;
					bestscore = (float) (signed char) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f;
				}
			}
		loop_next:
			h += (int) sizeof(ENTITY_RECORD);
			i++;
		} while ((int) h < 0x85a0a2);
		if (best == -1) {
			return (0);
		}
		d = (signed char) gm_EntityRelationMatrix[best][entity->entity_index.u16] / 2 +
			(signed char) gm_RelationDeltaMatrix[best][entity->entity_index.u16];
		if (d >= -50 - ((int) gm_RandomMod(0x20) & 0xffff)) {
			return (0);
		}
		b = 0;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
		d = abs(bestscore);
		b = (d / 3 + 1);
		hi = gm_DifficultyLevel + gm_DifficultyLevel + 0x23;
		d = ((int) b < hi) ? (int) b : hi;
		lo = gm_DifficultyLevel + gm_DifficultyLevel + 0xf;
		if (d <= lo) {
			b = (unsigned char) lo;
		}
		else if ((int) b < hi) {
			b = (unsigned char) d;
		}
		else {
			b = (unsigned char) hi;
		}
		cm_AppendPacketFieldDelta(1, 1, 0x216, &b);
		h = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[best];
		idp = h + 4;
		cm_AppendPacketFieldDelta(4, 1, 0x210, idp);
		cm_AppendPacketFieldDelta(1, 1, 0x214, &gm_RelationDeltaMatrix[best][entity->entity_index.u16]);
		cm_RequestChangeAttribute();
		cm_RequestCopyEntityData(*(int*) idp, entity->entity_id.s32, 0, 2);
		he_NotifyFeudDeclared(entity, h);
		return (0);
	}
	other = gm_LookupEntityRecordById(entity->patrol_target);
	if ((entity->f_166.c == 0 && entity->grade.c == 0 && entity->entity_state.c != 5) || other == 0) {
		goto reset;
	}
	if (other->grade.c == 0 && other->f_166.c == 0 && other->entity_state.c != 6 && other->entity_state.c != 7 &&
		other->entity_state.c != 5) {
		goto reset;
	}
	if ((int) (unsigned char) entity->f_215.c <= (int) (unsigned char) entity->f_216.c + 5) {
		if ((unsigned char) entity->f_215.c < (unsigned char) entity->f_216.c) {
			if ((signed char) gm_RelationDeltaMatrix[other->entity_index.u16][entity->entity_index.u16] +
					(signed char) entity->f_214 <=
				0) {
				if ((unsigned char) entity->f_215.c <= 3) {
					b = ((int) gm_RandomMod(2) + 1);
					cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
					cm_AppendPacketFieldValue(1, 1, 0x215, &b);
					if ((int) (unsigned char) entity->f_215.c + b > 3) {
						cm_AppendPacketFieldDelta(1, 1, 0x218, ((char*) entity) + 0x217);
					}
					cm_RequestChangeAttribute();
					if ((int) (unsigned char) entity->f_215.c + b > 3) {
						he_NotifyFeudEscalated(entity, other);
						return ((AI_TURN_ENTITY*) other);
					}
					return (0);
				}
				return ((AI_TURN_ENTITY*) other);
			}
			goto pulse2;
		}
		goto pulse;
	}
	goto reset;

reset:
	b = 0;
	b2 = 0;
	best = -1;
	cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
	cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
	cm_AppendPacketFieldDelta(1, 1, 0x216, &b2);
	cm_AppendPacketFieldDelta(4, 1, 0x210, &best);
	cm_AppendPacketFieldDelta(1, 1, 0x214, &b2);
	b = 1;
	cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
	cm_RequestChangeAttribute();
	if (other != 0) {
		cm_RequestCopyEntityData(entity->patrol_target, entity->entity_id.s32, 0x3c, 2);
		he_NotifyFeudEnded(entity, other);
	}
	return (0);

pulse:
	b = 1;
	cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
	b2 = 1;
	cm_AppendPacketFieldValue(1, 1, 0x215, &b);
	cm_AppendPacketFieldDelta(1, 1, 0x218, &b2);
	cm_RequestChangeAttribute();
	return (0);

pulse2:
	b = (entity->f_216.c + 1);
	cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
	b2 = 1;
	cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
	cm_AppendPacketFieldDelta(1, 1, 0x218, &b2);
	cm_RequestChangeAttribute();
	return (0);
}
unsigned char _dpad_7747b4[76];
