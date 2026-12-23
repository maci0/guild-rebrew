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
extern const float gm_CharacterSkillRanges[17][28];
extern char* txt_TextEntries[];
extern unsigned char g_slot_table[];

int gm_RandomMod(unsigned short n);
double gm_RandomFloat01(void);
char* gm_LookupEntityRecordById(int id);
short* gm_GetEntityTableEntry(char* rec);
void ahm_ResetEntityState(void* rec);
void ch_AssignHeadIcon(char* rec);
int gm_FindHeadIconIndex(char* name);
void amt_InitRulerEntity(int type, int a, int b, char* rec);

#define B(p, o) (*(unsigned char*) ((char*) (p) + (o)))
#define W(p, o) (*(unsigned short*) ((char*) (p) + (o)))
#define D(p, o) (*(int*) ((char*) (p) + (o)))
#define F(p, o) (*(float*) ((char*) (p) + (o)))

typedef struct {
	float value;  /* +0x0 */
	float factor; /* +0x4 */
	float target; /* +0x8 */
} CLIENT_SPIELER_SKILL;

typedef struct {
	unsigned short index;            /* +0x000 */
	unsigned char kind;              /* +0x002 */
	char pad_3;                      /* +0x003 */
	int id;                          /* +0x004 */
	unsigned char f_8;               /* +0x008 */
	unsigned char f_9;               /* +0x009 */
	unsigned short age;              /* +0x00a */
	unsigned char f_c;               /* +0x00c */
	unsigned char f_d;               /* +0x00d */
	char pad_e[2];                   /* +0x00e */
	float f_10;                      /* +0x010 */
	float f_14;                      /* +0x014 */
	float f_18;                      /* +0x018 */
	float f_1c;                      /* +0x01c */
	float f_20;                      /* +0x020 */
	char pad_24[0xc];                /* +0x024 */
	char first_name[0x10];           /* +0x030 */
	char surname[0x10];              /* +0x040 */
	char pad_50[0xc];                /* +0x050 */
	int family[8];                   /* +0x05c */
	char pad_7c[0xc];                /* +0x07c */
	CLIENT_SPIELER_SKILL skills[14]; /* +0x088 */
	char pad_130[0x34];              /* +0x130 */
	unsigned char f_164;             /* +0x164 */
	unsigned char f_165;             /* +0x165 */
	unsigned char f_166;             /* +0x166 */
	char pad_167[5];                 /* +0x167 */
	char* f_16c;                     /* +0x16c */
	char* f_170;                     /* +0x170 */
	char pad_174[0x18];              /* +0x174 */
	int f_18c;                       /* +0x18c */
	int f_190;                       /* +0x190 */
	int f_194;                       /* +0x194 */
	char pad_198[0x4c];              /* +0x198 */
	float f_1e4;                     /* +0x1e4 */
	int f_1e8;                       /* +0x1e8 */
	char pad_1ec[4];                 /* +0x1ec */
	int f_1f0;                       /* +0x1f0 */
	char icon[0x18];                 /* +0x1f4 */
	int f_20c;                       /* +0x20c */
	int f_210;                       /* +0x210 */
	char pad_214;                    /* +0x214 */
	unsigned char f_215;             /* +0x215 */
	unsigned char f_216;             /* +0x216 */
	unsigned char f_217;             /* +0x217 */
	unsigned char f_218;             /* +0x218 */
	char pad_219[3];                 /* +0x219 */
} CLIENT_SPIELER;

#define S(p) ((CLIENT_SPIELER*) (p))

