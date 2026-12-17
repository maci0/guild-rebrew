#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/head_set.h"
extern int gm_SlotTableKindView[768];
extern unsigned char gm_EntityOccupationCode[1];

int gm_RandomMod(unsigned short n);
void gm_ResolveHeadSetIcons(HEAD_SET* hs);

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
	int rot;
	int dstOff;

	headSet = 0;
	idx = 0;
	entOff = entityIndex * 0x21c;
	if (!*(unsigned char*) (entOff + 0x7f4e04)) {
		if ((float) *(unsigned short*) (entOff + 0x7f4caa) < *(float*) (entOff + 0x7f4cc0)) {
			if (*(unsigned char*) (entOff + 0x7f4ca9) == 0) {
				headSet = (HEAD_SET*) 0x6905b8;
				goto done;
			}
			return (HEAD_SET*) 0x690600;
		}
	}
	srcName = (char*) (entOff + 0x7f4e94);
	if (*srcName && (portraitId = *(int*) (entOff + 0x7f4e2c)) != -1) {
		char ch;
		char* cp;
		char* dst;
		rot = *(int*) 0x773d60;
		idx = (rot + 1) % 8;
		*(int*) 0x773d60 = idx;
		entOff = idx * 0x44;
		cp = srcName;
		dst = (char*) (entOff + 0x99ed64);
		do {
			ch = *cp;
			*dst = ch;
			cp++;
			dst++;
		} while (ch);
		portraitId += -0x639;
		*(int*) (entOff + 0x99ed94) = portraitId;
		*(int*) (entOff + 0x99ed98) = portraitId;
		*(int*) (entOff + 0x99ed9c) = portraitId;
		*(int*) (entOff + 0x99eda0) = portraitId;
		return (HEAD_SET*) (entOff + 0x99ed60);
	}
	if (*(char*) (entOff + 0x7f4ca2) == 0x11) {
		dstOff = (gm_RandomMod(3) & 0xffff) * 0x44;
		return (HEAD_SET*) (dstOff + 0x6960a8);
	}
	if (*(unsigned char*) (entOff + 0x7f4e04)) {
		if (*(unsigned char*) (entOff + 0x7f4ca9) == 0) {
			headSet = (HEAD_SET*) 0x6918e8;
		}
		else if (*(unsigned char*) (entOff + 0x7f4ca9) == 1) {
			headSet = (HEAD_SET*) 0x693228;
		}
		headEntry = (int*) headSet;
		for (; idx < 0x5f; idx++, headEntry = (int*) ((char*) headEntry + 0x44)) {
			if (*headEntry == 0) {
				break;
			}
			if (*headEntry == *(unsigned char*) (entOff + 0x7f4e04)) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
		}
		return &headSet[idx];
	}
	if (*(unsigned char*) (entOff + 0x7f4e05)) {
		if (*(unsigned char*) (entOff + 0x7f4ca9) == 0) {
			headSet = (HEAD_SET*) 0x690648;
		}
		else if (*(unsigned char*) (entOff + 0x7f4ca9) == 1) {
			headSet = (HEAD_SET*) 0x690f98;
		}
		headEntry = (int*) headSet;
		do {
			if (*headEntry == 0) {
				break;
			}
			if (*headEntry == *(unsigned char*) (entOff + 0x7f4e05)) {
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
	if (*(unsigned char*) (entOff + 0x7f4ca9) == 0) {
		headSet = (HEAD_SET*) 0x690648;
	}
	else if (*(unsigned char*) (entOff + 0x7f4ca9) == 1) {
		headSet = (HEAD_SET*) 0x690f98;
	}
done:
	return headSet;
}
