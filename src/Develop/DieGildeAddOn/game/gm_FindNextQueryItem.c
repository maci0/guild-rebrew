#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_773d8c, gm_QueryResultCount, gm_QueryMatchCount, gm_QueryFilterMaxId;
extern unsigned int gm_QueryFilterOwner;
extern unsigned short gm_QueryFilterType;
extern char gm_QueryActive;
extern unsigned char gm_QueryFilterFlag1, gm_QueryFilterFlag2, gm_QueryFilterFlag3;
extern unsigned short* gm_QueryCursor;
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern int g_8f9500[], g_8f94fc[];
/* ADDRESS: GOLDTL 0x00502a20 */
int* gm_FindNextQueryItem(void)
{
	register char hit;
	unsigned short* next;

	hit = 0;
	if (!lpObjektePROT) {
		return 0;
	}
	if (!gm_QueryCursor) {
		return (int*) gm_QueryCursor;
	}
	if (gm_QueryActive) {
		gm_QueryActive = 0;
		if (gm_QueryFilterFlag2 && *(int*) ((char*) gm_QueryCursor + 0x14)) {
			g_8f9500[gm_QueryMatchCount] = *(int*) ((char*) gm_QueryCursor + 0x14);
			gm_QueryMatchCount++;
		}
		if (*gm_QueryCursor) {
			gm_QueryResultCount = 1;
		}
		goto match;
	}
	if (gm_QueryFilterFlag1) {
		gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
		if (*gm_QueryCursor) {
			(gm_QueryResultCount)++;
		}
		if (gm_QueryResultCount < g_773d8c) {
			while (1) {
				if (*gm_QueryCursor) {
					break;
				}
				gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
			}
		}
	}
	if (gm_QueryResultCount >= g_773d8c) {
		return 0;
	}
	if (!gm_QueryFilterFlag1) {
		gm_QueryCursor = *(unsigned short**) ((char*) gm_QueryCursor + 0x3f);
		if (gm_QueryCursor) {
			if (gm_QueryFilterFlag2 && *(int*) ((char*) gm_QueryCursor + 0x14)) {
				g_8f9500[gm_QueryMatchCount] = *(int*) ((char*) gm_QueryCursor + 0x14);
				gm_QueryMatchCount++;
				goto match;
			}
		}
		else {
			if (!gm_QueryFilterFlag2 || !gm_QueryMatchCount) {
				return 0;
			}
			next = (unsigned short*) g_8f94fc[gm_QueryMatchCount];
			gm_QueryMatchCount--;
			gm_QueryCursor = next;
			if (*(int*) ((char*) gm_QueryCursor + 0x14)) {
				g_8f9500[gm_QueryMatchCount] = *(int*) ((char*) gm_QueryCursor + 0x14);
				gm_QueryMatchCount++;
			}
			goto match;
		}
	}
match:
	if (gm_QueryResultCount >= g_773d8c) {
		return 0;
	}
	while (1) {
	matchloop:
		if (gm_QueryFilterFlag3) {
			hit = 1;
		}
		if (gm_QueryFilterMaxId != 0x7fff) {
			if (*gm_QueryCursor != gm_QueryFilterMaxId) {
				goto fail;
			}
			hit = 1;
		}
		if (gm_QueryFilterOwner != -1) {
			if (*(int*) ((char*) gm_QueryCursor + 2) != gm_QueryFilterOwner) {
				goto fail;
			}
			hit = 1;
		}
		if (gm_QueryFilterType != 0xffff) {
			if (gm_GetEntityType((short*) gm_QueryCursor) != gm_QueryFilterType) {
				goto fail;
			}
			hit = 1;
		}
		if (gm_QueryFilterState != 0xff) {
			if ((unsigned char) lpObjektePROT[*gm_QueryCursor * 65] == gm_QueryFilterState) {
				hit = 1;
				goto decide;
			}
			goto fail;
		}
		goto check;
	fail:
		hit = 0;
	check:
		if (hit) {
			goto decide;
		}
		if (gm_QueryFilterFlag1) {
			gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
			if (*gm_QueryCursor) {
				(gm_QueryResultCount)++;
			}
			if (gm_QueryResultCount < g_773d8c) {
				while (1) {
					if (*gm_QueryCursor) {
						break;
					}
					gm_QueryCursor = (unsigned short*) ((char*) gm_QueryCursor + 0x43);
				}
			}
			goto decide;
		}
		gm_QueryCursor = *(unsigned short**) ((char*) gm_QueryCursor + 0x3f);
		if (!gm_QueryCursor) {
			goto unlink;
		}
		if (gm_QueryFilterFlag2 && *(int*) ((char*) gm_QueryCursor + 0x14)) {
			g_8f9500[gm_QueryMatchCount++] = *(int*) ((char*) gm_QueryCursor + 0x14);
		}
	decide:
		if (gm_QueryCursor) {
			goto checkhit;
		}
	unlink:
		if (!gm_QueryFilterFlag2) {
			return 0;
		}
		if (!gm_QueryMatchCount) {
			return 0;
		}
		next = (unsigned short*) g_8f94fc[gm_QueryMatchCount];
		gm_QueryMatchCount--;
		gm_QueryCursor = next;
		if (*(int*) ((char*) gm_QueryCursor + 0x14)) {
			g_8f9500[gm_QueryMatchCount++] = *(int*) ((char*) gm_QueryCursor + 0x14);
		}
	checkhit:
		if (hit) {
			break;
		}
		if (gm_QueryResultCount > g_773d8c) {
			goto out;
		}
		if ((unsigned int) gm_QueryCursor < (unsigned int) ((char*) lpObjekteINST + 0x14f218)) {
			goto matchloop;
		}
	out:
		gm_QueryCursor = 0;
		break;
	}
	return (int*) gm_QueryCursor;
}
