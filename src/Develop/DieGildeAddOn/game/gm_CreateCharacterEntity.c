#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "character_stat_record.h"

#include <stdio.h>
#include <string.h>
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/game/preset_character.h"
#include "Develop/rebrew_globals.h"
#include "Develop/rebrew_types.h"
extern void ch_AssignHeadIcon(char*);
extern char* txt_TextEntries[];
extern unsigned char g_slot_table[];

int gm_RandomMod(unsigned short n);
double gm_RandomFloat01(void);
char* gm_LookupEntityRecordById(int id);
short* gm_GetEntityTableEntry(char* rec);
void ahm_ResetEntityState(void* rec);
int gm_FindHeadIconIndex(char* name);
void amt_InitRulerEntity(int type, int a, int b, char* rec);

#define B(p, o) (*(unsigned char*) ((char*) (p) + (o)))
#define W(p, o) (*(unsigned short*) ((char*) (p) + (o)))
#define D(p, o) (*(int*) ((char*) (p) + (o)))
#define F(p, o) (*(float*) ((char*) (p) + (o)))

/* Native Gold views; none allocate additional storage. */
#define CHARACTER_SKILL_RANGES 0x5ee160
#define CHARACTER_CLASS_DEFAULT_KIND ((char*) gm_CharacterStatRecords + 5)
#define CHARACTER_ENTITIES g_slot_table
#define CHARACTER_TYPE_BYTES (g_slot_table + 2)
#define CHARACTER_ICON_FIELDS (g_slot_table + 0x54)
#define CHARACTER_ICON_FIELDS_END (g_slot_table + 0x65454)
#define CHARACTER_RELATIONS ((char*) gm_EntityRelationMatrix)
extern int gm_CurrentHumanFamilyCount;
extern int gm_DynastySequenceCounter;
#define CHARACTER_RELATION_FLAGS ((char*) gm_RelationDeltaMatrix)
#define CHARACTER_MALE_NAMES ((int) txt_TextEntries + 0xa9c)
#define CHARACTER_FEMALE_NAMES ((int) txt_TextEntries + 0xdb0)
#define CHARACTER_SURNAMES ((int) txt_TextEntries + 0xfb8)
#define CHARACTER_ACTIVE_COUNT gm_ActiveCharacterCount
#define CHARACTER_HUMAN_FAMILY_COUNT gm_CurrentHumanFamilyCount
#define CHARACTER_FAMILY_SEQUENCE gm_DynastySequenceCounter
#define CHARACTER_ASSIGN_HEAD_ICON ((void (*)(char*)) ch_AssignHeadIcon)
#define CHARACTER_ID_FORMAT "----->SpID= %i playermode= %i"
#define CHARACTER_DEBUG_FORMAT "----->PlayerID= %i PlayerName= %s"

