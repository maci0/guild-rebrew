/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0xf8 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x26];
	unsigned char code;
	char pad37[0x21];
	int who;
	int other;
	char pad60[0x98];
};

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

int he_HasNoActiveAction0x9b(ENTITY_RECORD*);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
float gm_RandomFloat01(void);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void cm_SendCopyEntityData(struct msg*);

/* ADDRESS: GOLDDETL 0x0055d9f0 */
/* ADDRESS: GOLDDE 0x0056f3f0 */
int he_TryTriggerAction0x9b(int id, ENTITY_RECORD* me)
{
	float a;
	float b;
	struct msg m;
	char text[0x400];
	BUILDING_RECORD* e;
	ENTITY_RECORD* h;

	if (he_HasNoActiveAction0x9b(me) != 0) {
		e = gm_StartFilteredEntitySearch(1, 1, id);
		if (e != 0) {
			h = &((ENTITY_RECORD*) gm_EntitySlotTable)[e->slot_index.u16];
			a = gm_GetEntitySkill((char*) h, 2);
			b = gm_GetEntitySkill((char*) me, 2);
			if (a - b * 0.5f + gm_RandomFloat01() * 0.5 < 0.8) {
				goto refuse;
			}
			a = gm_GetEntitySkill((char*) h, 3);
			b = gm_GetEntitySkill((char*) me, 3);
			if (a - b * 0.5f + gm_RandomFloat01() * 0.5 < 0.7) {
			refuse:
				io_FormatTextBuffer(text, 0x4032, me->entity_index, me->entity_index);
				he_PostEntityMessage(h->entity_id, -1, text, 1, 0x5fa, "_NACHRICHTEN_DOMIZIL_07");
				io_FormatTextBuffer(text, 0x4034);
				he_PostEntityMessage(me->entity_id, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_09");
			}
			else {
				io_FormatTextBuffer(text, 0x4031, me->entity_index);
				he_PostEntityMessage(h->entity_id, -1, text, 1, 0x5fa, "_NACHRICHTEN_DOMIZIL_06");
				io_FormatTextBuffer(text, 0x4033);
				he_PostEntityMessage(me->entity_id, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_09");
				memset(&m, 0, sizeof(m));
				m.kind = 0x9b;
				m.owner = h->entity_id;
				m.target = id;
				m.who = me->entity_id;
				m.other = h->entity_id;
				m.code = 2;
				cm_SendCopyEntityData(&m);
				return 1;
			}
		}
	}
	return 0;
}
