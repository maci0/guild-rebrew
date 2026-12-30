/* clang-format off */
#include <string.h>
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
/* clang-format on */

int gm_RandomMod(unsigned short);
OBJECT_INSTANCE* gm_ff_Objekt(int, int, ...);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_ModifyHealth(int, int);
int gm_SumQueryEntryValues(int list, unsigned char town);
int amt_SelectPlayerCsh(unsigned short*, unsigned int, unsigned int*, float, float, unsigned short*);
unsigned int ai_CollectEligibleEntities(
	unsigned short*,
	unsigned int,
	unsigned int,
	float,
	float,
	int,
	unsigned short*
);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_SendCopyEntityData(char* packet);
int he_HasActiveAction0xa0(unsigned char*);
void he_ShowZigeunerGroupMessage(ENTITY_SLOT*, int, char**);

/* ADDRESS: GOLD 0x004ab3e0 */
/* ADDRESS: GOLDDE 0x004ab3e0 */
/* ADDRESS: GOLDTL 0x004ab500 */
/* ADDRESS: GOLDDETL 0x00499840 */
int ai_StartBlutrache(int action, char* actor, int busy, char* primary_request, char* additional_participants_request)
{
	unsigned char* building_entry;
	unsigned char* host_building;
	char* revenge_target;
	unsigned int candidate_filter;
	char* selected_participants[4];
	unsigned short eligible_entity_ids[4];
	unsigned short target_entity_id;
	int actor_skill_level;
	int extension_count;
	int host_extension_count;
	struct {
		int total_health_cost;
		int participant_health_cost;
	} health_costs;
	int eligible_entity_count;
	int selected_participant_count;
	int i;
	actor_skill_level = gm_CheckStatLevel(*(unsigned short*) actor, 0xe);
	eligible_entity_ids[0] = 0xffff;
	eligible_entity_ids[1] = 0xffff;
	eligible_entity_ids[2] = 0xffff;
	eligible_entity_ids[3] = 0xffff;
	host_building = 0;
	host_extension_count = 0;
	candidate_filter = 0;
	selected_participants[0] = 0;
	selected_participants[1] = 0;
	selected_participants[2] = 0;
	selected_participants[3] = 0;
	if ((actor[0x1cc] & 8) || *(int*) (actor + 0x194) < 5 || (action != 0x44 && action != 0) || busy ||
		!actor_skill_level || actor[2] == 3) {
		return 0;
	}
	building_entry = spiel_BuildingStateData.lpGebaeudeINST;
	for (i = 0x100; i != 0; i--, building_entry += 0xa9) {
		if (*building_entry && *(unsigned short*) (building_entry + 0x27) == *(unsigned short*) actor &&
			((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*building_entry].category == 0x1f &&
			gm_ff_Objekt(*(int*) (building_entry + 0x5d), 2, 6, 0, 0x27c)) {
			if (!host_building) {
				host_building = building_entry;
				host_extension_count = gm_CountBuildingExtensions((char*) building_entry);
			}
			else {
				extension_count = gm_CountBuildingExtensions((char*) building_entry);
				if (extension_count > host_extension_count) {
					host_building = building_entry;
					host_extension_count = extension_count;
				}
			}
		}
	}
	if (!host_building || !host_extension_count) {
		return 0;
	}
	candidate_filter = 0xf00500;
	if (!amt_SelectPlayerCsh(
			(unsigned short*) actor,
			1,
			&candidate_filter,
			0,
			(float) (unsigned short) gm_RandomMod(0x20) + 25.0f,
			&target_entity_id
		)) {
		return 0;
	}
	revenge_target = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + target_entity_id * 0x21c;
	health_costs.total_health_cost = amt_GetLevelOfAmt((unsigned char) revenge_target[0x166]) / 3 + 2;
	if (health_costs.total_health_cost + 2 > *(int*) (actor + 0x194)) {
		return 0;
	}
	eligible_entity_count = ai_CollectEligibleEntities(
		(unsigned short*) actor,
		4,
		candidate_filter,
		25.0f,
		75.0f,
		host_extension_count,
		eligible_entity_ids
	);
	if (!eligible_entity_count) {
		return 0;
	}
	i = 0;
	selected_participant_count = 0;
	for (; i < eligible_entity_count; i++) {
		health_costs.participant_health_cost =
			amt_GetLevelOfAmt(
				(unsigned char) ((char*) spiel_ActorSlots.gm_EntitySlotTable)[eligible_entity_ids[i] * 0x21c + 0x166]
			) / 3 +
			2;
		if (health_costs.participant_health_cost + health_costs.total_health_cost >= *(int*) (actor + 0x194)) {
			selected_participants[selected_participant_count++] =
				((char*) spiel_ActorSlots.gm_EntitySlotTable) + eligible_entity_ids[i] * 0x21c;
			health_costs.total_health_cost += health_costs.participant_health_cost;
		}
	}
	if (!selected_participant_count) {
		return 0;
	}
	*(int*) (primary_request + 4) = ((ENTITY_SLOT*) revenge_target)->entity_id.s32;
	*(int*) (primary_request + 0xc) = *(int*) (selected_participants[0] + 4);
	if (selected_participant_count > 1) {
		*(int*) (primary_request + 8) = *(int*) (selected_participants[1] + 4);
	}
	if (selected_participant_count > 2) {
		*(int*) (additional_participants_request + 0xc) = *(int*) (selected_participants[2] + 4);
	}
	if (selected_participant_count > 3) {
		*(int*) (additional_participants_request + 8) = *(int*) (selected_participants[3] + 4);
	}
	*(int*) (primary_request + 0x10) = health_costs.total_health_cost;
	*primary_request = 7;
	return 0x44;
}

/* ADDRESS: GOLDTL 0x004ab7d0 */
/* ADDRESS: GOLDDETL 0x00499b10 */
/* ADDRESS: GOLDDE 0x004ab6b0 */
int ai_RunBlutrache(int actor_address, char* primary_request, char* additional_participants_request)
{
	int health_cost;
	ENTITY_SLOT* target_entity;
	ENTITY_SLOT* revenge_participants[4];
	int participant_count;
	int i;
	int damage;

	health_cost = *(int*) (primary_request + 0x10);
	if (additional_participants_request == 0 || actor_address == 0) {
		return 0;
	}
	target_entity = gm_LookupEntityRecordById(*(int*) (primary_request + 4));
	if (target_entity == 0) {
		return 0;
	}
	revenge_participants[0] = gm_LookupEntityRecordById(*(int*) (primary_request + 0xc));
	if (revenge_participants[0] == 0) {
		return 0;
	}
	participant_count = 1;
	revenge_participants[1] = gm_LookupEntityRecordById(*(int*) (primary_request + 8));
	if (revenge_participants[1] == 0) {
		participant_count = 2;
	}
	revenge_participants[participant_count] =
		gm_LookupEntityRecordById(*(int*) (additional_participants_request + 0xc));
	if (revenge_participants[participant_count] == 0) {
		participant_count++;
	}
	revenge_participants[participant_count] = gm_LookupEntityRecordById(*(int*) (additional_participants_request + 8));
	if (revenge_participants[participant_count] == 0) {
		participant_count++;
	}
	gm_ModifyHealth(*(int*) (actor_address + 4), -health_cost);
	cm_RequestChangeBits(*(int*) (actor_address + 4), 0x1cc, 4, 8, 0);
	for (i = 0; i < participant_count; i++) {
		damage =
			0x32 - (int) (gm_CalcSkillDuelScore((char*) actor_address, (char*) revenge_participants[i], 4) * -50.0f);
		cm_RequestCopyEntityData(
			target_entity->entity_index.u16,
			revenge_participants[i]->entity_index.u16,
			-damage,
			1
		);
	}
	he_ShowZigeunerGroupMessage(target_entity, participant_count, (char**) revenge_participants);
	return 0x44;
}

/* ADDRESS: GOLD 0x004ab7f0 */
/* ADDRESS: GOLDTL 0x004ab910 */
/* ADDRESS: GOLDDETL 0x00499c50 */
/* ADDRESS: GOLDDE 0x004ab7f0 */
int ai_StartVerfluchen(int action, unsigned short* entity, int busy, char* out)
{
	unsigned int lim;
	unsigned short id;
	int lvl;
	int i;
	int n;
	int v;
	int best_v;
	int money;
	unsigned char* e;
	unsigned char* best;
	ENTITY_SLOT* p;

	lvl = gm_CheckStatLevel(*entity, 0xe);
	best_v = 0;
	best = 0;
	lim = 0;
	if ((*((unsigned char*) entity + 0x1cc) & 0x10) != 0) {
		return 0;
	}
	if (action != 0x45 && action != 0) {
		return 0;
	}
	if (busy != 0 || lvl == 0 || *((unsigned char*) entity + 2) == 3) {
		return 0;
	}
	e = spiel_BuildingStateData.lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, e += 0xa9) {
		if (e[0] != 0 && *(unsigned short*) (e + 0x27) == *entity &&
			((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e[0]].category == 0x1f &&
			gm_ff_Objekt(*(int*) (e + 0x5d), 2, 6, 0, 0x28a) != 0) {
			if (best == 0) {
				best = e;
				best_v = gm_GetBuildingSlotCapacity((char*) e);
			}
			else {
				v = gm_GetBuildingSlotCapacity((char*) e);
				if (v > best_v) {
					best = e;
					best_v = v;
				}
			}
		}
	}
	if (best == 0 || best_v == 0) {
		return 0;
	}
	lim = 0xf00500;
	if (amt_SelectPlayerCsh(entity, 1, &lim, 0.0f, (unsigned short) gm_RandomMod(0x20) + 25.0f, &id) == 0) {
		return 0;
	}
	p = &((ENTITY_SLOT*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id];
	money = (gm_SumQueryEntryValues(*(int*) ((char*) entity + 0x178), ((char) gm_ActiveTownIndex)) * 0.25f);
	gm_CalcPersonWealth(*entity);
	for (n = best_v - 1; n > 0; n--) {
		if (money > (n > 1 ? n : 1) * 32000) {
			break;
		}
	}
	if (n == 0) {
		return 0;
	}
	n = (unsigned short) gm_RandomMod(n + 1);
	*(int*) (out + 4) = p->entity_id.s32;
	*(int*) (out + 0x10) = (n > 1 ? n : 1) * 32;
	*(int*) (out + 0xc) = n;
	out[0] = 7;
	return 0x45;
}

/* ADDRESS: GOLD 0x004ab9f0 */
/* ADDRESS: GOLDDE 0x004ab9f0 */
/* ADDRESS: GOLDTL 0x004abb10 */
/* ADDRESS: GOLDDETL 0x00499e50 */
int ai_RunVerfluchen(char* actor, char* action)
{
	char msg[0xf8];

	cm_RequestChangeBits(*(int*) (actor + 4), 0x1cc, 4, 0x10, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (actor + 4), (gm_ActiveTownIndex), -*(int*) (action + 0x10));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x9d;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = -1;
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 2;
	*(int*) (msg + 0x58) = *(int*) (action + 0xc);
	*(int*) (msg + 0x5c) = *(int*) (action + 4);
	cm_SendCopyEntityData(msg);
	return 0x45;
}

/* ADDRESS: GOLD 0x004abac0 */
/* ADDRESS: GOLDTL 0x004abbe0 */
/* ADDRESS: GOLDDETL 0x00499f20 */
/* ADDRESS: GOLDDE 0x004abac0 */
int ai_StartTheater(int action, unsigned short* entity, int busy, char* out)
{
	int lvl;
	int best;
	int v;
	int r;
	int t;
	unsigned char* e;
	unsigned char* found;
	BUILDING_PROTOTYPE* kind;

	lvl = gm_CheckStatLevel(*entity, 0xe);
	best = 0;
	if ((action != 0x46 && action != 0) || busy != 0 || lvl == 0 || *((unsigned char*) entity + 2) == 3 ||
		*(int*) ((char*) entity + 0x194) < 2) {
		return 0;
	}
	e = spiel_BuildingStateData.lpGebaeudeINST;
	found = 0;
	for (action = 0x100; action != 0; action--, e += 0xa9) {
		if (e[0] == 0 || *(unsigned short*) (e + 0x27) != *entity) {
			continue;
		}
		kind = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e[0]];
		if (kind->category != 0x1f) {
			continue;
		}
		if (gm_ff_Objekt(*(int*) (e + 0x5d), 2, 6, 0, 0x27f) == 0) {
			continue;
		}
		if (he_HasActiveAction0xa0(e) != 0) {
			continue;
		}
		if (found == 0) {
			best = kind->level == 2 ? 7 : 4;
			found = e;
		}
		else {
			v = kind->level == 2 ? 7 : 4;
			if (v > best) {
				best = v;
				found = e;
			}
		}
	}
	if (found == 0 || best == 0) {
		return 0;
	}
	if (*(int*) ((char*) entity + 0x194) >= 4) {
		if (best >= 10) {
			best = 10;
		}
	}
	else if (*(int*) ((char*) entity + 0x194) >= 3) {
		if (best >= 7) {
			best = 7;
		}
	}
	else if (best >= 4) {
		best = 4;
	}
	r = (unsigned short) gm_RandomMod(best);
	if (r < 4) {
		t = 2;
	}
	else {
		t = (r >= 7) + 3;
	}
	*(int*) (out + 4) = *(int*) (found + 1);
	*(int*) (out + 0xc) = r;
	*(int*) (out + 0x10) = t;
	out[0] = 7;
	return 0x46;
}

/* ADDRESS: GOLD 0x004abc60 */
/* ADDRESS: GOLDTL 0x004abd80 */
/* ADDRESS: GOLDDETL 0x0049a0c0 */
/* ADDRESS: GOLDDE 0x004abc60 */
int ai_RunTheater(char* actor, char* x)
{
	char msg[0xf8];

	gm_ModifyHealth(*(int*) (actor + 4), -*(int*) (x + 0x10));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0xa0;
	((HE_MESSAGE_HEADER*) msg)->owner_entity_id.s32 = *(int*) (actor + 4);
	((HE_MESSAGE_HEADER*) msg)->target_entity_id.s32 = *(int*) (x + 4);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
	msg[0x36] = 2;
	*(int*) (msg + 0x58) = *(int*) (x + 0xc);
	cm_SendCopyEntityData(msg);
	return 0x46;
}

/* ADDRESS: GOLD 0x004abd00 */
/* ADDRESS: GOLDTL 0x004abe20 */
/* ADDRESS: GOLDDETL 0x0049a160 */
/* ADDRESS: GOLDDE 0x004abd00 */
int ai_StartEhrerbietung(int action, unsigned short* entity, int busy, char* result)
{
	unsigned int lim;
	unsigned short id;
	int lvl;
	int n;
	int i;
	unsigned char* e;
	char* p;

	lvl = gm_CheckStatLevel(*entity, 0xe);
	lim = 0;
	if ((*((unsigned char*) entity + 0x1cc) & 0x20) != 0) {
		return 0;
	}
	if (*(int*) ((char*) entity + 0x194) < 2) {
		return 0;
	}
	if (action != 0x47 && action != 0) {
		return 0;
	}
	if (busy != 0 || lvl == 0 || *((unsigned char*) entity + 2) == 3) {
		return 0;
	}
	e = spiel_BuildingStateData.lpGebaeudeINST;
	for (i = 0; i < 0x100; i++, e += 0xa9) {
		if (e[0] != 0 && *(unsigned short*) (e + 0x27) == *entity &&
			((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[e[0]].category == 0x1f &&
			gm_ff_Objekt(*(int*) (e + 0x5d), 2, 6, 0, 0x276) != 0) {
			lim = 0xf00500;
			if (amt_SelectPlayerCsh(entity, 1, &lim, 0.0f, (unsigned short) gm_RandomMod(0x20) + 25.0f, &id) == 0) {
				return 0;
			}
			p = ((char*) spiel_ActorSlots.gm_EntitySlotTable) + id * 540;
			n = *(int*) ((char*) entity + 0x194);
			if (n >= 8) {
				n = 8;
			}
			n = (unsigned short) gm_RandomMod(n);
			if (n <= 2) {
				n = 2;
			}
			*(int*) (result + 4) = ((ENTITY_SLOT*) p)->entity_id.s32;
			*(int*) (result + 0x10) = n;
			*(int*) (result + 0xc) = 0;
			result[0] = 7;
			return 0x45;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004abe60 */
/* ADDRESS: GOLDTL 0x004abf80 */
/* ADDRESS: GOLDDETL 0x0049a2c0 */
/* ADDRESS: GOLDDE 0x004abe60 */
int ai_RunEhrerbietung(char* entity, char* action)
{
	unsigned short* p;

	p = (unsigned short*) gm_LookupEntityRecordById(*(int*) (action + 4));
	if (p == 0) {
		return 0;
	}
	cm_RequestChangeBits(*(int*) (entity + 4), 0x1cc, 4, 0x20, 0);
	gm_ModifyHealth(*(int*) (entity + 4), -*(int*) (action + 0x10));
	cm_RequestCopyEntityData(*(unsigned short*) entity, *p, *(int*) (action + 0x10) * 5, 1);
	return 0x47;
}

/* ADDRESS: GOLDTL 0x004abff0 */
/* ADDRESS: GOLDDETL 0x0049a330 */
/* ADDRESS: GOLDDE 0x004abed0 */
int ai_RegisterSocialMethods(char* read_profile)
{
	AM_METHOD method;

	{
		char* method_bytes;
		int method_size;

		method_size = sizeof(method);
		method_bytes = (char*) &method;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* destination = (char*) (method_bytes);
			int remaining = (int) (method_size);

			while (remaining-- > 0) {
				*destination++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, method_bytes           ; edi = destination
			mov ebx, method_size         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x44;
	strcpy(method.name, "Blutrache");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartBlutrache;
	method.run = ai_RunBlutrache;
	method.flags = 0x1c3;
	if (am_RegisterMethod(&method, read_profile) == 0) {
		return 0;
	}
	{
		char* method_bytes;
		int method_size;

		method_size = sizeof(method);
		method_bytes = (char*) &method;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* destination = (char*) (method_bytes);
			int remaining = (int) (method_size);

			while (remaining-- > 0) {
				*destination++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, method_bytes           ; edi = destination
			mov ebx, method_size         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x45;
	strcpy(method.name, "Verfluchen");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartVerfluchen;
	method.run = ai_RunVerfluchen;
	method.flags = 0x1c3;
	if (am_RegisterMethod(&method, read_profile) == 0) {
		return 0;
	}
	{
		char* method_bytes;
		int method_size;

		method_size = sizeof(method);
		method_bytes = (char*) &method;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* destination = (char*) (method_bytes);
			int remaining = (int) (method_size);

			while (remaining-- > 0) {
				*destination++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, method_bytes           ; edi = destination
			mov ebx, method_size         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x46;
	strcpy(method.name, "Theater");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartTheater;
	method.run = ai_RunTheater;
	method.flags = 1;
	if (am_RegisterMethod(&method, read_profile) == 0) {
		return 0;
	}
	{
		char* method_bytes;
		int method_size;

		method_size = sizeof(method);
		method_bytes = (char*) &method;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* destination = (char*) (method_bytes);
			int remaining = (int) (method_size);

			while (remaining-- > 0) {
				*destination++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, method_bytes           ; edi = destination
			mov ebx, method_size         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L4         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L4:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	method.type = 0x47;
	strcpy(method.name, "Ehrerbietung");
	method.score = amt_EvalDesireStd;
	method.start = ai_StartEhrerbietung;
	method.run = ai_RunEhrerbietung;
	method.flags = 3;
	return am_RegisterMethod(&method, read_profile) != 0;
}
