/* clang-format off */
#include "character_stat_record.h"
#include <string.h>
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/preset_character.h"
/* clang-format on */
typedef struct {
	unsigned char kind;
	char rest[0x24c];
} SpawnBuilding;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */
extern int gm_CurrentHumanFamilyCount;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern const float gm_CharacterSkillRanges[17][28];
/* clang-format on */
extern int g_773d68;
extern char gm_RelationDeltaMatrix[0x300][0x300];
#include "Develop/Units/vfs/txt_text_ids.h"

int gm_RandomMod(unsigned short anzahl);
double gm_RandomFloat01(void);
char* gm_LookupEntityRecordById(int id);
short* gm_GetEntityTableEntry(char* rec);
void ahm_ResetEntityState(void* rec);
void ch_AssignHeadIcon(char* rec);
int gm_FindHeadIconIndex(char* name);
void amt_InitRulerEntity(int type, int a, int b, char* rec);

#define B(zeiger, o) (*(unsigned char*) ((char*) (zeiger) + (o)))
#define W(zeiger, o) (*(unsigned short*) ((char*) (zeiger) + (o)))
#define D(zeiger, o) (*(int*) ((char*) (zeiger) + (o)))
#define F(zeiger, o) (*(float*) ((char*) (zeiger) + (o)))

typedef struct {
	float wert;   /* +0x0 */
	float faktor; /* +0x4 */
	float ziel;   /* +0x8 */
} CLIENT_SPIELER_WERT;

typedef struct {
	unsigned short index;          /* +0x000 */
	unsigned char art;             /* +0x002 */
	char pad_3;                    /* +0x003 */
	int nummer;                    /* +0x004 */
	unsigned char f_8;             /* +0x008 */
	unsigned char f_9;             /* +0x009 */
	unsigned short alter;          /* +0x00a */
	unsigned char f_c;             /* +0x00c */
	unsigned char f_d;             /* +0x00d */
	char pad_e[2];                 /* +0x00e */
	float f_10;                    /* +0x010 */
	float f_14;                    /* +0x014 */
	float f_18;                    /* +0x018 */
	float f_1c;                    /* +0x01c */
	float f_20;                    /* +0x020 */
	char pad_24[0xc];              /* +0x024 */
	char vorname[0x10];            /* +0x030 */
	char nachname[0x10];           /* +0x040 */
	char pad_50[0xc];              /* +0x050 */
	int familie[8];                /* +0x05c */
	char pad_7c[0xc];              /* +0x07c */
	CLIENT_SPIELER_WERT werte[14]; /* +0x088 */
	char pad_130[0x34];            /* +0x130 */
	unsigned char f_164;           /* +0x164 */
	unsigned char f_165;           /* +0x165 */
	unsigned char f_166;           /* +0x166 */
	char pad_167[5];               /* +0x167 */
	char* f_16c;                   /* +0x16c */
	char* f_170;                   /* +0x170 */
	char pad_174[0x18];            /* +0x174 */
	int f_18c;                     /* +0x18c */
	int f_190;                     /* +0x190 */
	int f_194;                     /* +0x194 */
	char pad_198[0x4c];            /* +0x198 */
	float f_1e4;                   /* +0x1e4 */
	int f_1e8;                     /* +0x1e8 */
	char pad_1ec[4];               /* +0x1ec */
	int f_1f0;                     /* +0x1f0 */
	char bild[0x18];               /* +0x1f4 */
	int f_20c;                     /* +0x20c */
	int f_210;                     /* +0x210 */
	char pad_214;                  /* +0x214 */
	unsigned char f_215;           /* +0x215 */
	unsigned char f_216;           /* +0x216 */
	unsigned char f_217;           /* +0x217 */
	unsigned char f_218;           /* +0x218 */
	char pad_219[3];               /* +0x219 */
} CLIENT_SPIELER;

#define S(zeiger) ((CLIENT_SPIELER*) (zeiger))