extern void ch_AssignHeadIcon(char*);
/* Inferred name; native Gold character entity allocation and inheritance. */
/* ADDRESS: GOLD 0x00507690 */
/* ADDRESS: GOLDDE 0x00507690 */
unsigned short gm_AllocClientSpieler(
	int type,
	int mother_id,
	int father_id,
	int arg4,
	char* location,
	int arg6,
	int arg7,
	int arg8
)
{
	char work[0x400];
	int iv;
	int best_father;
	int best_mother;
	int idx;
	int rnd;
	int n;
	char* mother;
	int t;
	char* slot;
	char* father;
	char* p;
	float weight;

	idx = 0;
	p = (char*) gm_EntitySlotTable;
	for (; (int) p < (int) ((int) g_entity_base); p += 0x21c, idx++) {
		if (W(p, 0) == 0xffff) {
			break;
		}
	}
	if (idx == 0x300) {
		p = (char*) ((char*) gm_EntitySlotTable + 0x2);
		idx = 0;
		for (; (int) p < (int) ((int) g_entity_base + 0x2); p += 0x21c, idx++) {
			if (B(p, 0) == 0xf) {
				break;
			}
		}
	}
	if (B((char*) ((char*) gm_EntitySlotTable + 0x2) + idx * 0x21c, 0) == 0xf) {
		(CHARACTER_ACTIVE_COUNT)--;
	}
	if (idx == 0x300) {
		return -1;
	}
	slot = (char*) CHARACTER_ENTITIES + idx * 0x21c;
	iv = type;
	memset(slot, 0, 0x21c);
	D((char*) CHARACTER_ENTITIES + idx * 0x21c, 4) = -1;
	W((char*) CHARACTER_ENTITIES + idx * 0x21c, 0) = 0xffff;
	(CHARACTER_ACTIVE_COUNT)++;
	memset(slot + 0x5c, 0xff, 0x20);
	W((char*) CHARACTER_ENTITIES + idx * 0x21c, 0) = idx;
	B(slot, 2) = iv;
	D(slot, 0x170) = 0;
	D(slot, 0x16c) = 0;
	D(slot, 0x1f0) = 0;
	D(slot, 0x210) = -1;
	B(slot, 0x215) = 0;
	B(slot, 0x216) = 0;
	B(slot, 0x217) = 0;
	B(slot, 0x218) = 1;
	sprintf(work, (char*) CHARACTER_ID_FORMAT, gm_NextEntityId, iv);
	D(slot, 4) = gm_NextEntityId;
	(gm_NextEntityId)++;
	B(slot, 0x165) = arg7;
	D(slot, 0x18c) = -1;
	D(slot, 0x20c) = -1;
	B(slot, 0x164) = arg6;
	D(slot, 0x1e4) = 0x3f800000;
	B(slot, 8) = 0x64;
	W(slot, 0xa) = arg4;
	B(slot, 0x166) = 0;
	D(slot, 0x190) = 4;
	B(slot, 0xd) = 1;
	B(slot, 0x1f4) = 0;
	D(slot, 0x194) = 0;
	if (B(slot, 2) == 3 || B(slot, 2) == 0x10 || B(slot, 2) == 0x13) {
		D(slot, 0x1e8) = 1;
		B(slot, 0xd) = 2;
	}
	if (B(slot, 2) == 0x10) {
		char* ent;

		ent = gm_PickUnusedPresetCharacter();
		B(slot, 2) = 3;
		if (ent != 0) {
			rnd = gm_RandomMod(8) & 0xffff;
			D(slot, 0x54) = 0x59a;
			D(slot, 0x1f0) = ((PRESET_CHARACTER_VIEW*) ent)->f_0;
			B(slot, 0x164) = ((PRESET_CHARACTER_VIEW*) ent)->f_d4;
			B(slot, 9) = ((PRESET_CHARACTER_VIEW*) ent)->f_d5;
			B(slot, 0xc) = ((PRESET_CHARACTER_VIEW*) ent)->f_d6;
			strcpy(slot + 0x30, ent + 4);
			strcpy(slot + 0x40, ent + 0x14);
			strcpy(slot + 0x1f4, ent + 0xd7);
			D(slot, 0x80) = ((PRESET_CHARACTER_VIEW*) ent)->f_24;
			B(slot, 0x84) = ((PRESET_CHARACTER_VIEW*) ent)->f_28;
			memcpy(slot + 0x88, ent + 0x2c, 0xa8);
			F(slot, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
			D(slot, 0x18c) = gm_FindHeadIconIndex(ent + 0xd7) + 0x639;
			D(slot, 0x1c) = 0x447a0000;
			W(slot, 0x50) = CHARACTER_FAMILY_SEQUENCE;
			(CHARACTER_FAMILY_SEQUENCE)++;
			F(slot, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
			D(slot, 0x20) = 0x41400000;
			D(slot, 0x18) = D(slot, 0x1c);
			F(slot, 0x10) =
				((double) (F(slot, 0x1c) * 0.33f) +
				 (double) (unsigned short) gm_RandomMod((int) (F(slot, 0x1c) * 0.2)) - (double) (F(slot, 0x1c) * 0.1f));
			if (rnd < 2) {
				B(slot, 0x217) = 0x58;
			}
			else if (rnd < 4) {
				B(slot, 0x217) = 0x5c;
			}
			B(slot, 0x217) = rnd < 6 ? 0xc2 : 0x3c;
			if ((float) W(slot, 0xa) > F(slot, 0x20)) {
				float acc;
				float decay;
				float term;

				decay = F(slot, 0x1c);
				acc = F(slot, 0x14);
				n = (int) ((float) W(slot, 0xa) - F(slot, 0x20));
				for (; n > 0; n--) {
					term = acc / decay;
					decay = decay - acc + term;
				}
				if (!(decay > 1.0f)) {
					decay = 1.0f;
				}
				F(slot, 0x1c) = decay;
				return W(slot, 0);
			}
			return W(slot, 0);
		}
	}
	if (B(slot, 2) == 0x15 || B(slot, 2) == 0x16) {
		amt_InitRulerEntity(B(slot, 2) & 0xff, mother_id, arg4, slot);
		return W(slot, 0);
	}
	if (location != 0) {
		unsigned char* type_entry;

		type_entry = &((BUILDING_PROTOTYPE*) g_entity_type_table)[B(location, 0)].category;
		if (*type_entry != 1) {
			if (*type_entry > 3 && *type_entry < 0x17 && *type_entry != 0xa && *type_entry != 0xf &&
				*type_entry != 0x11) {
				D(slot, 0x16c) = (int) location;
			}
		}
		else {
			D(slot, 0x170) = (int) location;
		}
	}
	B(slot, 0xd) = (B(slot, 0x166) != 0) + 1;
	if (iv != 6 && iv != 7 && iv < 0xa) {
		B(slot, 0x1b0) = (char) gm_RandomMod(8);
	}
	if (arg8 == 2) {
		B(slot, 9) = (char) gm_RandomMod(arg8);
	}
	else {
		B(slot, 9) = (char) arg8;
	}
	if (iv < 4 || iv == 0xb) {
		if (arg7 != 0) {
			t = gm_EntityClassCheck(arg7);
			if (t != 2) {
				B(slot, 9) = (char) t;
			}
		}
		else if (arg6 != 0) {
			t = gm_IsInRange(arg6);
			if (t != 2) {
				B(slot, 9) = (char) t;
			}
		}
	}
	D(slot, 0x54) = 0x59a;
	if (gm_AllEntitiesControllable) {
		D(slot, 0x194) = 0xa;
		D(slot, 0x190) = 0xa;
	}
	mother = gm_LookupEntityRecordById(mother_id);
	father = gm_LookupEntityRecordById(father_id);
	if (mother == 0 || father == 0) {
		char* dst;

		B(slot, 0x164) = arg6;
		B(slot, 0x166) = 0;
		B(slot, 0x165) = arg7;
		n = gm_MapEntityStatRange(arg6 & 0xff);
		rnd = gm_RandomMod(8) & 0xffff;
		if (B(slot, 2) != 3) {
			if (n == 0xb || n == 0xc) {
				B(slot, 0x217) = rnd < 4 ? 0x4e : 0x56;
			}
			else {
				if (rnd < 3) {
					B(slot, 0x217) = 0x3e;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x56 : 0x4e;
				}
			}
		}
		else {
			if (n == 0xb || n == 0xc) {
				if (rnd < 3) {
					B(slot, 0x217) = 0x58;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x5c : 0xc2;
				}
			}
			else {
				if (rnd < 3) {
					B(slot, 0x217) = 0x3c;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x5c : 0x58;
				}
			}
		}
		dst = slot + 0x88;
		p = (char*) CHARACTER_SKILL_RANGES + n * 0x70;
		for (n = 0xe; n != 0; n--) {
			F(dst, 0) = (gm_RandomFloat01() * (double) (F(p, 4) - F(p, 0)) + F(p, 0));
			F(dst, 8) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(dst, 4) = ((double) F(dst, 0) * 0.001);
			p += 8;
			dst += 0xc;
		}
		F(slot, 0x124) = ((gm_RandomFloat01() + 2.0) * 8.0);
		F(slot, 0x128) = ((double) F(slot, 0x124) * 0.001);
		for (n = 0; n < 0x300; n++) {
			B((char*) CHARACTER_RELATIONS + W(slot, 0) + n * 0x300, 0) = (char) (gm_RandomMod(0x40) - 0x20);
			B((char*) CHARACTER_RELATION_FLAGS + W(slot, 0) + n * 0x300, 0) = 0;
			B((char*) CHARACTER_RELATIONS + ((W(slot, 0) * 3) << 8) + n, 0) = (char) (gm_RandomMod(0x40) - 0x20);
			B((char*) CHARACTER_RELATION_FLAGS + ((W(slot, 0) * 3) << 8) + n, 0) = 0;
		}
		B(slot, 0xc) = (char) gm_RandomMod(2);
		F(slot, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
		if (arg7 != 0 && arg6 == 0) {
			for (n = 0; n < 5; n++) {
				B(slot, 0x80 + n) = gm_RandomStatModifier(B((char*) gm_CategoryStatTemplates + B(slot, 0x165) * 6, n));
			}
		}
		else {
			for (n = 0; n < 5; n++) {
				B(slot, 0x80 + n) = gm_RandomStatModifier(B((char*) gm_CharacterStatRecords + B(slot, 0x164) * 6, n));
			}
		}
		if (iv != 6 && iv != 7) {
			B(slot, 0xd) = B((char*) CHARACTER_CLASS_DEFAULT_KIND, B(slot, 0x164) * 6);
		}
		memset(slot + 0x5c, 0xff, 0x20);
		D(slot, 0x64) = father_id;
		B(slot, 0x58) = 1;
		if (father != 0) {
			B(slot, 0x58) = (char) (B(father, 0x58) + 1);
			for (n = 3; n < 8; n++) {
				if (D(father, 0x5c + n * 4) == -1) {
					D(father, 0x5c + n * 4) = D(slot, 4);
					break;
				}
			}
		}
		if (iv == 6 || iv == 7 || iv == 5) {
			int count;

			count = CHARACTER_HUMAN_FAMILY_COUNT;
			if (count >= 0x10) {
				return -1;
			}
			W(slot, 0x50) = (count | 0x8000);
			p = (char*) gm_GetEntityTableEntry(slot);
			if (p != 0) {
				D(p, 0x88) = 0xbf800000;
				W(p, 0) = *(unsigned short*) (slot + 0x50);
			}
			if (type == 7 || type == 5) {
				int id;

				for (id = 0x59a; id < 0x5a2; id++) {
					char* q;

					q = (char*) ((char*) gm_EntitySlotTable + 0x54);
					while ((int) q < (int) ((int) g_entity_base + 0x54)) {
						if (D(q, 0) == id) {
							break;
						}
						q += 0x21c;
					}
					if (q >= (char*) ((char*) g_entity_base + 0x54)) {
						D(slot, 0x54) = id;
						break;
					}
				}
			}
			CHARACTER_HUMAN_FAMILY_COUNT++;
		}
		else if (iv >= 0xa) {
			W(slot, 0x50) = 0x7fff;
		}
		else {
			W(slot, 0x50) = CHARACTER_FAMILY_SEQUENCE;
			(CHARACTER_FAMILY_SEQUENCE)++;
		}
		D(slot, 0x1c) = 0x447a0000;
		D(slot, 0x20) = 0x41400000;
		F(slot, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
		D(slot, 0x18) = D(slot, 0x1c);
		F(slot, 0x10) =
			((double) (F(slot, 0x1c) * 0.33f) + (double) (unsigned short) gm_RandomMod((int) (F(slot, 0x1c) * 0.2)) -
			 (double) (F(slot, 0x1c) * 0.1f));
		strncpy(slot + 0x40, *(char**) ((char*) CHARACTER_SURNAMES + (gm_RandomMod(0x95) & 0xffff) * 4), 0xf);
	}
	else {

		B(slot, 0xd) = 1;
		if (B(mother, 2) == 6 || B(mother, 2) == 7 || B(mother, 2) == 5) {
			B(slot, 0xc) = B(mother, 0xc);
			D(slot, 0x1d0) = D(mother, 0x1d0);
			B(slot, 0x217) = B(mother, 0x217);
		}
		else if (B(father, 2) == 6 || B(father, 2) == 7 || B(father, 2) == 5) {
			B(slot, 0xc) = B(father, 0xc);
			D(slot, 0x1d0) = D(father, 0x1d0);
			B(slot, 0x217) = B(father, 0x217);
		}
		else if (B(mother, 0xd) >= B(father, 0xd)) {
			B(slot, 0xc) = B(mother, 0xc);
			D(slot, 0x1d0) = D(mother, 0x1d0);
			B(slot, 0x217) = B(mother, 0x217);
		}
		else {
			B(slot, 0xc) = B(father, 0xc);
			D(slot, 0x1d0) = D(father, 0x1d0);
			B(slot, 0x217) = B(father, 0x217);
		}
		for (n = 0; n < 0xe; n++) {
			double r;
			double inv;

			r = gm_RandomFloat01();
			inv = 1.0 - r;
			F(slot, 0x88 + n * 0xc) = (inv * F(father, 0x88 + n * 0xc) + r * F(mother, 0x88 + n * 0xc));
			F(slot, 0x88 + n * 0xc + 8) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(slot, 0x88 + n * 0xc + 4) = ((double) F(slot, 0x88 + n * 0xc) * 0.001);
		}
		F(slot, 0x124) = ((gm_RandomFloat01() + 2.0) * 8.0);
		F(slot, 0x128) = ((double) F(slot, 0x124) * 0.001);
		best_mother = 0;
		best_father = 0;
		for (n = 1; n < 5; n++) {
			if (B(mother, 0x80 + n) > B(mother, 0x80 + best_mother)) {
				best_mother = n;
			}
			if (B(father, 0x80 + n) > B(father, 0x80 + best_father)) {
				best_father = n;
			}
		}
		for (n = 0; n < 5; n++) {
			weight = gm_RandomFloat01();
			if (n == best_father) {
				B(slot, 0x80 + n) = (char) (B(father, 0x80 + n) * 0.5f);
			}
			else if (n == best_mother) {
				B(slot, 0x80 + n) = (char) (B(mother, 0x80 + n) * 0.5f);
			}
			else {
				B(slot, 0x80 + n) =
					(char) ((float) ((1.0 - weight) * B(father, 0x80 + n) + B(mother, 0x80 + n) * weight) * 0.5f);
			}
		}
		D(slot, 0x60) = mother_id;
		D(slot, 0x64) = father_id;
		for (n = 3; n < 8; n++) {
			D(slot, 0x5c + n * 4) = -1;
		}
		for (n = 3; n < 8; n++) {
			int ref;

			ref = D(mother, 0x5c + n * 4);
			if (ref == -1) {
				D(mother, 0x5c + n * 4) = D(slot, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(ref), 2) == 0xf) {
				D(mother, 0x5c + n * 4) = D(slot, 4);
				break;
			}
		}
		for (n = 3; n < 8; n++) {
			int ref;

			ref = D(father, 0x5c + n * 4);
			if (ref == -1) {
				D(father, 0x5c + n * 4) = D(slot, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(ref), 2) == 0xf) {
				D(father, 0x5c + n * 4) = D(slot, 4);
				break;
			}
		}
		D(slot, 0x7c) = 0;
		if (B(father, 2) == 6 || B(father, 2) == 7 || B(father, 2) == 5) {
			W(slot, 0x50) = W(father, 0x50);
			B(slot, 0x58) = (char) (B(father, 0x58) + 1);
			D(slot, 0x54) = D(father, 0x54);
		}
		else {
			W(slot, 0x50) = W(mother, 0x50);
			B(slot, 0x58) = (char) (B(mother, 0x58) + 1);
			D(slot, 0x54) = D(mother, 0x54);
		}
		D(slot, 0x1c) = 0x447a0000;
		D(slot, 0x20) = 0x41400000;
		F(slot, 0x14) = ((gm_RandomQuadratic() * 7.0f + 30.0f) * 0.6f + (F(father, 0x14) + F(mother, 0x14)) * 0.2);
		D(slot, 0x18) = D(slot, 0x1c);
		F(slot, 0x10) =
			((double) (F(slot, 0x1c) * 0.33f) + (double) (unsigned short) gm_RandomMod((int) (F(slot, 0x1c) * 0.2)) -
			 (double) (F(slot, 0x1c) * 0.1f));
		for (n = 0; n < 0x300; n++) {
			B((char*) CHARACTER_RELATIONS + W(slot, 0) + n * 0x300, 0) = (char) (gm_RandomMod(0x40) - 0x20);
			B((char*) CHARACTER_RELATION_FLAGS + W(slot, 0) + n * 0x300, 0) = 0;
			B((char*) CHARACTER_RELATIONS + ((W(slot, 0) * 3) << 8) + n, 0) = (char) (gm_RandomMod(0x40) - 0x20);
			B((char*) CHARACTER_RELATION_FLAGS + ((W(slot, 0) * 3) << 8) + n, 0) = 0;
		}
		B((char*) CHARACTER_RELATIONS + ((W(slot, 0) * 3) << 8) + W(father, 0), 0) = (char) (0x7f - gm_RandomMod(0x20));
		B((char*) CHARACTER_RELATIONS + ((W(mother, 0) * 3) << 8) + W(slot, 0), 0) = (char) (0x7f - gm_RandomMod(0x20));
		B((char*) CHARACTER_RELATIONS + ((W(slot, 0) * 3) << 8) + W(mother, 0), 0) = (char) (0x7f - gm_RandomMod(0x20));
		B((char*) CHARACTER_RELATIONS + ((W(father, 0) * 3) << 8) + W(slot, 0), 0) = (char) (0x7f - gm_RandomMod(0x20));
		if (B(father, 2) != 6 && B(father, 2) != 7 && B(father, 2) != 5) {
			strcpy(slot + 0x40, mother + 0x40);
		}
		else {
			strcpy(slot + 0x40, father + 0x40);
		}
	}
	if (B(slot, 9) == 0) {
		strncpy(slot + 0x30, *(char**) ((char*) CHARACTER_MALE_NAMES + (gm_RandomMod(0xbf) & 0xffff) * 4), 0xf);
	}
	else {
		strncpy(slot + 0x30, *(char**) ((char*) CHARACTER_FEMALE_NAMES + (gm_RandomMod(0x70) & 0xffff) * 4), 0xf);
	}
	if ((float) W(slot, 0xa) > F(slot, 0x20)) {
		float acc;
		float decay;

		decay = F(slot, 0x1c);
		acc = F(slot, 0x14);
		n = (int) ((float) W(slot, 0xa) - F(slot, 0x20));
		for (; n > 0; n--) {
			decay = decay - acc + acc / decay;
		}
		if (!(decay > 1.0f)) {
			decay = 1.0f;
		}
		F(slot, 0x1c) = decay;
	}
	ch_AssignHeadIcon(slot);
	D(slot, 0x1b4) = 0;
	D(slot, 0x1b8) = 0;
	D(slot, 0x1bc) = 0;
	D(slot, 0x1c0) = 0;
	ahm_ResetEntityState(slot);
	if (B(slot, 2) == 3 || B(slot, 2) == 4 || B(slot, 2) == 2 || B(slot, 2) == 0x13) {
		rnd = gm_RandomMod(3) & 0xffff;
		p = slot + 0x82 + rnd;
		B(p, 0) = (char) (B(p, 0) + 0x2a);
	}
	sprintf(work, (char*) CHARACTER_DEBUG_FORMAT, gm_NextEntityId, slot + 0x30);
	return idx;
}