/* Native Gold views; none allocate additional storage. */
#define CHARACTER_SKILL_RANGES ((int) gm_CharacterSkillRanges)
#define CHARACTER_CLASS_DEFAULT_KIND ((char*) gm_CharacterStatRecords + 5)
#define CHARACTER_ENTITIES gm_EntitySlotTable
#define CHARACTER_RELATIONS gm_EntityRelationMatrix
extern int gm_CurrentHumanFamilyCount;
extern int gm_DynastySequenceCounter;
#define CHARACTER_RELATION_FLAGS gm_RelationDeltaMatrix
#define CHARACTER_MALE_NAMES ((char**) ((char*) txt_TextEntries + 0xa9c))
#define CHARACTER_FEMALE_NAMES ((char**) ((char*) txt_TextEntries + 0xdb0))
#define CHARACTER_SURNAMES ((char**) ((char*) txt_TextEntries + 0xfb8))
#define CHARACTER_ACTIVE_COUNT gm_ActiveCharacterCount
#define CHARACTER_HUMAN_FAMILY_COUNT gm_CurrentHumanFamilyCount
#define CHARACTER_FAMILY_SEQUENCE gm_DynastySequenceCounter
#define CHARACTER_ID_FORMAT "----->SpID= %i playermode= %i"
#define CHARACTER_DEBUG_FORMAT "----->PlayerID= %i PlayerName= %s"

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
	int best_father;
	int best_mother;
	int idx;
	int count;
	int rnd;
	int n;
	char* father;
	int t;
	char* slot;
	char* mother;
	char* p;
	float weight;
	float age;
	float acc;
	float decay;
	float loss;

	for (idx = 0; idx < 0x300; idx++) {
		if (W((char*) CHARACTER_ENTITIES + idx * 0x21c, 0) == 0xffff) {
			break;
		}
	}
	if (idx == 0x300) {
		for (idx = 0; idx < 0x300; idx++) {
			if (B((char*) CHARACTER_ENTITIES + idx * 0x21c, 2) == 0xf) {
				break;
			}
		}
	}
	if (B((char*) CHARACTER_ENTITIES + idx * 0x21c, 2) == 0xf) {
		(CHARACTER_ACTIVE_COUNT)--;
	}
	if (idx == 0x300) {
		return -1;
	}
	memset(&S(CHARACTER_ENTITIES)[idx], 0, sizeof(CLIENT_SPIELER));
	S(CHARACTER_ENTITIES)[idx].index = 0xffff;
	S(CHARACTER_ENTITIES)[idx].id = -1;
	(CHARACTER_ACTIVE_COUNT)++;
	for (n = 0; n < 8; n++) {
		S(CHARACTER_ENTITIES)[idx].family[n] = -1;
	}
	slot = (char*) &S(CHARACTER_ENTITIES)[idx];
	S(slot)->index = idx;
	S(slot)->kind = type;
	S(slot)->f_170 = 0;
	S(slot)->f_16c = 0;
	S(slot)->f_1f0 = 0;
	S(slot)->f_210 = -1;
	S(slot)->f_215 = 0;
	S(slot)->f_216 = 0;
	S(slot)->f_217 = 0;
	S(slot)->f_218 = 1;
	sprintf(work, CHARACTER_ID_FORMAT, gm_NextEntityId, type);
	S(slot)->id = gm_NextEntityId;
	(gm_NextEntityId)++;
	S(slot)->f_1e4 = 1.0f;
	S(slot)->f_8 = 0x64;
	S(slot)->age = arg4;
	S(slot)->f_164 = arg6;
	S(slot)->f_166 = 0;
	S(slot)->f_165 = arg7;
	S(slot)->icon[0] = 0;
	S(slot)->f_190 = 4;
	S(slot)->f_194 = 0;
	S(slot)->f_d = 1;
	S(slot)->f_18c = -1;
	S(slot)->f_20c = -1;
	if (S(slot)->kind == 3 || S(slot)->kind == 0x10 || S(slot)->kind == 0x13) {
		S(slot)->f_1e8 = 1;
		S(slot)->f_d = 2;
	}
	if (S(slot)->kind == 0x10) {
		char* ent;

		ent = gm_PickUnusedPresetCharacter();
		S(slot)->kind = 3;
		if (ent != 0) {
			rnd = gm_RandomMod(8) & 0xffff;
			D(slot, 0x54) = 0x59a;
			D(slot, 0x1f0) = ((PRESET_CHARACTER_VIEW*) ent)->f_0;
			B(slot, 0x164) = ((PRESET_CHARACTER_VIEW*) ent)->f_d4;
			B(slot, 9) = ((PRESET_CHARACTER_VIEW*) ent)->f_d5;
			B(slot, 0xc) = ((PRESET_CHARACTER_VIEW*) ent)->f_d6;
			strcpy(slot + 0x30, ent + 4);
			strcpy(slot + 0x40, ent + 0x14);
			strcpy(S(slot)->icon, ent + 0xd7);
			memcpy(slot + 0x80, ent + 0x24, 5);
			memcpy(slot + 0x88, ent + 0x2c, 0xa8);
			F(slot, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
			D(slot, 0x18c) = gm_FindHeadIconIndex(ent + 0xd7) + 0x639;
			D(slot, 0x1c) = 0x447a0000;
			W(slot, 0x50) = (unsigned short) CHARACTER_FAMILY_SEQUENCE;
			(CHARACTER_FAMILY_SEQUENCE)++;
			F(slot, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
			D(slot, 0x20) = 0x41400000;
			F(slot, 0x10) =
				((double) (F(slot, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot, 0x1c) * 0.2)) & 0xffff) -
				 (double) (F(slot, 0x1c) * 0.1f));
			D(slot, 0x18) = D(slot, 0x1c);
			if (rnd < 2) {
				B(slot, 0x217) = 0x58;
			}
			else if (rnd < 4) {
				B(slot, 0x217) = 0x5c;
			}
			B(slot, 0x217) = rnd < 6 ? 0xc2 : 0x3c;
			age = (float) S(slot)->age;
			if (age > S(slot)->f_20) {
				loss = S(slot)->f_14;
				acc = S(slot)->f_1c;
				for (n = (int) (age - S(slot)->f_20); n > 0; n--) {
					acc = acc - loss + loss / acc;
				}
				if (!(acc > 1.0f)) {
					acc = 1.0f;
				}
				F(slot, 0x1c) = acc;
				return W(slot, 0);
			}
			return W(slot, 0);
		}
	}
	if (B(slot, 2) == 0x15 || B(slot, 2) == 0x16) {
		amt_InitRulerEntity(B(slot, 2), mother_id, arg4, slot);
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
	B(slot, 0xd) = B(slot, 0x166) != 0 ? 2 : 1;
	if (type != 6 && type != 7 && type < 0xa) {
		B(slot, 0x1b0) = (char) gm_RandomMod(8);
	}
	if (arg8 == 2) {
		arg8 = gm_RandomMod(arg8);
	}
	B(slot, 9) = (char) arg8;
	if (type < 4 || type == 0xb) {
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
	if (mother != 0 && father != 0) {
		double scale;

		B(slot, 0xd) = 1;
		if (B(mother, 2) != 6 && B(mother, 2) != 7 && B(mother, 2) != 5) {
			if (B(father, 2) != 6 && B(father, 2) != 7 && B(father, 2) != 5) {
				if (B(mother, 0xd) >= B(father, 0xd)) {
					B(slot, 0xc) = B(mother, 0xc);
					D(slot, 0x1d0) = D(mother, 0x1d0);
					B(slot, 0x217) = B(mother, 0x217);
				}
				else {
					B(slot, 0xc) = B(father, 0xc);
					D(slot, 0x1d0) = D(father, 0x1d0);
					B(slot, 0x217) = B(father, 0x217);
				}
			}
			else {
				B(slot, 0xc) = B(father, 0xc);
				D(slot, 0x1d0) = D(father, 0x1d0);
				B(slot, 0x217) = B(father, 0x217);
			}
		}
		else {
			B(slot, 0xc) = B(mother, 0xc);
			D(slot, 0x1d0) = D(mother, 0x1d0);
			B(slot, 0x217) = B(mother, 0x217);
		}
		for (n = 0; n < 0xe; n++) {
			float r;

			r = gm_RandomFloat01();
			S(slot)->skills[n].value = (float) (1.0 - r) * S(father)->skills[n].value + r * S(mother)->skills[n].value;
			F(slot, 0x90 + n * 0xc) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(slot, 0x8c + n * 0xc) = ((double) F(slot, 0x88 + n * 0xc) * 0.001);
		}
		scale = (gm_RandomFloat01() + 2.0) * 8.0;
		F(slot, 0x124) = (float) scale;
		F(slot, 0x128) = (float) (scale * 0.001);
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
					(char) ((float) ((float) (1.0 - weight) * B(father, 0x80 + n) + B(mother, 0x80 + n) * weight) *
							0.5f);
			}
		}
		D(slot, 0x60) = mother_id;
		D(slot, 0x64) = father_id;
		for (n = 3; n < 8; n++) {
			D(slot, 0x5c + n * 4) = -1;
		}
		for (n = 3; n < 8; n++) {
			if (D(mother, 0x5c + n * 4) == -1) {
				D(mother, 0x5c + n * 4) = D(slot, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(D(mother, 0x5c + n * 4)), 2) == 0xf) {
				D(mother, 0x5c + n * 4) = D(slot, 4);
				break;
			}
		}
		for (n = 3; n < 8; n++) {
			if (D(father, 0x5c + n * 4) == -1) {
				D(father, 0x5c + n * 4) = D(slot, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(D(father, 0x5c + n * 4)), 2) == 0xf) {
				D(father, 0x5c + n * 4) = D(slot, 4);
				break;
			}
		}
		D(slot, 0x7c) = 0;
		if (B(father, 2) != 6 && B(father, 2) != 7 && B(father, 2) != 5) {
			W(slot, 0x50) = W(mother, 0x50);
			B(slot, 0x58) = (char) (B(mother, 0x58) + 1);
			D(slot, 0x54) = D(mother, 0x54);
		}
		else {
			W(slot, 0x50) = W(father, 0x50);
			B(slot, 0x58) = (char) (B(father, 0x58) + 1);
			D(slot, 0x54) = D(father, 0x54);
		}
		D(slot, 0x1c) = 0x447a0000;
		F(slot, 0x14) = ((gm_RandomQuadratic() * 7.0f + 30.0f) * 0.6f + (F(father, 0x14) + F(mother, 0x14)) * 0.2);
		D(slot, 0x20) = 0x41400000;
		F(slot, 0x10) =
			((double) (F(slot, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot, 0x1c) * 0.2)) & 0xffff) -
			 (double) (F(slot, 0x1c) * 0.1f));
		D(slot, 0x18) = D(slot, 0x1c);
		for (n = 0; n < 0x300; n++) {
			CHARACTER_RELATIONS[n][W(slot, 0)] = gm_RandomMod(0x40) - 0x20;
			CHARACTER_RELATION_FLAGS[n][W(slot, 0)] = 0;
			CHARACTER_RELATIONS[W(slot, 0)][n] = gm_RandomMod(0x40) - 0x20;
			CHARACTER_RELATION_FLAGS[W(slot, 0)][n] = 0;
		}
		CHARACTER_RELATIONS[W(slot, 0)][W(mother, 0)] = 0x7f - gm_RandomMod(0x20);
		CHARACTER_RELATIONS[W(mother, 0)][W(slot, 0)] = 0x7f - gm_RandomMod(0x20);
		CHARACTER_RELATIONS[W(slot, 0)][W(father, 0)] = 0x7f - gm_RandomMod(0x20);
		CHARACTER_RELATIONS[W(father, 0)][W(slot, 0)] = 0x7f - gm_RandomMod(0x20);
		if (B(father, 2) != 6 && B(father, 2) != 7 && B(father, 2) != 5) {
			strcpy(S(slot)->surname, S(mother)->surname);
		}
		else {
			strcpy(S(slot)->surname, S(father)->surname);
		}
	}
	else {
		char* dst;

		B(slot, 0x164) = arg6;
		B(slot, 0x166) = 0;
		B(slot, 0x165) = arg7;
		n = gm_MapEntityStatRange(B(slot, 0x164));
		rnd = gm_RandomMod(8) & 0xffff;
		if (B(slot, 2) != 3) {
			if (n != 0xb && n != 0xc) {
				if (rnd < 3) {
					B(slot, 0x217) = 0x3e;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x56 : 0x4e;
				}
			}
			else {
				B(slot, 0x217) = rnd < 4 ? 0x4e : 0x56;
			}
		}
		else {
			if (n != 0xb && n != 0xc) {
				if (rnd < 3) {
					B(slot, 0x217) = 0x3c;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x5c : 0x58;
				}
			}
			else {
				if (rnd < 3) {
					B(slot, 0x217) = 0x58;
				}
				else {
					B(slot, 0x217) = rnd < 6 ? 0x5c : 0xc2;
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
			CHARACTER_RELATIONS[n][W(slot, 0)] = gm_RandomMod(0x40) - 0x20;
			CHARACTER_RELATION_FLAGS[n][W(slot, 0)] = 0;
			CHARACTER_RELATIONS[W(slot, 0)][n] = gm_RandomMod(0x40) - 0x20;
			CHARACTER_RELATION_FLAGS[W(slot, 0)][n] = 0;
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
		if (type != 6 && type != 7) {
			B(slot, 0xd) = B((char*) CHARACTER_CLASS_DEFAULT_KIND, B(slot, 0x164) * 6);
		}
		for (n = 0; n < 8; n++) {
			D(slot, 0x5c + n * 4) = -1;
		}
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
		if (type != 6 && type != 7 && type != 5) {
			if (type >= 0xa) {
				W(slot, 0x50) = 0x7fff;
			}
			else {
				W(slot, 0x50) = (unsigned short) CHARACTER_FAMILY_SEQUENCE;
				(CHARACTER_FAMILY_SEQUENCE)++;
			}
		}
		else {
			if (CHARACTER_HUMAN_FAMILY_COUNT >= 0x10) {
				return -1;
			}
			W(slot, 0x50) = (CHARACTER_HUMAN_FAMILY_COUNT | 0x8000);
			p = (char*) gm_GetEntityTableEntry(slot);
			if (p != 0) {
				D(p, 0x88) = 0xbf800000;
				W(p, 0) = W(slot, 0x50);
			}
			if (type == 7 || type == 5) {
				int id;

				for (id = 0x59a; id < 0x5a2; id++) {
					int used;

					used = 0;
					for (n = 0; n < 0x300; n++) {
						if (D((char*) CHARACTER_ENTITIES + n * 0x21c, 0x54) == id) {
							used = 1;
							break;
						}
					}
					if (!used) {
						D(slot, 0x54) = id;
						break;
					}
				}
			}
			CHARACTER_HUMAN_FAMILY_COUNT++;
		}
		D(slot, 0x1c) = 0x447a0000;
		F(slot, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
		D(slot, 0x20) = 0x41400000;
		F(slot, 0x10) =
			((double) (F(slot, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot, 0x1c) * 0.2)) & 0xffff) -
			 (double) (F(slot, 0x1c) * 0.1f));
		D(slot, 0x18) = D(slot, 0x1c);
		strncpy(slot + 0x40, CHARACTER_SURNAMES[gm_RandomMod(0x95) & 0xffff], 0xf);
	}
	if (B(slot, 9) == 0) {
		strncpy(slot + 0x30, CHARACTER_MALE_NAMES[gm_RandomMod(0xbf) & 0xffff], 0xf);
	}
	else {
		strncpy(slot + 0x30, CHARACTER_FEMALE_NAMES[gm_RandomMod(0x70) & 0xffff], 0xf);
	}
	age = (float) S(slot)->age;
	if (age > S(slot)->f_20) {
		D(&acc, 0) = D(slot, 0x14);
		decay = S(slot)->f_1c;
		for (n = (int) (age - S(slot)->f_20); n > 0; n--) {
			decay = decay - acc + acc / decay;
		}
		if (!(decay > 1.0f)) {
			decay = 1.0f;
		}
		F(slot, 0x1c) = decay;
	}
	ch_AssignHeadIcon(slot);
	memset(slot + 0x1b4, 0, 0x10);
	ahm_ResetEntityState(slot);
	if (B(slot, 2) == 3 || B(slot, 2) == 4 || B(slot, 2) == 2 || B(slot, 2) == 0x13) {
		rnd = gm_RandomMod(3) & 0xffff;
		p = slot + 0x82 + rnd;
		*p = *p + 0x2a;
	}
	sprintf(work, CHARACTER_DEBUG_FORMAT, gm_NextEntityId, slot + 0x30);
	return idx;
}
