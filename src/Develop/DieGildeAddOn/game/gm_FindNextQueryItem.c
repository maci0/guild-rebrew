#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_773d8c, g_773d94, g_868058, g_69938c;
extern unsigned int g_699390;
extern unsigned short g_699394;
extern char gm_QueryActive;
extern unsigned char g_773d98, g_773d99, g_773d9a;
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
	if (lpObjektePROT) {
		goto haveprot;
	}
	return 0;
haveprot:
	p = (char*) gm_QueryCursor;
	if (p) {
		goto havecursor;
	}
	return 0;
havecursor:
	limit = g_773d8c;
	flag2 = g_773d99;
	if (gm_QueryActive) {
		gm_QueryActive = 0;
		if (flag2 && *(int*) (p + 0x14)) {
			count = g_868058;
			*(int*) (count * 4 + 0x8f9500) = *(int*) (p + 0x14);
			count++;
			g_868058 = count;
		}
		else {
			count = g_868058;
		}
		if (*(unsigned short*) p) {
			g_773d94 = 1;
		}
		goto match;
	}
	if (g_773d98) {
		p += 0x43;
		gm_QueryCursor = (unsigned short*) p;
		if (*(unsigned short*) p) {
			(g_773d94)++;
		}
		if (g_773d94 < limit) {
			while (1) {
				if (*(unsigned short*) p) {
					break;
				}
				p += 0x43;
				gm_QueryCursor = (unsigned short*) p;
			}
		}
	}
	if (g_773d94 < limit) {
		goto havlimit;
	}
	return 0;
havlimit:
	if (!g_773d98) {
		p = (char*) *(int*) (p + 0x3f);
		gm_QueryCursor = (unsigned short*) p;
		if (!p) {
			if (!flag2) {
				return 0;
			}
			count = g_868058;
			if (!count) {
				return 0;
			}
			p = (char*) *(int*) ((count--) * 4 + 0x8f94fc);
			g_868058 = count;
			gm_QueryCursor = (unsigned short*) p;
			if (*(int*) (p + 0x14)) {
				*(int*) (count * 4 + 0x8f9500) = *(int*) (p + 0x14);
				count++;
				g_868058 = count;
			}
			goto match;
		}
		if (flag2 && *(int*) (p + 0x14)) {
			count = g_868058;
			*(int*) (count * 4 + 0x8f9500) = *(int*) (p + 0x14);
			count++;
			g_868058 = count;
			goto match;
		}
	}
	count = g_868058;
match:
	if (g_773d94 < limit) {
		goto domatch;
	}
	return 0;
domatch:
	while (1) {
	matchloop:
		if (g_773d9a) {
			hit = 1;
		}
		if (g_69938c != 0x7fff) {
			if (*(unsigned short*) p != g_69938c) {
				goto fail;
			}
			hit = 1;
		}
		if (g_699390 != -1) {
			if (*(int*) (p + 2) != g_699390) {
				goto fail;
			}
			hit = 1;
		}
		if (g_699394 != 0xffff) {
			if (gm_GetEntityType((short*) p) != g_699394) {
				p = (char*) gm_QueryCursor;
				goto fail;
			}
			limit = g_773d8c;
			count = g_868058;
			flag2 = g_773d99;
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
		if (g_773d98) {
			p += 0x43;
			gm_QueryCursor = (unsigned short*) p;
			if (*(unsigned short*) p) {
				(g_773d94)++;
			}
			if (g_773d94 < limit) {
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
			g_868058 = count;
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
		g_868058 = count;
		gm_QueryCursor = (unsigned short*) p;
		if (*(int*) (p + 0x14)) {
			*(int*) ((count++) * 4 + 0x8f9500) = *(int*) (p + 0x14);
			g_868058 = count;
		}
	checkhit:
		if (hit) {
			return (int*) p;
		}
		if (g_773d94 > limit) {
			gm_QueryCursor = 0;
			return 0;
		}
		if ((unsigned int) p < (unsigned int) ((char*) lpObjekteINST + 0x14f218)) {
			goto matchloop;
		}
		gm_QueryCursor = 0;
		return 0;
	}
	return 0;
}
