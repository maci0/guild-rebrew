#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_773d8c, gm_QueryResultCount, gm_QueryMatchCount, gm_QueryFilterMaxId;
extern unsigned int gm_QueryFilterOwner;
extern unsigned short gm_QueryFilterType;
extern char gm_QueryActive;
extern unsigned char gm_QueryFilterFlag1, gm_QueryFilterFlag2, gm_QueryFilterFlag3;
extern unsigned short* gm_QueryCursor;
#include "Develop/DieGildeAddOn/game/object_prototype.h"
/* ADDRESS: GOLDTL 0x00502a20 */
int* gm_FindNextQueryItem(void)
{
	register char hit;
	char* p;
	register int limit;
	register unsigned char flag2;
	register int count;

	hit = 0;
	if (!lpObjektePROT) {
		return 0;
	}
	p = (char*) gm_QueryCursor;
	if (!p) {
		return 0;
	}
	limit = g_773d8c;
	flag2 = gm_QueryFilterFlag2;
	if (gm_QueryActive) {
		gm_QueryActive = 0;
		if (flag2 && *(int*) (p + 0x14)) {
			count = gm_QueryMatchCount;
			*(int*) (count * 4 + 0x8f9500) = *(int*) (p + 0x14);
			count++;
			gm_QueryMatchCount = count;
		}
		else {
			count = gm_QueryMatchCount;
		}
		if (*(unsigned short*) p) {
			gm_QueryResultCount = 1;
		}
		goto match;
	}
	if (gm_QueryFilterFlag1) {
		p += 0x43;
		gm_QueryCursor = (unsigned short*) p;
		if (*(unsigned short*) p) {
			(gm_QueryResultCount)++;
		}
		if (gm_QueryResultCount < limit) {
			while (1) {
				if (*(unsigned short*) p) {
					break;
				}
				p += 0x43;
				gm_QueryCursor = (unsigned short*) p;
			}
		}
	}
	if (gm_QueryResultCount >= limit) {
		return 0;
	}
	if (!gm_QueryFilterFlag1) {
		p = (char*) *(int*) (p + 0x3f);
		gm_QueryCursor = (unsigned short*) p;
		if (p) {
			if (flag2 && *(int*) (p + 0x14)) {
				count = gm_QueryMatchCount;
				*(int*) (count * 4 + 0x8f9500) = *(int*) (p + 0x14);
				count++;
				gm_QueryMatchCount = count;
				goto match;
			}
		}
		else {
			if (!flag2) {
				return 0;
			}
			count = gm_QueryMatchCount;
			if (!count) {
				return 0;
			}
			p = (char*) *(int*) ((count--) * 4 + 0x8f94fc);
			gm_QueryMatchCount = count;
			gm_QueryCursor = (unsigned short*) p;
			if (*(int*) (p + 0x14)) {
				*(int*) (count * 4 + 0x8f9500) = *(int*) (p + 0x14);
				count++;
				gm_QueryMatchCount = count;
			}
			goto match;
		}
	}
	count = gm_QueryMatchCount;
match:
	if (gm_QueryResultCount >= limit) {
		return 0;
	}
	while (1) {
	matchloop:
		if (gm_QueryFilterFlag3) {
			hit = 1;
		}
		if (gm_QueryFilterMaxId != 0x7fff) {
			if (*(unsigned short*) p != gm_QueryFilterMaxId) {
				goto fail;
			}
			hit = 1;
		}
		if (gm_QueryFilterOwner != -1) {
			if (*(int*) (p + 2) != gm_QueryFilterOwner) {
				goto fail;
			}
			hit = 1;
		}
		if (gm_QueryFilterType != 0xffff) {
			if (gm_GetEntityType((short*) p) != gm_QueryFilterType) {
				p = (char*) gm_QueryCursor;
				goto fail;
			}
			limit = g_773d8c;
			count = gm_QueryMatchCount;
			flag2 = gm_QueryFilterFlag2;
			p = (char*) gm_QueryCursor;
			hit = 1;
		}
		if (*(char*) &gm_QueryFilterState != -1) {
			if (*(((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) p])) !=
				*(char*) &gm_QueryFilterState) {
				goto fail;
			}
			hit = 1;
			goto decide;
		}
		if (!hit) {
			goto fail;
		}
		goto decide;
	fail:
		hit = 0;
		if (gm_QueryFilterFlag1) {
			p += 0x43;
			gm_QueryCursor = (unsigned short*) p;
			if (*(unsigned short*) p) {
				(gm_QueryResultCount)++;
			}
			if (gm_QueryResultCount < limit) {
				while (1) {
					if (*(unsigned short*) p) {
						break;
					}
					p += 0x43;
					gm_QueryCursor = (unsigned short*) p;
				}
			}
			goto decide;
		}
		p = (char*) *(int*) (p + 0x3f);
		gm_QueryCursor = (unsigned short*) p;
		if (!p) {
			goto unlink;
		}
		if (flag2 && *(int*) (p + 0x14)) {
			*(int*) ((count++) * 4 + 0x8f9500) = *(int*) (p + 0x14);
			gm_QueryMatchCount = count;
		}
	decide:
		if (p) {
			goto checkhit;
		}
	unlink:
		if (!flag2) {
			return 0;
		}
		if (!count) {
			return 0;
		}
		p = (char*) *(int*) ((count--) * 4 + 0x8f94fc);
		gm_QueryMatchCount = count;
		gm_QueryCursor = (unsigned short*) p;
		if (*(int*) (p + 0x14)) {
			*(int*) ((count++) * 4 + 0x8f9500) = *(int*) (p + 0x14);
			gm_QueryMatchCount = count;
		}
	checkhit:
		if (hit) {
			return (int*) p;
		}
		if (gm_QueryResultCount > limit) {
			goto out;
		}
		if ((unsigned int) p < (unsigned int) ((char*) lpObjekteINST + 0x14f218)) {
			goto matchloop;
		}
	out:
		gm_QueryCursor = 0;
		return 0;
	}
	return 0;
}
