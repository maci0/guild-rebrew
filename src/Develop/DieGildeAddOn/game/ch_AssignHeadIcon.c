#if defined(REBREW_GOLD)
/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* SIZE 0x190 */
typedef struct Figure {
	unsigned short id;
	char pad2[2];
	unsigned int seed;
	char pad8[0x184 - 8];
	char* model;
	char pad188[4];
	int icon;
} Figure;

/* SIZE 0x44 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/head_set.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern char d3_Universes[];
extern char str_s_HEAD_i_s_ICON_bmp[22];
extern char str_zigeunermeister[16];
extern char str_s_HEAD_i_ICON_bmp[19];

HEAD_SET* gm_SelectEntityHeadSet(unsigned int player);
/* ADDRESS: GOLD 0x004fb890 */
void ch_AssignHeadIcon(Figure* f)
{
	char icon[0x80];
	int i;
	int j;
	int found;

	found = 0;
	if (f == 0) {
		return;
	}
	if (f->model != 0 && gm_HeadIconEntries != 0) {
		int lod;
		char* o;
		char* lst;
		char* name;

		if (*(char**) (f->model + 0x88) == d3_Universes) {
			return;
		}
		o = *(char**) (*(char**) (f->model + 0x34) + 0x1ec) + 0xf4;
		lst = *(char**) (o + 0x10);
		lod = *(unsigned char*) (o + 0x195);
		for (i = 0; i < *(int*) (lst + 0x1e0); i++) {
			if (found != 0) {
				return;
			}
			name = *(char**) (lst + 0x204) + (*(int*) (lst + 0x1e0) * lod + i) * 0x40;
			if (*name == 0) {
				continue;
			}
			if (strstr(name, "kopf") != 0 || strstr(name, "KOPF") != 0 || strstr(name, "HEAD") != 0 ||
				strstr(name, "head") != 0) {
				sprintf(icon, "%s_ICON.bmp", name);
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						found = 1;
						f->icon = j + 0x639;
						break;
					}
				}
			}
		}
		if (found != 0) {
			return;
		}
	}
	else {
		HEAD_SET* hs;
		int n;
		char base[0x80];
		char kind[0x80];
		char* p;

		hs = gm_SelectEntityHeadSet(f->id);
		n = 0;
		if (hs->head[0] == 0xff) {
			strcpy(base, hs->name);
			p = strrchr(base, '_');
			if (p != 0) {
				strcpy(kind, p + 1);
				*p = 0;
			}
			hs->head[0] = 0;
			for (i = 0; i < 4; i++) {
				sprintf(icon, str_s_HEAD_i_s_ICON_bmp, base, i, kind);
				if (strstr(base, str_zigeunermeister) != 0) {
					sprintf(icon, str_s_HEAD_i_ICON_bmp, base, i);
				}
				hs->head[i] = 0xff;
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						hs->head[i] = j;
						break;
					}
				}
			}
		}
		for (; n < 4; n++) {
			if (hs->head[n] == 0xff) {
				break;
			}
		}
		if (n != 0) {
			f->icon = hs->head[f->seed % n] + 0x639;
			return;
		}
	}
	f->icon = 0x639;
}
#else
/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x190 */
typedef struct Figure {
	unsigned short id;
	char pad2[2];
	unsigned int seed;
	char pad8[0x184 - 8];
	char* model;
	char pad188[4];
	int icon;
} Figure;

/* SIZE 0x44 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/head_set.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern char d3_Universes;
extern char str_s_HEAD_i_s_ICON_bmp[];
extern char str_zigeunermeister[];
extern char str_s_HEAD_i_ICON_bmp[];

HEAD_SET* gm_SelectEntityHeadSet(int id);

/* ADDRESS: GOLDTL 0x004fdfe0 */
/* ADDRESS: GOLDDE 0x004fb890 */
/* ADDRESS: GOLDDETL 0x004e9a60 */
void ch_AssignHeadIcon(Figure* f)
{
	char icon[0x80];
	int i;
	int j;
	int found;

	found = 0;
	if (f == 0) {
		return;
	}
	if (f->model != 0 && gm_HeadIconEntries != 0) {
		int lod;
		char* o;
		char* lst;
		char* name;

		if (*(char**) (f->model + 0x88) == &d3_Universes) {
			return;
		}
		o = *(char**) (*(char**) (f->model + 0x34) + 0x1ec) + 0xf4;
		lst = *(char**) (o + 0x318);
		lod = *(unsigned char*) (o + 0x4a1);
		for (i = 0; i < *(int*) (lst + 0x1e4) && found == 0; i++) {
			name = *(char**) (lst + 0x200) + (*(int*) (lst + 0x1e4) * lod + i) * 0x40;
			if (*name == 0) {
				continue;
			}
			if (strstr(name, "kopf") != 0 || strstr(name, "KOPF") != 0 || strstr(name, "HEAD") != 0 ||
				strstr(name, "head") != 0) {
				sprintf(icon, "%s_ICON.bmp", name);
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						found = 1;
						f->icon = j + 0x639;
						break;
					}
				}
			}
		}
		if (found != 0) {
			return;
		}
	}
	else {
		HEAD_SET* hs;
		int n;
		char base[0x80];
		char kind[0x80];
		char* p;

		hs = gm_SelectEntityHeadSet(f->id);
		n = 0;
		if (hs->head[0] == 0xff) {
			strcpy(base, hs->name);
			p = strrchr(base, '_');
			if (p != 0) {
				strcpy(kind, p + 1);
				*p = 0;
			}
			hs->head[0] = 0;
			for (i = 0; i < 4; i++) {
				sprintf(icon, str_s_HEAD_i_s_ICON_bmp, base, i, kind);
				if (strstr(base, str_zigeunermeister) != 0) {
					sprintf(icon, str_s_HEAD_i_ICON_bmp, base, i);
				}
				hs->head[i] = 0xff;
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						hs->head[i] = j;
						break;
					}
				}
			}
		}
		for (; n < 4; n++) {
			if (hs->head[n] == 0xff) {
				break;
			}
		}
		if (n != 0) {
			f->icon = hs->head[f->seed % n] + 0x639;
			return;
		}
	}
	f->icon = 0x639;
}
#endif
