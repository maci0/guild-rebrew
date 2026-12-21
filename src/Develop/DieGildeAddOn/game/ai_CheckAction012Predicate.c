#include <string.h>

typedef struct {
	unsigned short id;
	char pad2[2];
	int entity_id;
	char pad8[0x54];
	int x5c;
	char pad60[0xd0];
	unsigned char x130;
	char pad131[0x35];
	unsigned char x166;
	unsigned char x167;
	unsigned char x168;
	char pad169[0xb3];
} Ent;
/* SIZE 0x21c */

typedef struct {
	int x0;
	int id;
	unsigned char x8;
	char pad9[7];
	unsigned char x10;
	char pad11[7];
} Rec;
/* SIZE 0x18 */

typedef struct {
	int kind;
	char pad4[0x218];
	Ent* ent;
} Req;
/* SIZE 0x220 */

typedef struct {
	unsigned char type;
	char pad1[3];
	int entity_id;
} Order;
/* SIZE 0x8 */

int amt_GetRoleTemplate(int idx, Rec* out);
#include "Develop/DieGildeAddOn/game/aemter.h"
Ent* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDDETL 0x00496bd0 */
/* ADDRESS: GOLD 0x004a8760 */
/* ADDRESS: GOLDDE 0x004a8760 */
int ai_CheckAction012Predicate(int unused1, Ent* e, Req* req, int unused4, Order* out)
{
	Ent* candidate_entity;
	int entity_id;
	int role_kind;
	int i;
	int n;
	int cnt;
	int tries;
	float score;
	Ent* p;
	Ent* list[6];
	Rec info;
	Rec other;
	OFFICE_SLOT recs[6];

	candidate_entity = 0;
	if (req->kind == 1) {
		if (e->x168 != 0) {
			return 0;
		}
		entity_id = e->entity_id;
		role_kind = e->x166;
	}
	else if (req->kind == 2) {
		if (req->ent == 0) {
			return 0;
		}
		role_kind = req->ent->x166;
		entity_id = req->ent->entity_id;
	}
	else {
		return 0;
	}
	if (amt_GetRoleTemplate(role_kind, &info) == 0) {
		return 0;
	}
	n = amt_FindOfficeSlotsByKind(info.id, 6, recs);
	for (i = 0, cnt = 0; i < n; i++) {
		if (recs[i].status == 2) {
			cnt++;
			if (recs[i].mplayerid == entity_id) {
				return 0;
			}
		}
	}
	if (cnt > 2) {
		return 0;
	}
	for (i = 0; i < n; i++) {
		list[i] = gm_LookupEntityRecordById(recs[i].mplayerid);
	}
	for (i = n; i < 6; i++) {
		list[i] = 0;
	}
	i = gm_RandomMod(6);
	for (tries = 6; tries != 0; i = (i + 1) % 6) {
		if (list[i] != 0 && entity_id != list[i]->entity_id && gm_CalcEntityFavor(list[i]->id, e->id, 1) < 33.0f &&
			recs[i].status == 1) {
			candidate_entity = list[i];
			break;
		}
		tries--;
	}
	if (candidate_entity != 0 && e->x5c != candidate_entity->entity_id) {
		out->type = 7;
		out->entity_id = candidate_entity->entity_id;
		return 1;
	}
	if (info.x8 == 3 || info.x8 == 6 || info.x8 == 9) {
		return 0;
	}
	if (e->x130 != 7) {
		return 0;
	}
	i = gm_RandomMod(6);
	for (tries = 6; tries != 0; i = (i + 1) % 6) {
		p = list[i];
		if (p != 0 && entity_id != p->entity_id) {
			if (amt_GetRoleTemplate(p->x166, &other) == 0) {
				return 0;
			}
			if (other.x8 > info.x8 && recs[i].status == 1) {
				score = gm_CalcEntityFavor(p->id, e->id, 1);
				if (gm_RandomMod(0x20) + 40.0f > score) {
					candidate_entity = list[i];
					break;
				}
			}
		}
		tries--;
	}
	if (candidate_entity != 0 && e->x5c != candidate_entity->entity_id) {
		out->type = 7;
		out->entity_id = candidate_entity->entity_id;
		return 1;
	}
	return 0;
}
