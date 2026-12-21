#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern AM_METHOD am_Methods[];
extern char* ai_FeudTargetEntity;

void cm_BeginSecondaryPacketDelta(void* entity);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
void cm_SendChangeDesire(void);
void cm_AppendDesireDelta(int, float);
void* memcpy(void* dst, const void* src, unsigned int n);

/* ADDRESS: GOLDTL 0x00495690 */
/* ADDRESS: GOLDDETL 0x00484150 */
/* ADDRESS: GOLDDE 0x00495ce0 */
int ai_RunSelectedMethod(int entity_idx)
{
	ENTITY_RECORD* entity;
	void* run_method;
	int i;
	void* (*copy_effects)(void*, const void*, unsigned int);

	entity = &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_idx];
	if (entity->saved_method) {
		run_method = am_Methods[entity->saved_method].run;
		if (run_method &&
			((int (*)(void*, void*, void*)) run_method)(entity, (char*) entity + 0x134, (char*) entity + 0x14c)) {
			cm_BeginSecondaryPacketDelta(entity);
			for (i = 0; i < 4; i++) {
				if (am_Methods[entity->current_method].effects[i].type < 0xe) {
					cm_AppendDesireDelta(
						am_Methods[entity->current_method].effects[i].type,
						am_Methods[entity->current_method].effects[i].value * -0.5f
					);
				}
			}
			for (i = 0; i < 4; i++) {
				if (am_Methods[entity->saved_method].effects[i].type < 0xe) {
					cm_AppendDesireDelta(
						am_Methods[entity->saved_method].saved_effects[i].type,
						am_Methods[entity->saved_method].saved_effects[i].value * -0.5f
					);
				}
			}
			if (entity->current_method == entity->saved_method) {
				cm_AppendDesireDelta(0xd, 500.0f);
				if (ai_FeudTargetEntity && *(int*) (ai_FeudTargetEntity + 4) == entity->relationship_id) {
					*(unsigned char*) &entity_idx = 2;
					cm_BeginPacketFieldDelta(entity, entity->entity_id);
					cm_AppendPacketFieldValue(1, 1, 0x215, &entity_idx);
					cm_RequestChangeAttribute();
				}
			}
			else {
				cm_AppendDesireDelta(0xd, 250.0f);
				if (ai_FeudTargetEntity && *(int*) (ai_FeudTargetEntity + 4) == entity->relationship_id) {
					*(unsigned char*) &entity_idx = 1;
					cm_BeginPacketFieldDelta(entity, entity->entity_id);
					cm_AppendPacketFieldValue(1, 1, 0x215, &entity_idx);
					cm_RequestChangeAttribute();
				}
			}
			cm_SendChangeDesire();
			copy_effects = memcpy;
			copy_effects(
				am_Methods[entity->saved_method].saved_effects,
				am_Methods[entity->saved_method].effects,
				0x20
			);
			return 1;
		}
	}
	if (ai_FeudTargetEntity && *(int*) (ai_FeudTargetEntity + 4) == entity->relationship_id) {
		*(unsigned char*) &entity_idx = 3;
		cm_BeginPacketFieldDelta(entity, entity->entity_id);
		cm_AppendPacketFieldValue(1, 1, 0x215, &entity_idx);
		cm_RequestChangeAttribute();
	}
	return 0;
}
unsigned char _dpad_77261c[672];
