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
/* clang-format on */
extern int g_773d68;

unsigned short gm_RandomMod(int anzahl);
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

/* ADDRESS: GOLDTL 0x0050a7e0 */
/* ADDRESS: GOLDDETL 0x004f5860 */
short gm_AllocClientSpieler(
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
#define GM_ALLOC_VA_665408 0x6182f0
#define GM_ALLOC_VA_69939D 0x64391d
#define GM_ALLOC_VA_6999D8 0x643f58
#define GM_ALLOC_VA_6999FC 0x643f7c
#define GM_ALLOC_VA_7F4CA0 0x79cd40
#define GM_ALLOC_VA_7F4CA2 0x79cd42
#define GM_ALLOC_VA_7F4CF4 0x79cd94
#define GM_ALLOC_VA_85A0F4 0x802194
#define GM_ALLOC_VA_869480 0x811520
#define GM_ALLOC_VA_90E0A0 0x8b6140
#define GM_ALLOC_VA_14A5DBC 0x144ad1c
#define GM_ALLOC_VA_14A60D0 0x144b030
#define GM_ALLOC_VA_14A62D8 0x144b238
#define gm_EntityCount (*(int*) 0x71d090)
#define gm_NextEntityId (*(int*) 0x6438e4)
#define lpGebaeudePROT (*(unsigned char**) 0x8100f0)
#define gm_AllEntitiesControllable (*(int*) 0x71d920)
#else
#define GM_ALLOC_VA_665408 0x665408
#define GM_ALLOC_VA_69939D 0x69939d
#define GM_ALLOC_VA_6999D8 0x6999d8
#define GM_ALLOC_VA_6999FC 0x6999fc
#define GM_ALLOC_VA_7F4CA0 0x7f4ca0
#define GM_ALLOC_VA_7F4CA2 0x7f4ca2
#define GM_ALLOC_VA_7F4CF4 0x7f4cf4
#define GM_ALLOC_VA_85A0F4 0x85a0f4
#define GM_ALLOC_VA_869480 0x869480
#define GM_ALLOC_VA_90E0A0 0x90e0a0
#define GM_ALLOC_VA_14A5DBC 0x14a5dbc
#define GM_ALLOC_VA_14A60D0 0x14a60d0
#define GM_ALLOC_VA_14A62D8 0x14a62d8
#endif
	char arbeits_buf[0x400];
	int init_wert;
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

	for (index = 0; index < 0x300; index++) {
		if (W((char*) GM_ALLOC_VA_7F4CA0 + index * 0x21c, 0) == 0xffff) {
			break;
		}
	}
	if (index == 0x300) {
		for (index = 0; index < 0x300; index++) {
			if (B((char*) GM_ALLOC_VA_7F4CA2 + index * 0x21c, 0) == 0xf) {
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
	slot_zeiger = (char*) GM_ALLOC_VA_7F4CA0 + index * 0x21c;
	memset(slot_zeiger, 0, 0x21c);
	D(slot_zeiger, 4) = -1;
	W(slot_zeiger, 0) = 0xffff;
	for (anzahl = 0; anzahl < 8; anzahl++) {
		D(slot_zeiger, 0x5c + anzahl * 4) = -1;
	}
	(gm_EntityCount)++;
	W(slot_zeiger, 0) = index;
	B(slot_zeiger, 2) = type;
	D(slot_zeiger, 0x170) = 0;
	D(slot_zeiger, 0x16c) = 0;
	D(slot_zeiger, 0x1f0) = 0;
	D(slot_zeiger, 0x210) = -1;
	B(slot_zeiger, 0x215) = 0;
	B(slot_zeiger, 0x216) = 0;
	B(slot_zeiger, 0x217) = 0;
	B(slot_zeiger, 0x218) = 1;
	sprintf(arbeits_buf, (char*) GM_ALLOC_VA_6999FC, gm_NextEntityId, type);
	D(slot_zeiger, 4) = gm_NextEntityId;
	(gm_NextEntityId)++;
	B(slot_zeiger, 0x165) = arg7;
	D(slot_zeiger, 0x18c) = -1;
	D(slot_zeiger, 0x20c) = -1;
	B(slot_zeiger, 0x164) = arg6;
	D(slot_zeiger, 0x1e4) = 0x3f800000;
	B(slot_zeiger, 8) = 0x64;
	W(slot_zeiger, 0xa) = arg4;
	B(slot_zeiger, 0x166) = 0;
	D(slot_zeiger, 0x190) = 4;
	B(slot_zeiger, 0xd) = 1;
	B(slot_zeiger, 0x1f4) = 0;
	D(slot_zeiger, 0x194) = 0;
	if (type == 3 || type == 0x10 || type == 0x13) {
		D(slot_zeiger, 0x1e8) = 1;
		B(slot_zeiger, 0xd) = 2;
	}
	if (type == 0x10) {
		char* entity_zeiger;

		entity_zeiger = gm_PickUnusedPresetCharacter();
		B(slot_zeiger, 2) = 3;
		if (entity_zeiger != 0) {
			zufall = gm_RandomMod(8) & 0xffff;
			D(slot_zeiger, 0x54) = 0x59a;
			D(slot_zeiger, 0x1f0) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_0;
			B(slot_zeiger, 0x164) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_d4;
			B(slot_zeiger, 9) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_d5;
			B(slot_zeiger, 0xc) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_d6;
			strcpy(slot_zeiger + 0x30, entity_zeiger + 4);
			strcpy(slot_zeiger + 0x40, entity_zeiger + 0x14);
			strcpy(slot_zeiger + 0x1f4, entity_zeiger + 0xd7);
			D(slot_zeiger, 0x80) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_24;
			B(slot_zeiger, 0x84) = ((PRESET_CHARACTER_VIEW*) entity_zeiger)->f_28;
			memcpy(slot_zeiger + 0x88, entity_zeiger + 0x2c, 0xa8);
			F(slot_zeiger, 0x1d0) = (float) gm_RandomFloat01() * 0.5f + 0.25f;
			D(slot_zeiger, 0x18c) = gm_FindHeadIconIndex(entity_zeiger + 0xd7) + 0x639;
			D(slot_zeiger, 0x1c) = 0x447a0000;
			W(slot_zeiger, 0x50) = (unsigned short) g_773d68;
			D(slot_zeiger, 0x18) = D(slot_zeiger, 0x1c);
			(g_773d68)++;
			D(slot_zeiger, 0x20) = 0x41400000;
			F(slot_zeiger, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
			F(slot_zeiger, 0x10) =
				((double) (F(slot_zeiger, 0x1c) * 0.33f) + (double) gm_RandomMod((F(slot_zeiger, 0x1c) * 0.2)) -
				 (double) (F(slot_zeiger, 0x1c) * 0.1f));
			if (zufall < 2) {
				B(slot_zeiger, 0x217) = 0x58;
			}
			else if (zufall < 4) {
				B(slot_zeiger, 0x217) = 0x5c;
			}
			B(slot_zeiger, 0x217) = zufall < 6 ? 0xc2 : 0x3c;
			if ((float) W(slot_zeiger, 0xa) > F(slot_zeiger, 0x20)) {
				float akkumulator;
				float decay;

				akkumulator = F(slot_zeiger, 0x14);
				decay = F(slot_zeiger, 0x1c);
				for (anzahl = (int) ((float) W(slot_zeiger, 0xa) - F(slot_zeiger, 0x20)); anzahl > 0; anzahl--) {
					decay = decay - akkumulator + akkumulator / decay;
				}
				if (!(decay > 1.0f)) {
					decay = 1.0f;
				}
				F(slot_zeiger, 0x1c) = decay;
				return W(slot_zeiger, 0);
			}
			return W(slot_zeiger, 0);
		}
	}
	if (B(slot_zeiger, 2) == 0x15 || B(slot_zeiger, 2) == 0x16) {
		amt_InitRulerEntity(type & 0xff, mother_id, arg4, slot_zeiger);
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
		B(slot_zeiger, 9) = (char) gm_RandomMod(arg8);
	}
	else {
		B(slot_zeiger, 9) = (char) arg8;
	}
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
	if (gm_AllEntitiesControllable) {
		D(slot_zeiger, 0x194) = 0xa;
		D(slot_zeiger, 0x190) = 0xa;
	}
	D(slot_zeiger, 0x54) = 0x59a;
	mutter = gm_LookupEntityRecordById(mother_id);
	vater = gm_LookupEntityRecordById(father_id);
	if (mutter == 0 || vater == 0) {
		char* dst;

		B(slot_zeiger, 0x164) = arg6;
		B(slot_zeiger, 0x166) = 0;
		B(slot_zeiger, 0x165) = arg7;
		anzahl = gm_MapEntityStatRange(arg6 & 0xff);
		zufall = gm_RandomMod(8) & 0xffff;
		if (B(slot_zeiger, 2) != 3) {
			if (anzahl == 0xb || anzahl == 0xc) {
				B(slot_zeiger, 0x217) = zufall < 4 ? 0x4e : 0x56;
			}
			else {
				if (zufall < 3) {
					B(slot_zeiger, 0x217) = 0x3e;
				}
				else {
					B(slot_zeiger, 0x217) = zufall < 6 ? 0x56 : 0x4e;
				}
			}
		}
		else {
			if (anzahl == 0xb || anzahl == 0xc) {
				if (zufall < 3) {
					B(slot_zeiger, 0x217) = 0x58;
				}
				else {
					B(slot_zeiger, 0x217) = zufall < 6 ? 0x5c : 0xc2;
				}
			}
			else {
				if (zufall < 3) {
					B(slot_zeiger, 0x217) = 0x3c;
				}
				else {
					B(slot_zeiger, 0x217) = zufall < 6 ? 0x5c : 0x58;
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
		for (zaehler = 0, anzahl = 0; zaehler < 0x90000; zaehler += 0x300, anzahl++) {
			B((char*) GM_ALLOC_VA_90E0A0 + W(slot_zeiger, 0) + zaehler, 0) = 0;
			B((char*) GM_ALLOC_VA_869480 + W(slot_zeiger, 0) + zaehler, 0) = (char) (gm_RandomMod(0x40) - 0x20);
			B((char*) GM_ALLOC_VA_869480 + ((W(slot_zeiger, 0) * 3) << 8) + anzahl, 0) =
				(char) (gm_RandomMod(0x40) - 0x20);
			B((char*) GM_ALLOC_VA_90E0A0 + ((W(slot_zeiger, 0) * 3) << 8) + anzahl, 0) = 0;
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
		memset(slot_zeiger + 0x5c, 0xff, 0x20);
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
		if (type == 6 || type == 5 || type == 7) {
			int count;

			count = gm_CurrentHumanFamilyCount;
			if (count >= 0x10) {
				return -1;
			}
			W(slot_zeiger, 0x50) = (count | 0x8000);
			zeiger = (char*) gm_GetEntityTableEntry(slot_zeiger);
			if (zeiger != 0) {
				D(zeiger, 0x88) = 0xbf800000;
				W(zeiger, 0) = *(unsigned short*) (slot_zeiger + 0x50);
			}
			if (type == 7 || type == 5) {
				int id;

				for (id = 0x59a; id < 0x5a2; id++) {
					char* q;

					for (q = (char*) GM_ALLOC_VA_7F4CF4; q < (char*) GM_ALLOC_VA_85A0F4; q += 0x21c) {
						if (D(q, 0) == id) {
							break;
						}
					}
					if (q >= (char*) GM_ALLOC_VA_85A0F4) {
						D(slot_zeiger, 0x54) = id;
						break;
					}
				}
			}
			gm_CurrentHumanFamilyCount++;
		}
		else if (type < 0xa) {
			W(slot_zeiger, 0x50) = (unsigned short) g_773d68;
			(g_773d68)++;
		}
		else {
			W(slot_zeiger, 0x50) = 0x7fff;
		}
		F(slot_zeiger, 0x14) = gm_RandomQuadratic() * 7.0f + 30.0f;
		D(slot_zeiger, 0x1c) = 0x447a0000;
		D(slot_zeiger, 0x20) = 0x41400000;
		F(slot_zeiger, 0x10) =
			((double) (F(slot_zeiger, 0x1c) * 0.33f) - (double) (F(slot_zeiger, 0x1c) * 0.1f) +
			 (double) gm_RandomMod((F(slot_zeiger, 0x1c) * 0.2)));
		strncpy(slot_zeiger + 0x40, *(char**) ((char*) GM_ALLOC_VA_14A62D8 + (gm_RandomMod(0x95) & 0xffff) * 4), 0xf);
		D(slot_zeiger, 0x18) = D(slot_zeiger, 0x1c);
	}
	else {
		char* dst;

		B(slot_zeiger, 0xd) = 1;
		if (B(mutter, 2) == 6 || B(mutter, 2) == 7 || B(mutter, 2) == 5) {
			B(slot_zeiger, 0xc) = B(mutter, 0xc);
			B(slot_zeiger, 0x217) = B(mutter, 0x217);
			D(slot_zeiger, 0x1d0) = D(mutter, 0x1d0);
		}
		else if (B(vater, 2) == 6 || B(vater, 2) == 7 || B(vater, 2) == 5) {
			B(slot_zeiger, 0xc) = B(vater, 0xc);
			D(slot_zeiger, 0x1d0) = D(vater, 0x1d0);
			B(slot_zeiger, 0x217) = B(vater, 0x217);
		}
		else if (B(vater, 0xd) > B(mutter, 0xd)) {
			D(slot_zeiger, 0x1d0) = D(vater, 0x1d0);
			B(slot_zeiger, 0xc) = B(vater, 0xc);
			B(slot_zeiger, 0x217) = B(vater, 0x217);
		}
		else {
			B(slot_zeiger, 0x217) = B(mutter, 0x217);
			B(slot_zeiger, 0xc) = B(mutter, 0xc);
			D(slot_zeiger, 0x1d0) = D(mutter, 0x1d0);
		}
		dst = slot_zeiger + 0x88;
		for (anzahl = 0; anzahl < 0xe; anzahl++) {
			double r;

			r = gm_RandomFloat01();
			F(dst, 0) = ((1.0 - r) * F(vater, 0x88 + anzahl * 0xc) + r * F(mutter, 0x88 + anzahl * 0xc));
			F(dst, 8) = ((double) (gm_RandomMod(0xa) & 0xffff) + 900.0);
			F(dst, 4) = ((double) F(dst, 0) * 0.001);
			dst += 0xc;
		}
		F(slot_zeiger, 0x124) = ((gm_RandomFloat01() + 2.0) * 8.0);
		F(slot_zeiger, 0x128) = ((double) F(slot_zeiger, 0x124) * 0.001);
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
				init_wert = B(vater, 0x80 + anzahl);
				B(slot_zeiger, 0x80 + anzahl) =
					(char) ((float) ((1.0 - gewicht) * init_wert + B(mutter, 0x80 + anzahl) * gewicht) * 0.5f);
			}
		}
		D(slot_zeiger, 0x60) = mother_id;
		D(slot_zeiger, 0x64) = father_id;
		for (anzahl = 3; anzahl < 8; anzahl++) {
			D(slot_zeiger, 0x5c + anzahl * 4) = -1;
		}
		for (anzahl = 3; anzahl < 8; anzahl++) {
			int ref;

			ref = D(mutter, 0x5c + anzahl * 4);
			if (ref == -1) {
				D(mutter, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(ref), 2) == 0xf) {
				D(mutter, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
		}
		for (anzahl = 3; anzahl < 8; anzahl++) {
			int ref;

			ref = D(vater, 0x5c + anzahl * 4);
			if (ref == -1) {
				D(vater, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
			if (B(gm_LookupEntityRecordById(ref), 2) == 0xf) {
				D(vater, 0x5c + anzahl * 4) = D(slot_zeiger, 4);
				break;
			}
		}
		D(slot_zeiger, 0x7c) = 0;
		if (B(vater, 2) == 6 || B(vater, 2) == 7 || B(vater, 2) == 5) {
			W(slot_zeiger, 0x50) = W(vater, 0x50);
			B(slot_zeiger, 0x58) = (char) (B(vater, 0x58) + 1);
			D(slot_zeiger, 0x54) = D(vater, 0x54);
		}
		else {
			W(slot_zeiger, 0x50) = W(mutter, 0x50);
			B(slot_zeiger, 0x58) = (char) (B(mutter, 0x58) + 1);
			D(slot_zeiger, 0x54) = D(mutter, 0x54);
		}
		D(slot_zeiger, 0x1c) = 0x447a0000;
		F(slot_zeiger, 0x14) =
			((gm_RandomQuadratic() * 7.0f + 30.0f) * 0.6f + (F(vater, 0x14) + F(mutter, 0x14)) * 0.2);
		D(slot_zeiger, 0x20) = 0x41400000;
		D(slot_zeiger, 0x18) = D(slot_zeiger, 0x1c);
		F(slot_zeiger, 0x10) =
			((double) (F(slot_zeiger, 0x1c) * 0.33f) + (double) gm_RandomMod((F(slot_zeiger, 0x1c) * 0.2)) -
			 (double) (F(slot_zeiger, 0x1c) * 0.1f));
		for (zaehler = 0, anzahl = 0; zaehler < 0x90000; zaehler += 0x300, anzahl++) {
			B((char*) GM_ALLOC_VA_90E0A0 + W(slot_zeiger, 0) + zaehler, 0) = 0;
			B((char*) GM_ALLOC_VA_869480 + W(slot_zeiger, 0) + zaehler, 0) = (char) (gm_RandomMod(0x40) - 0x20);
			B((char*) GM_ALLOC_VA_869480 + ((W(slot_zeiger, 0) * 3) << 8) + anzahl, 0) =
				(char) (gm_RandomMod(0x40) - 0x20);
			B((char*) GM_ALLOC_VA_90E0A0 + ((W(slot_zeiger, 0) * 3) << 8) + anzahl, 0) = 0;
		}
		B((char*) GM_ALLOC_VA_869480 + ((W(slot_zeiger, 0) * 3) << 8) + W(vater, 0), 0) =
			(char) (0x7f - gm_RandomMod(0x20));
		B((char*) GM_ALLOC_VA_869480 + ((W(mutter, 0) * 3) << 8) + W(slot_zeiger, 0), 0) =
			(char) (0x7f - gm_RandomMod(0x20));
		B((char*) GM_ALLOC_VA_869480 + ((W(slot_zeiger, 0) * 3) << 8) + W(mutter, 0), 0) =
			(char) (0x7f - gm_RandomMod(0x20));
		B((char*) GM_ALLOC_VA_869480 + ((W(vater, 0) * 3) << 8) + W(slot_zeiger, 0), 0) =
			(char) (0x7f - gm_RandomMod(0x20));
		if (B(vater, 2) != 6 && B(vater, 2) != 7 && B(vater, 2) != 5) {
			strcpy(slot_zeiger + 0x40, mutter + 0x40);
		}
		else {
			strcpy(slot_zeiger + 0x40, vater + 0x40);
		}
	}
	if (B(slot_zeiger, 9) == 0) {
		strncpy(slot_zeiger + 0x30, *(char**) ((char*) GM_ALLOC_VA_14A5DBC + (gm_RandomMod(0xbf) & 0xffff) * 4), 0xf);
	}
	else {
		strncpy(slot_zeiger + 0x30, *(char**) ((char*) GM_ALLOC_VA_14A60D0 + (gm_RandomMod(0x70) & 0xffff) * 4), 0xf);
	}
	if ((float) W(slot_zeiger, 0xa) > F(slot_zeiger, 0x20)) {
		float akkumulator;
		float decay;

		akkumulator = F(slot_zeiger, 0x14);
		decay = F(slot_zeiger, 0x1c);
		for (anzahl = (int) ((float) W(slot_zeiger, 0xa) - F(slot_zeiger, 0x20)); anzahl > 0; anzahl--) {
			decay = decay - akkumulator + akkumulator / decay;
		}
		if (decay <= 1.0f) {
			decay = 1.0f;
		}
		F(slot_zeiger, 0x1c) = decay;
	}
	ch_AssignHeadIcon(slot_zeiger);
	D(slot_zeiger, 0x1b4) = 0;
	D(slot_zeiger, 0x1b8) = 0;
	D(slot_zeiger, 0x1bc) = 0;
	D(slot_zeiger, 0x1c0) = 0;
	ahm_ResetEntityState(slot_zeiger);
	if (B(slot_zeiger, 2) == 3 || B(slot_zeiger, 2) == 4 || B(slot_zeiger, 2) == 2 || B(slot_zeiger, 2) == 0x13) {
		zufall = gm_RandomMod(3) & 0xffff;
		B(slot_zeiger, 0x82 + zufall) = (char) (B(slot_zeiger, 0x82 + zufall) + 0x2a);
	}
	sprintf(arbeits_buf, (char*) GM_ALLOC_VA_6999D8, gm_NextEntityId, slot_zeiger + 0x30);
	return index;
#undef GM_ALLOC_VA_665408
#undef GM_ALLOC_VA_69939D
#undef GM_ALLOC_VA_6999D8
#undef GM_ALLOC_VA_6999FC
#undef GM_ALLOC_VA_7F4CA0
#undef GM_ALLOC_VA_7F4CA2
#undef GM_ALLOC_VA_7F4CF4
#undef GM_ALLOC_VA_85A0F4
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
