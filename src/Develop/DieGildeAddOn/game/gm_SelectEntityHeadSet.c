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
	unsigned char roleId;
	unsigned char roleIdByte;
	unsigned char gender;
	char ch;

	headSet = 0;
	idx = 0;
	entOff = entityIndex * 0x21c;
	roleId = *(entOff + g_entity_type_bytes);
	roleIdByte = roleId;
	if (!roleIdByte) {
		if (*(unsigned short*) (entOff + gm_EntityAgeField) < *(float*) (entOff + gm_EntityAgeLimitField)) {
			gender = *(char*) (entOff + HEAD_GENDER);
			if (!gender) {
				return (HEAD_SET*) 0x6905b8;
			}
			return (HEAD_SET*) 0x690600;
		}
	}
	srcName = (char*) (entOff + ADDR_7F4E94);
	if (*(char*) (entOff + ADDR_7F4E94) && (portraitId = *(int*) (entOff + HEAD_PORTRAIT)) != -1) {
		*(int*) 0x773d60 = (*(int*) 0x773d60 + 1) & 0x80000007;
		if (*(int*) 0x773d60 >= 0) {
			idx = *(int*) 0x773d60;
		}
		else {
			idx = ((*(int*) 0x773d60 - 1) | 0xfffffff8) + 1;
			*(int*) 0x773d60 = idx;
		}
		entOff = idx * 0x44;
		srcName = (char*) (entOff - (int) srcName + (int) srcName);
		idx = entOff - (int) srcName;
		do {
			ch = *srcName;
			srcName[idx + 0x99ed64] = ch;
			srcName = srcName + 1;
		} while (ch);
		portraitId -= 0x639;
		*(int*) (entOff + 0x99ed94) = portraitId;
		*(int*) (entOff + 0x99ed98) = portraitId;
		*(int*) (entOff + 0x99ed9c) = portraitId;
		*(int*) (entOff + 0x99eda0) = portraitId;
		return (HEAD_SET*) (entOff + 0x99ed60);
	}
	if (*(char*) (entOff + gm_SlotTableKindView) == 0x11) {
		return &g_SpyHeadSets[(unsigned short) gm_RandomMod(3)];
	}
	if (roleIdByte) {
		gender = *(char*) (entOff + HEAD_GENDER);
		if (gender) {
			if (gender == 1) {
				headSet = gm_FemaleHeadSets;
			}
		}
		else {
			headSet = gm_MaleHeadSets;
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
	if (*(unsigned char*) (entOff + HEAD_SPECIAL)) {
		gender = *(char*) (entOff + HEAD_GENDER);
		if (gender) {
			if (gender == 1) {
				headSet = gm_WorkerFemaleHeadSets;
			}
		}
		else {
			headSet = gm_WorkerMaleHeadSets;
		}
		headEntry = (int*) headSet;
		do {
			if (*headEntry == 0) {
				if (idx <= 0x22) {
					return &headSet[idx];
				}
				break;
			}
			if (*headEntry == *(unsigned char*) (entOff + HEAD_SPECIAL)) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
			idx++;
			headEntry = (int*) ((char*) headEntry + 0x44);
		} while (idx < 0x23);
	}
	gender = *(char*) (entOff + HEAD_GENDER);
	if (!gender) {
		return gm_WorkerMaleHeadSets;
	}
	if (gender != 1) {
		return headSet;
	}
	return gm_WorkerFemaleHeadSets;
}
