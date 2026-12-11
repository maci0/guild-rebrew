#include "Develop/DieGildeAddOn/game/head_set.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int gm_SlotTableKindView[768];
extern unsigned char g_entity_type_bytes[1];


int gm_RandomMod(unsigned short n);
void gm_ResolveHeadSetIcons(HEAD_SET* hs);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4e9560: addresses read from its body (D18) */
#define ADDR_7F4E94 0x79cf34
#else
#define ADDR_7F4E94 0x7f4e94
#endif
#if defined(REBREW_GOLDDE)
#define HEAD_GENDER 0x79cd49
#define HEAD_PORTRAIT 0x79cecc
#define HEAD_SPECIAL 0x79cea5
#else
#define HEAD_GENDER 0x7f4ca9
#define HEAD_PORTRAIT 0x7f4e2c
#define HEAD_SPECIAL 0x7f4e05
#endif

/* ADDRESS: GOLDTL 0x004fda30 */
/* ADDRESS: GOLDDE 0x004e9560 */
HEAD_SET* gm_SelectEntityHeadSet(unsigned int entityIndex)
{
	char* srcName;
	HEAD_SET* headSet;
	int* headEntry;
	int entOff;
	int idx;
	int portraitId;
	unsigned int roleId;
	unsigned char roleIdByte;
	unsigned char gender;
	char ch;
	unsigned short age;
	float ageLimit;

	roleId = entityIndex;
	idx = 0;
	entOff = roleId * 0x21c;
	roleIdByte = *(unsigned char*) (entOff + 0x7f4e04);
	if (!roleIdByte) {
		age = *(unsigned short*) (entOff + 0x7f4caa);
		ageLimit = *(float*) (entOff + 0x7f4cc0);
		if ((float) age < ageLimit) {
			gender = *(unsigned char*) (entOff + 0x7f4ca9);
			if (!gender) {
				return (HEAD_SET*) 0x6905b8;
			}
			return (HEAD_SET*) 0x690600;
		}
	}
	srcName = (char*) (entOff + 0x7f4e94);
	if (*(char*) (entOff + 0x7f4e94) && (portraitId = *(int*) (entOff + 0x7f4e2c)) != -1) {
		idx = (*(int*) 0x773d60 + 1) & 0x80000007;
		if (!(idx & 0x80000000)) {
			;
		}
		else {
			idx = ((idx - 1) | 0xfffffff8) + 1;
		}
		*(int*) 0x773d60 = idx;
		entOff = idx * 0x44;
		idx = entOff - (int) srcName;
		*(int*) (entOff + 0x99ed94) = portraitId;
		srcName = (char*) (entOff + 0x99ed64);
		do {
			ch = *(char*) ((int) srcName + idx - 0x99ed64);
			*srcName = ch;
			srcName++;
		} while (ch);
		portraitId -= 0x639;
		*(int*) (entOff + 0x99ed94) = portraitId;
		*(int*) (entOff + 0x99ed98) = portraitId;
		*(int*) (entOff + 0x99ed9c) = portraitId;
		*(int*) (entOff + 0x99eda0) = portraitId;
		return (HEAD_SET*) (entOff + 0x99ed60);
	}
	if (*(char*) (entOff + 0x7f4ca2) == 0x11) {
		return (HEAD_SET*) ((gm_RandomMod(3) & 0xffff) * 0x44 + 0x6960a8);
	}
	if (roleIdByte) {
		gender = *(unsigned char*) (entOff + 0x7f4ca9);
		if (!gender) {
			headSet = (HEAD_SET*) 0x6918e8;
		}
		else if (gender == 1) {
			headSet = (HEAD_SET*) 0x693228;
		}
		headEntry = (int*) headSet;
		do {
			if (*headEntry == 0) {
				break;
			}
			if (*headEntry == roleId) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
			idx++;
			headEntry = (int*) ((char*) headEntry + 0x44);
		} while (idx < 0x5f);
		return &headSet[idx];
	}
	roleIdByte = *(unsigned char*) (entOff + 0x7f4e05);
	if (roleIdByte) {
		gender = *(unsigned char*) (entOff + 0x7f4ca9);
		if (!gender) {
			headSet = (HEAD_SET*) 0x690648;
		}
		else if (gender == 1) {
			headSet = (HEAD_SET*) 0x690f98;
		}
		headEntry = (int*) headSet;
		do {
			if (*headEntry == 0) {
				if (idx <= 0x22) {
					return &headSet[idx];
				}
				break;
			}
			if (*headEntry == roleIdByte) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
			idx++;
			headEntry = (int*) ((char*) headEntry + 0x44);
		} while (idx < 0x23);
	}
	gender = *(unsigned char*) (entOff + 0x7f4ca9);
	if (!gender) {
		return (HEAD_SET*) 0x690648;
	}
	if (gender == 1) {
		return (HEAD_SET*) 0x690f98;
	}
	return headSet;
}
