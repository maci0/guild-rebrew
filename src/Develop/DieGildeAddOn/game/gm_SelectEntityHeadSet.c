#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/head_set.h"

int gm_RandomMod(unsigned short n);
void gm_ResolveHeadSetIcons(HEAD_SET* hs);

/* Next gm_PortraitHeadSets slot to overwrite. */
/* ADDRESS: GOLDTL 0x00773d60 */
/* ADDRESS: GOLDDETL 0x0071d080 */
int gm_HeadSetRotationIdx;

/* Head sets built from an entity's own model name and portrait. */
/* ADDRESS: GOLDTL 0x0099ed60 */
/* ADDRESS: GOLDDETL 0x00946e00 */
HEAD_SET gm_PortraitHeadSets[8];

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4e9560: addresses read from its body (D18) */
#define ADDR_7F4E94 0x79cf34
#else
#define ADDR_7F4E94 0x7f4e94
#endif
#if defined(REBREW_GOLDDETL)
#define HEAD_GENDER 0x79cd49
#define HEAD_PORTRAIT 0x79cecc
#define HEAD_SPECIAL 0x79cea5
#else
#define HEAD_GENDER 0x7f4ca9
#define HEAD_PORTRAIT 0x7f4e2c
#define HEAD_SPECIAL 0x7f4e05
#endif

/* ADDRESS: GOLDTL 0x004fda30 */
/* ADDRESS: GOLDDETL 0x004e9560 */
HEAD_SET* gm_SelectEntityHeadSet(unsigned int entityIndex)
{
	HEAD_SET* headSet;
	char* srcName;
	int* headEntry;
	int entOff;
	int idx;
	int portraitId;
	int dstOff;

	headSet = 0;
	idx = 0;
	entOff = entityIndex * 0x21c;
	if (!*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x164))) {
		if ((float) *(unsigned short*) (entOff + ((int) gm_EntitySlotTable + 0xa)) <
			*(float*) (entOff + ((int) gm_EntitySlotTable + 0x20))) {
			return *(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x9)) == 0 ? &gm_BoyHeadSet
																					  : &gm_GirlHeadSet;
		}
	}
	srcName = (char*) (entOff + ((int) gm_EntitySlotTable + 0x1f4));
	if (*srcName && (portraitId = *(int*) (entOff + ((int) gm_EntitySlotTable + 0x18c))) != -1) {
		char ch;
		char* cp;
		char* dst;
		gm_HeadSetRotationIdx = (gm_HeadSetRotationIdx + 1) % 8;
		idx = gm_HeadSetRotationIdx;
		cp = srcName;
		dst = gm_PortraitHeadSets[idx].name;
		do {
			ch = *cp;
			*dst = ch;
			cp++;
			dst++;
		} while (ch);
		portraitId += -0x639;
		gm_PortraitHeadSets[idx].head[0] = portraitId;
		gm_PortraitHeadSets[idx].head[1] = portraitId;
		gm_PortraitHeadSets[idx].head[2] = portraitId;
		gm_PortraitHeadSets[idx].head[3] = portraitId;
		return &gm_PortraitHeadSets[idx];
	}
	if (*(char*) (entOff + ((int) gm_EntitySlotTable + 0x2)) == 0x11) {
		dstOff = (gm_RandomMod(3) & 0xffff) * 0x44;
		return (HEAD_SET*) (dstOff + ((int) gm_SpyHeadSets));
	}
	if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x164))) {
		if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x9)) == 0) {
			headSet = (HEAD_SET*) gm_MaleHeadSets;
		}
		else if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x9)) == 1) {
			headSet = (HEAD_SET*) gm_FemaleHeadSets;
		}
		headEntry = (int*) headSet;
		for (; idx < 0x5f; idx++, headEntry = (int*) ((char*) headEntry + 0x44)) {
			if (*headEntry == 0) {
				break;
			}
			if (*headEntry == *(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x164))) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
		}
		return &headSet[idx];
	}
	if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x165))) {
		if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x9)) == 0) {
			headSet = (HEAD_SET*) gm_WorkerMaleHeadSets;
		}
		else if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x9)) == 1) {
			headSet = (HEAD_SET*) gm_WorkerFemaleHeadSets;
		}
		headEntry = (int*) headSet;
		do {
			if (*headEntry == 0) {
				break;
			}
			if (*headEntry == *(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x165))) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
			idx++;
			headEntry = (int*) ((char*) headEntry + 0x44);
		} while (idx < 0x23);
		if (idx < 0x23) {
			return &headSet[idx];
		}
	}
	if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x9)) == 0) {
		headSet = (HEAD_SET*) gm_WorkerMaleHeadSets;
	}
	else if (*(unsigned char*) (entOff + ((int) gm_EntitySlotTable + 0x9)) == 1) {
		headSet = (HEAD_SET*) gm_WorkerFemaleHeadSets;
	}
	return headSet;
}
