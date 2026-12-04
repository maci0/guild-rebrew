#include "Develop/DieGildeAddOn/game/entity_record.h"
/* Settlement/party interaction step: resolves the current interaction entity,
 * scores the houses around the actor on the 0x90e0a0/0x869480 influence
 * matrices, then raises the script events (0x210..0x218) and the ambient
 * dialogue for the chosen house. */
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int gm_DifficultyLevel;
extern char gm_EntitySlotTable[];

int __cdecl gm_IsNpcEntityState(void*);
int __cdecl amt_GetEffectiveRoleLevel(int, int);
float __cdecl gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);
unsigned short __cdecl gm_RandomMod(int);
void __cdecl cm_BeginPacketFieldDelta(int, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, void*);
void __cdecl cm_AppendPacketFieldValue(int, int, int, void*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl he_NotifyFeudDeclared(void*, void*);
void* __cdecl he_NotifyFeudEscalated(void*, void*);
void __cdecl he_NotifyFeudEnded(void*, void*);

#if defined(REBREW_GOLD)
#define ENTITY_SCAN_END 0x7d5f82
#else
#define ENTITY_SCAN_END 0x85a0a2
#endif

typedef struct AI_TURN_ENTITY AI_TURN_ENTITY;

/* ADDRESS: GOLDTL 0x0047d2a0 */
/* ADDRESS: GOLDDE 0x0046c260 */
AI_TURN_ENTITY* __cdecl ai_UpdateEntityFeud(AI_TURN_ENTITY* entityArg)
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
	unsigned char zeroVal;

	entity = (ENTITY_SLOT*) entityArg;
	if (entity->patrol_target == -1) {
		if (entity->f_166.c == 0 && entity->grade.c == 0 && entity->entity_state.c != 5) {
			return 0;
		}
		best = -1;
		bestscore = 128.0f;
		i = 0;
		for (h = gm_EntitySlotTable + 2; (int) h < ENTITY_SCAN_END; h += (int)sizeof(ENTITY_RECORD), i++) {
			if (!((i != (int) entity->entity_index.u16 && h[0] == 6) || h[0] == 7)) {
				if (gm_IsNpcEntityState(h - 2) == 0 || (h[0x164] == 0 && h[0x167] == 0)) {
					continue;
				}
			}
			d = abs(amt_GetEffectiveRoleLevel(i, 0) - amt_GetEffectiveRoleLevel(entity->entity_index.u16, 0));
			f = (10.0f - (float) d * 0.5f) * 0.1f;
			if ((float) (signed char) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f < bestscore) {
				if (gm_CalcEntityFavor(i, (int) entity->entity_index.u16, 1) < 34.0f) {
					bestscore = (float) (signed char) gm_RelationDeltaMatrix[i][entity->entity_index.u16] * f;
					best = i;
				}
			}
		}
		if (best == -1) {
			return 0;
		}
		if (((signed char) gm_EntityRelationMatrix[best][entity->entity_index.u16] / 2
		     + (signed char) gm_RelationDeltaMatrix[best][entity->entity_index.u16])
		    >= -50 - ((int) gm_RandomMod(0x20) & 0xffff)) {
			return 0;
		}
		b = 0;
		cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
		d = abs((int) bestscore);
		b = (unsigned char) (d / 3 + 1);
		if ((((int) b < gm_DifficultyLevel + gm_DifficultyLevel + 0x23) ? (int) b : (gm_DifficultyLevel + gm_DifficultyLevel + 0x23))
		    <= gm_DifficultyLevel + gm_DifficultyLevel + 0xf) {
			b = (unsigned char) (gm_DifficultyLevel + gm_DifficultyLevel + 0xf);
		} else if ((int) b >= gm_DifficultyLevel + gm_DifficultyLevel + 0x23) {
			b = (unsigned char) (gm_DifficultyLevel + gm_DifficultyLevel + 0x23);
		}
		cm_AppendPacketFieldDelta(1, 1, 0x216, &b);
		h = (char *)&((ENTITY_RECORD*)gm_EntitySlotTable)[best];
		cm_AppendPacketFieldDelta(4, 1, 0x210, h + 4);
		cm_AppendPacketFieldDelta(1, 1, 0x214, &gm_RelationDeltaMatrix[best][entity->entity_index.u16]);
		cm_RequestChangeAttribute();
		cm_RequestCopyEntityData(*(int*) (h + 4), entity->entity_id.s32, 0, 2);
		he_NotifyFeudDeclared(entity, h);
		return 0;
	}
	other = gm_LookupEntityRecordById(entity->patrol_target);
	if ((entity->f_166.c == 0 && entity->grade.c == 0 && entity->entity_state.c != 5) || other == 0) {
		goto reset;
	}
	if (other->grade.c == 0 && other->f_166.c == 0 && other->entity_state.c != 6
	    && other->entity_state.c != 7 && other->entity_state.c != 5) {
		goto reset;
	}
	if ((int) (unsigned char) entity->f_215.c > (int) (unsigned char) entity->f_216.c + 5) {
		goto reset;
	}
	if ((unsigned char) entity->f_215.c >= (unsigned char) entity->f_216.c) {
		goto pulse;
	}
	if ((signed char) gm_RelationDeltaMatrix[other->entity_index.u16][entity->entity_index.u16]
	    + (signed char) entity->f_214 > 0) {
		goto pulse2;
	}
	if ((unsigned char) entity->f_215.c > 3) {
		return (AI_TURN_ENTITY*) other;
	}
	b = (unsigned char) ((int) gm_RandomMod(2) + 1);
	cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
	cm_AppendPacketFieldValue(1, 1, 0x215, &b);
	if ((int) (unsigned char) entity->f_215.c + b > 3) {
		cm_AppendPacketFieldDelta(1, 1, 0x218, ((char *) entity) + 0x217);
	}
	cm_RequestChangeAttribute();
	if ((int) (unsigned char) entity->f_215.c + b <= 3) {
		return 0;
	}
	he_NotifyFeudEscalated(entity, other);
	return (AI_TURN_ENTITY*) other;

reset:
	b = 0;
	b2 = 0;
	best = -1;
	zeroVal = 0;
	cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
	cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
	cm_AppendPacketFieldDelta(1, 1, 0x216, &b2);
	cm_AppendPacketFieldDelta(4, 1, 0x210, &best);
	cm_AppendPacketFieldDelta(1, 1, 0x214, &zeroVal);
	cm_RequestChangeAttribute();
	b = 1;
	cm_AppendPacketFieldDelta(1, 1, 0x218, &b);
	cm_RequestChangeAttribute();
	if (other != 0) {
		cm_RequestCopyEntityData(entity->patrol_target, entity->entity_id.s32, 0x3c, 2);
		he_NotifyFeudEnded(entity, other);
	}
	return 0;

pulse:
	b = 1;
	b2 = 1;
	cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
	cm_AppendPacketFieldValue(1, 1, 0x215, &b);
	cm_AppendPacketFieldDelta(1, 1, 0x218, &b2);
	cm_RequestChangeAttribute();
	return 0;

pulse2:
	b = (unsigned char) (entity->f_216.c + 1);
	b2 = 1;
	cm_BeginPacketFieldDelta((int) entity, entity->entity_id.s32);
	cm_AppendPacketFieldDelta(1, 1, 0x215, &b);
	cm_AppendPacketFieldDelta(1, 1, 0x218, &b2);
	cm_RequestChangeAttribute();
	return 0;
}
unsigned char _dpad_7747b4[76];
