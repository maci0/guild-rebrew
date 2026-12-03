#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char* lpGebaeudePROT;
extern unsigned char* lpGebaeudeINST;
extern char str_empty[];

unsigned char* __cdecl gm_StartFilteredEntitySearch(int, ...);
unsigned char* __cdecl gm_FindNextFilteredEntity(void);
int __cdecl gm_RandomMod(int);
void __cdecl ReportClientMessage(char*);

#if defined(REBREW_GOLD)
#define BUILDING_NAME_TABLE 0x143b400
#define BUILDING_NAME_FORMAT ((char*)0x61ab0c)
#elif defined(REBREW_GOLDDE)
#define BUILDING_NAME_TABLE 0x144b4c0
#define BUILDING_NAME_FORMAT ((char*)0x643dbc)
#else
#define BUILDING_NAME_TABLE 0x14a6560
#define BUILDING_NAME_FORMAT ((char*)0x69983c)
#endif

/* ADDRESS: GOLDTL 0x00515010 */
/* ADDRESS: GOLDDE 0x004ffa80 */
void __cdecl init_AssignBuildingNames(void)
{
	int cnt;
	char* p;
	unsigned char* e;
	char* q;
	char line[0x100];
	char tmp[0x200];
	char tbl[0x300];
	char msg[0x200];
	char* src;
	unsigned char* p2;
	int i;
	int j;

	e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6);
	while (e != 0) {
		if (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*e].category != 0x1c) {
			e[5] = (unsigned char) str_empty[0];
		}
		e = (unsigned char*) gm_FindNextFilteredEntity();
	}
	e = (unsigned char*) gm_StartFilteredEntitySearch(1, 6);
	if (e == 0) {
		return;
	}
	do {
		if (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*e].category != 0x1c) {
			cnt = 0;
			e[5] = (unsigned char) str_empty[0];
			p = tbl;
			for (i = 0; i < 0xc; i++) {
				src = (char*) *(int*) ((i + (int) *e * 0xe) * 4 + BUILDING_NAME_TABLE);
				if (*src == 0) {
					continue;
				}
				strcpy(line, src);
				for (j = 0; j < 0x100; j++) {
					p2 = lpGebaeudeINST + j * 0xa9;
					if (*p2 != 0 && strcmp((char*) (p2 + 5), line) == 0) {
						break;
					}
				}
				if (j >= 0x100) {
					if (strlen(line) < 0x20) {
						char* dest = p;
						cnt++;
						p += 0x40;
						strcpy(dest, line);
					} else {
						sprintf(msg, BUILDING_NAME_FORMAT, line);
					}
				}
			}
			if (cnt != 0) {
				q = tbl + (gm_RandomMod((unsigned char) cnt) & 0xffff) * 0x40;
				if (strlen(q) >= 0x20) {
					sprintf(tmp, BUILDING_NAME_FORMAT, q);
					ReportClientMessage(tmp);
				} else {
					strcpy((char*) (e + 5), q);
				}
			}
		}
		e = (unsigned char*) gm_FindNextFilteredEntity();
	} while (e != 0);
}