extern int gm_ActiveCharacterCount;
/* ADDRESS: GOLDTL 0x0050a7e0 */
/* ADDRESS: GOLDDETL 0x004f5860 */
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
#if defined(REBREW_GOLDDETL)
#define GM_ALLOC_VA_665408 ((int) gm_CharacterSkillRanges)
#define GM_ALLOC_VA_69939D ((int) gm_CharacterStatRecords + 0x5)
#define GM_ALLOC_VA_6999D8 ((int) "----->PlayerID= %i PlayerName= %s")
#define GM_ALLOC_VA_6999FC ((int) "----->SpID= %i playermode= %i")
#define GM_ALLOC_VA_7F4CA0 ((int) gm_EntitySlotTable)
#define GM_ALLOC_VA_869480 ((char (*)[0x300]) gm_EntityRelationMatrix)
#define GM_ALLOC_VA_90E0A0 ((char (*)[0x300]) gm_RelationDeltaMatrix)
#define GM_ALLOC_VA_14A5DBC ((char**) ((char*) txt_TextEntries + 0xa9c))
#define GM_ALLOC_VA_14A60D0 ((char**) ((char*) txt_TextEntries + 0xdb0))
#define GM_ALLOC_VA_14A62D8 ((char**) ((char*) txt_TextEntries + 0xfb8))
#define gm_EntityCount (gm_ActiveCharacterCount)
#define gm_NextEntityId (gm_NextEntityId)
#define lpGebaeudePROT (lpGebaeudePROT)
#define gm_AllEntitiesControllable (gm_AllEntitiesControllable)
#else
#define GM_ALLOC_VA_665408 ((int) gm_CharacterSkillRanges)
#define GM_ALLOC_VA_69939D ((char*) gm_CharacterStatRecords + 5)
#define GM_ALLOC_VA_6999D8 ((int) "----->PlayerID= %i PlayerName= %s")
#define GM_ALLOC_VA_6999FC ((int) "----->SpID= %i playermode= %i")
#define GM_ALLOC_VA_7F4CA0 gm_EntitySlotTable
#define GM_ALLOC_VA_869480 gm_EntityRelationMatrix
#define GM_ALLOC_VA_90E0A0 gm_RelationDeltaMatrix
#define GM_ALLOC_VA_14A5DBC (&txt_TextEntries[679])
#define GM_ALLOC_VA_14A60D0 (&txt_TextEntries[TXT_FEMALE_NAMES])
#define GM_ALLOC_VA_14A62D8 (&txt_TextEntries[1006])
#endif
	char arbeits_buf[0x400];
	int bester_vater;
	int beste_mutter;
	int index;
	int zaehler;
	int zufall;
	int anzahl;
	char* vater;
	int zwischen;
	char* slot_zeiger;
	char* mutter;
	char* zeiger;
	float gewicht;
	float alter;
	float akkumulator;
	float decay;
	float abzug;

	for (index = 0; index < 0x300; index++) {
		if (W((char*) GM_ALLOC_VA_7F4CA0 + index * 0x21c, 0) == 0xffff) {
			break;
		}
	}
	if (index == 0x300) {
		for (index = 0; index < 0x300; index++) {
			if (B((char*) GM_ALLOC_VA_7F4CA0 + index * 0x21c, 2) == 0xf) {
				break;
			}
		}
	}
	if (B((char*) GM_ALLOC_VA_7F4CA0 + index * 0x21c, 2) == 0xf) {
		(gm_EntityCount)--;
	}
	if (index == 0x300) {
		return -1;
	}
	memset(&S(GM_ALLOC_VA_7F4CA0)[index], 0, sizeof(CLIENT_SPIELER));
	S(GM_ALLOC_VA_7F4CA0)[index].index = 0xffff;
	S(GM_ALLOC_VA_7F4CA0)[index].nummer = -1;
	(gm_EntityCount)++;
	for (anzahl = 0; anzahl < 8; anzahl++) {
		S(GM_ALLOC_VA_7F4CA0)[index].familie[anzahl] = -1;
	}
	slot_zeiger = (char*) &S(GM_ALLOC_VA_7F4CA0)[index];
	S(slot_zeiger)->index = index;
	S(slot_zeiger)->art = type;
	S(slot_zeiger)->f_170 = 0;
	S(slot_zeiger)->f_16c = 0;
	S(slot_zeiger)->f_1f0 = 0;
	S(slot_zeiger)->f_210 = -1;
	S(slot_zeiger)->f_215 = 0;
	S(slot_zeiger)->f_216 = 0;
	S(slot_zeiger)->f_217 = 0;
	S(slot_zeiger)->f_218 = 1;
	sprintf(arbeits_buf, (char*) GM_ALLOC_VA_6999FC, gm_NextEntityId, type);
	S(slot_zeiger)->nummer = gm_NextEntityId;
	(gm_NextEntityId)++;
	S(slot_zeiger)->f_1e4 = 1.0f;
	S(slot_zeiger)->f_8 = 0x64;
	S(slot_zeiger)->alter = arg4;
	S(slot_zeiger)->f_164 = arg6;
	S(slot_zeiger)->f_166 = 0;
	S(slot_zeiger)->f_165 = arg7;
	S(slot_zeiger)->bild[0] = 0;
	S(slot_zeiger)->f_190 = 4;
	S(slot_zeiger)->f_194 = 0;
	S(slot_zeiger)->f_d = 1;
	S(slot_zeiger)->f_18c = -1;
	S(slot_zeiger)->f_20c = -1;
	if (S(slot_zeiger)->art == 3 || S(slot_zeiger)->art == 0x10 || S(slot_zeiger)->art == 0x13) {
		S(slot_zeiger)->f_1e8 = 1;
		S(slot_zeiger)->f_d = 2;
	}
	if (S(slot_zeiger)->art == 0x10) {
		char* entity_zeiger;

		entity_zeiger = gm_PickUnusedPresetCharacter();
		S(slot_zeiger)->art = 3;
		if (entity_zeiger != 0) {
			zufall = gm_RandomMod(8) & 0xffff;
			D(slot_zeiger, 0x54) = 0x59a;
			D(slot_zeiger, 0x1f0) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_0;
			B(slot_zeiger, 0x164) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_d4;
			B(slot_zeiger, 9) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_d5;
			B(slot_zeiger, 0xc) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_d6;
			strcpy(slot_zeiger + 0x30, entity_zeiger + 4);
			strcpy(slot_zeiger + 0x40, entity_zeiger + 0x14);
			strcpy(S(slot_zeiger)->bild, entity_zeiger + 0xd7);
			memcpy(slot_zeiger + 0x80, entity_zeiger + 0x24, 5);
			memcpy(slot_zeiger + 0x88, entity_zeiger + 0x2c, 0xa8);
			F(slot_zeiger, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
			D(slot_zeiger, 0x18c) = gm_FindHeadIconIndex(entity_zeiger + 0xd7) + 0x639;
			D(slot_zeiger, 0x1c) = 0x447a0000;
			W(slot_zeiger, 0x50) = (unsigned short) g_773d68;
			(g_773d68)++;
			F(slot_zeiger, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
			D(slot_zeiger, 0x20) = 0x41400000;
			F(slot_zeiger, 0x10) =
				((double) (F(slot_zeiger, 0x1c) * 0.33f) +
				 (double) (gm_RandomMod((F(slot_zeiger, 0x1c) * 0.2)) & 0xffff) -
				 (double) (F(slot_zeiger, 0x1c) * 0.1f));
			D(slot_zeiger, 0x18) = D(slot_zeiger, 0x1c);
			if (zufall < 2) {
				B(slot_zeiger, 0x217) = 0x58;
			}
			else if (zufall < 4) {
				B(slot_zeiger, 0x217) = 0x5c;
			}
			B(slot_zeiger, 0x217) = zufall < 6 ? 0xc2 : 0x3c;
			alter = (float) S(slot_zeiger)->alter;
			if (alter > S(slot_zeiger)->f_20) {
				abzug = S(slot_zeiger)->f_14;
				akkumulator = S(slot_zeiger)->f_1c;
				for (anzahl = (int) (alter - S(slot_zeiger)->f_20); anzahl > 0; anzahl--) {
					akkumulator = akkumulator - abzug + abzug / akkumulator;
				}
				if (!(akkumulator > 1.0f)) {
					akkumulator = 1.0f;
				}
				F(slot_zeiger, 0x1c) = akkumulator;
				return W(slot_zeiger, 0);
			}
			return W(slot_zeiger, 0);
		}
	}
	if (B(slot_zeiger, 2) == 0x15 || B(slot_zeiger, 2) == 0x16) {
		amt_InitRulerEntity(B(slot_zeiger, 2), mother_id, arg4, slot_zeiger);
		return W(slot_zeiger, 0);
	}
	if (location != 0) {
		unsigned char* type_entry;

		type_entry = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[B(location, 0)].category;
		if (*type_entry != 1) {
			if (*type_entry > 3 && *type_entry < 0x17 && *type_entry != 0xa && *type_entry != 0xf &&
				*type_entry != 0x11) {
				D(slot_zeiger, 0x16c) = (int) location;
			}
		}
		else {
			D(slot_zeiger, 0x170) = (int) location;
		}
	}
	B(slot_zeiger, 0xd) = B(slot_zeiger, 0x166) != 0 ? 2 : 1;
	if (type != 6 && type != 7 && type < 0xa) {
		B(slot_zeiger, 0x1b0) = (char) gm_RandomMod(8);
	}
	if (arg8 == 2) {
		arg8 = gm_RandomMod(arg8);
	}
	B(slot_zeiger, 9) = (char) arg8;
	if (type < 4 || type == 0xb) {
		if (arg7 != 0) {
			zwischen = gm_EntityClassCheck(arg7);
			if (zwischen != 2) {
				B(slot_zeiger, 9) = (char) zwischen;
			}
		}
		else if (arg6 != 0) {
			zwischen = gm_IsInRange(arg6);
			if (zwischen != 2) {
				B(slot_zeiger, 9) = (char) zwischen;
			}
		}
	}
	D(slot_zeiger, 0x54) = 0x59a;
	if (gm_AllEntitiesControllable) {
		D(slot_zeiger, 0x194) = 0xa;
		D(slot_zeiger, 0x190) = 0xa;
	}
	mutter = gm_LookupEntityRecordById(mother_id);
	vater = gm_LookupEntityRecordById(father_id);
	if (mutter != 0 && vater != 0) {
		double skala;

		B(slot_zeiger, 0xd) = 1;
		if (B(mutter, 2) != 6 && B(mutter, 2) != 7 && B(mutter, 2) != 5) {
			if (B(vater, 2) != 6 && B(vater, 2) != 7 && B(vater, 2) != 5) {
				if (B(mutter, 0xd) >= B(vater, 0xd)) {
					B(slot_zeiger, 0xc) = B(mutter, 0xc);
					D(slot_zeiger, 0x1d0) = D(mutter, 0x1d0);
					B(slot_zeiger, 0x217) = B(mutter, 0x217);
				}
				else {
					B(slot_zeiger, 0xc) = B(vater, 0xc);
					D(slot_zeiger, 0x1d0) = D(vater, 0x1d0);
					B(slot_zeiger, 0x217) = B(vater, 0x217);
				}
			}
			else {
				B(slot_zeiger, 0xc) = B(vater, 0xc);
				D(slot_zeiger, 0x1d0) = D(vater, 0x1d0);
				B(slot_zeiger, 0x217) = B(vater, 0x217);
			}
		}
		else {
			B(slot_zeiger, 0xc) = B(mutter, 0xc);
			D(slot_zeiger, 0x1d0) = D(mutter, 0x1d0);
			B(slot_zeiger, 0x217) = B(mutter, 0x217);
		}
		for (anzahl = 0; anzahl < 0xe; anzahl++) {
			float r;

			r = gm_RandomFloat01();
			S(slot_zeiger)->werte[anzahl].wert =
				(float) (1.0 - r) * S(vater)->werte[anzahl].wert + r * S(mutter)->werte[anzahl].wert;
			F(slot_zeiger, 0x90 + anzahl * 0xc) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(slot_zeiger, 0x8c + anzahl * 0xc) = ((double) F(slot_zeiger, 0x88 + anzahl * 0xc) * 0.001);
		}
		skala = (gm_RandomFloat01() + 2.0) * 8.0;
		F(slot_zeiger, 0x124) = (float) skala;
		F(slot_zeiger, 0x128) = (float) (skala * 0.001);
		beste_mutter = 0;
		bester_vater = 0;
		for (anzahl = 1; anzahl < 5; anzahl++) {
			if (B(mutter, 0x80 + anzahl) > B(mutter, 0x80 + beste_mutter)) {
				beste_mutter = anzahl;
			}
			if (B(vater, 0x80 + anzahl) > B(vater, 0x80 + bester_vater)) {
				bester_vater = anzahl;
			}
		}
		for (anzahl = 0; anzahl < 5; anzahl++) {
			gewicht = gm_RandomFloat01();
			if (anzahl == bester_vater) {
				B(slot_zeiger, 0x80 + anzahl) = (char) (B(vater, 0x80 + anzahl) * 0.5f);
			}
			else if (anzahl == beste_mutter) {
				B(slot_zeiger, 0x80 + anzahl) = (char) (B(mutter, 0x80 + anzahl) * 0.5f);
			}
			else {
				B(slot_zeiger, 0x80 + anzahl) = (char) ((float) ((float) (1.0 - gewicht) * B(vater, 0x80 + anzahl) +
																 B(mutter, 0x80 + anzahl) * gewicht) *
														0.5f);
			}
		}
		D(slot_zeiger, 0x60) = mother_id;
		D(slot_zeiger, 0x64) = father_id;
		for (anzahl = 3; anzahl < 8; anzahl++) {
			D(slot_zeiger, 0x5c + anzahl * 4) = -1;
		}
		for (anzahl = 3; anzahl < 8; anzahl++) {
			if (D(mutter, 0x5c + anzahl * 4) == -1) {
				D(mutter, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(D(mutter, 0x5c + anzahl * 4)), 2) == 0xf) {
				D(mutter, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
		}
		for (anzahl = 3; anzahl < 8; anzahl++) {
			if (D(vater, 0x5c + anzahl * 4) == -1) {
				D(vater, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(D(vater, 0x5c + anzahl * 4)), 2) == 0xf) {
				D(vater, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
		}
		D(slot_zeiger, 0x7c) = 0;
		if (B(vater, 2) != 6 && B(vater, 2) != 7 && B(vater, 2) != 5) {
			W(slot_zeiger, 0x50) = W(mutter, 0x50);
			B(slot_zeiger, 0x58) = (char) (B(mutter, 0x58) + 1);
			D(slot_zeiger, 0x54) = D(mutter, 0x54);
		}
		else {
			W(slot_zeiger, 0x50) = W(vater, 0x50);
			B(slot_zeiger, 0x58) = (char) (B(vater, 0x58) + 1);
			D(slot_zeiger, 0x54) = D(vater, 0x54);
		}
		D(slot_zeiger, 0x1c) = 0x447a0000;
		F(slot_zeiger, 0x14) =
			((gm_RandomQuadratic() * 7.0f + 30.0f) * 0.6f + (F(vater, 0x14) + F(mutter, 0x14)) * 0.2);
		D(slot_zeiger, 0x20) = 0x41400000;
		F(slot_zeiger, 0x10) =
			((double) (F(slot_zeiger, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot_zeiger, 0x1c) * 0.2)) & 0xffff) -
			 (double) (F(slot_zeiger, 0x1c) * 0.1f));
		D(slot_zeiger, 0x18) = D(slot_zeiger, 0x1c);
		for (anzahl = 0; anzahl < 0x300; anzahl++) {
			GM_ALLOC_VA_869480[anzahl][W(slot_zeiger, 0)] = gm_RandomMod(0x40) - 0x20;
			GM_ALLOC_VA_90E0A0[anzahl][W(slot_zeiger, 0)] = 0;
			GM_ALLOC_VA_869480[W(slot_zeiger, 0)][anzahl] = gm_RandomMod(0x40) - 0x20;
			GM_ALLOC_VA_90E0A0[W(slot_zeiger, 0)][anzahl] = 0;
		}
		GM_ALLOC_VA_869480[W(slot_zeiger, 0)][W(mutter, 0)] = 0x7f - gm_RandomMod(0x20);
		GM_ALLOC_VA_869480[W(mutter, 0)][W(slot_zeiger, 0)] = 0x7f - gm_RandomMod(0x20);
		GM_ALLOC_VA_869480[W(slot_zeiger, 0)][W(vater, 0)] = 0x7f - gm_RandomMod(0x20);
		GM_ALLOC_VA_869480[W(vater, 0)][W(slot_zeiger, 0)] = 0x7f - gm_RandomMod(0x20);
		if (B(vater, 2) != 6 && B(vater, 2) != 7 && B(vater, 2) != 5) {
			strcpy(S(slot_zeiger)->nachname, S(mutter)->nachname);
		}
		else {
			strcpy(S(slot_zeiger)->nachname, S(vater)->nachname);
		}
	}
	else {
		char* dst;

		B(slot_zeiger, 0x164) = arg6;
		B(slot_zeiger, 0x166) = 0;
		B(slot_zeiger, 0x165) = arg7;
		anzahl = gm_MapEntityStatRange(B(slot_zeiger, 0x164));
		zufall = gm_RandomMod(8) & 0xffff;
		if (B(slot_zeiger, 2) != 3) {
			if (anzahl != 0xb && anzahl != 0xc) {
				if (zufall < 3) {
					B(slot_zeiger, 0x217) = 0x3e;
				}
				else {
					B(slot_zeiger, 0x217) = zufall < 6 ? 0x56 : 0x4e;
				}
			}
			else {
				B(slot_zeiger, 0x217) = zufall < 4 ? 0x4e : 0x56;
			}
		}
		else {
			if (anzahl != 0xb && anzahl != 0xc) {
				if (zufall < 3) {
					B(slot_zeiger, 0x217) = 0x3c;
				}
				else {
					B(slot_zeiger, 0x217) = zufall < 6 ? 0x5c : 0x58;
				}
			}
			else {
				if (zufall < 3) {
					B(slot_zeiger, 0x217) = 0x58;
				}
				else {
					B(slot_zeiger, 0x217) = zufall < 6 ? 0x5c : 0xc2;
				}
			}
		}
		dst = slot_zeiger + 0x88;
		zeiger = (char*) GM_ALLOC_VA_665408 + anzahl * 0x70;
		for (anzahl = 0xe; anzahl != 0; anzahl--) {
			F(dst, 0) = (gm_RandomFloat01() * (double) (F(zeiger, 4) - F(zeiger, 0)) + F(zeiger, 0));
			F(dst, 8) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(dst, 4) = ((double) F(dst, 0) * 0.001);
			zeiger += 8;
			dst += 0xc;
		}
		F(slot_zeiger, 0x124) = ((gm_RandomFloat01() + 2.0) * 8.0);
		F(slot_zeiger, 0x128) = ((double) F(slot_zeiger, 0x124) * 0.001);
		for (anzahl = 0; anzahl < 0x300; anzahl++) {
			GM_ALLOC_VA_869480[anzahl][W(slot_zeiger, 0)] = gm_RandomMod(0x40) - 0x20;
			GM_ALLOC_VA_90E0A0[anzahl][W(slot_zeiger, 0)] = 0;
			GM_ALLOC_VA_869480[W(slot_zeiger, 0)][anzahl] = gm_RandomMod(0x40) - 0x20;
			GM_ALLOC_VA_90E0A0[W(slot_zeiger, 0)][anzahl] = 0;
		}
		B(slot_zeiger, 0xc) = (char) gm_RandomMod(2);
		F(slot_zeiger, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
		if (arg7 != 0 && arg6 == 0) {
			for (anzahl = 0; anzahl < 5; anzahl++) {
				B(slot_zeiger, 0x80 + anzahl) =
					gm_RandomStatModifier(B((char*) gm_CategoryStatTemplates + B(slot_zeiger, 0x165) * 6, anzahl));
			}
		}
		else {
			for (anzahl = 0; anzahl < 5; anzahl++) {
				B(slot_zeiger, 0x80 + anzahl) =
					gm_RandomStatModifier(B((char*) gm_CharacterStatRecords + B(slot_zeiger, 0x164) * 6, anzahl));
			}
		}
		if (type != 6 && type != 7) {
			B(slot_zeiger, 0xd) = B((char*) GM_ALLOC_VA_69939D, B(slot_zeiger, 0x164) * 6);
		}
		for (anzahl = 0; anzahl < 8; anzahl++) {
			D(slot_zeiger, 0x5c + anzahl * 4) = -1;
		}
		D(slot_zeiger, 0x64) = father_id;
		B(slot_zeiger, 0x58) = 1;
		if (vater != 0) {
			B(slot_zeiger, 0x58) = (char) (B(vater, 0x58) + 1);
			for (anzahl = 3; anzahl < 8; anzahl++) {
				if (D(vater, 0x5c + anzahl * 4) == -1) {
					D(vater, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
					break;
				}
			}
		}
		if (type != 6 && type != 7 && type != 5) {
			if (type >= 0xa) {
				W(slot_zeiger, 0x50) = 0x7fff;
			}
			else {
				W(slot_zeiger, 0x50) = (unsigned short) g_773d68;
				(g_773d68)++;
			}
		}
		else {
			if (gm_CurrentHumanFamilyCount >= 0x10) {
				return -1;
			}
			W(slot_zeiger, 0x50) = (gm_CurrentHumanFamilyCount | 0x8000);
			zeiger = (char*) gm_GetEntityTableEntry(slot_zeiger);
			if (zeiger != 0) {
				D(zeiger, 0x88) = 0xbf800000;
				W(zeiger, 0) = W(slot_zeiger, 0x50);
			}
			if (type == 7 || type == 5) {
				int id;

				for (id = 0x59a; id < 0x5a2; id++) {
					int belegt;

					belegt = 0;
					for (anzahl = 0; anzahl < 0x300; anzahl++) {
						if (D((char*) GM_ALLOC_VA_7F4CA0 + anzahl * 0x21c, 0x54) == id) {
							belegt = 1;
							break;
						}
					}
					if (!belegt) {
						D(slot_zeiger, 0x54) = id;
						break;
					}
				}
			}
			gm_CurrentHumanFamilyCount++;
		}
		D(slot_zeiger, 0x1c) = 0x447a0000;
		F(slot_zeiger, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
		D(slot_zeiger, 0x20) = 0x41400000;
		F(slot_zeiger, 0x10) =
			((double) (F(slot_zeiger, 0x1c) * 0.33f) + (double) (gm_RandomMod((F(slot_zeiger, 0x1c) * 0.2)) & 0xffff) -
			 (double) (F(slot_zeiger, 0x1c) * 0.1f));
		D(slot_zeiger, 0x18) = D(slot_zeiger, 0x1c);
		strncpy(slot_zeiger + 0x40, GM_ALLOC_VA_14A62D8[gm_RandomMod(0x95) & 0xffff], 0xf);
	}
	if (B(slot_zeiger, 9) == 0) {
		strncpy(slot_zeiger + 0x30, GM_ALLOC_VA_14A5DBC[gm_RandomMod(0xbf) & 0xffff], 0xf);
	}
	else {
		strncpy(slot_zeiger + 0x30, GM_ALLOC_VA_14A60D0[gm_RandomMod(0x70) & 0xffff], 0xf);
	}
	alter = (float) S(slot_zeiger)->alter;
	if (alter > S(slot_zeiger)->f_20) {
		D(&akkumulator, 0) = D(slot_zeiger, 0x14);
		decay = S(slot_zeiger)->f_1c;
		for (anzahl = (int) (alter - S(slot_zeiger)->f_20); anzahl > 0; anzahl--) {
			decay = decay - akkumulator + akkumulator / decay;
		}
		if (!(decay > 1.0f)) {
			decay = 1.0f;
		}
		F(slot_zeiger, 0x1c) = decay;
	}
	ch_AssignHeadIcon(slot_zeiger);
	memset(slot_zeiger + 0x1b4, 0, 0x10);
	ahm_ResetEntityState(slot_zeiger);
	if (B(slot_zeiger, 2) == 3 || B(slot_zeiger, 2) == 4 || B(slot_zeiger, 2) == 2 || B(slot_zeiger, 2) == 0x13) {
		zufall = gm_RandomMod(3) & 0xffff;
		zeiger = slot_zeiger + 0x82 + zufall;
		*zeiger = *zeiger + 0x2a;
	}
	sprintf(arbeits_buf, (char*) GM_ALLOC_VA_6999D8, gm_NextEntityId, slot_zeiger + 0x30);
	return index;
#undef GM_ALLOC_VA_665408
#undef GM_ALLOC_VA_69939D
#undef GM_ALLOC_VA_6999D8
#undef GM_ALLOC_VA_6999FC
#undef GM_ALLOC_VA_7F4CA0
#undef GM_ALLOC_VA_869480
#undef GM_ALLOC_VA_90E0A0
#undef GM_ALLOC_VA_14A5DBC
#undef GM_ALLOC_VA_14A60D0
#undef GM_ALLOC_VA_14A62D8
#if defined(REBREW_GOLDDETL)
#undef gm_EntityCount
#undef gm_NextEntityId
#undef lpGebaeudePROT
#undef gm_AllEntitiesControllable
#endif
}
