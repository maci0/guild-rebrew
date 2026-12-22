/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* txt_TextEntries[];
/* clang-format on */
extern char str_empty[];
extern char str_Building_name_too_long_s[27];

unsigned char* gm_StartFilteredEntitySearch(int, ...);
unsigned char* gm_FindNextFilteredEntity(void);
int gm_RandomMod(int);
void ReportClientMessage(char*);

#define BUILDING_NAME_FORMAT str_Building_name_too_long_s
#if defined(REBREW_GOLD)
#define BUILDING_NAME_TABLE ((int) txt_TextEntries + 0x1240)
#elif defined(REBREW_GOLDDETL)
#define BUILDING_NAME_TABLE ((int) txt_TextEntries + 0x1240)
#else
#define BUILDING_NAME_TABLE ((int) txt_TextEntries + 0x1240)
#endif

/* ADDRESS: GOLDTL 0x00515010 */
/* ADDRESS: GOLDDETL 0x004ffa80 */
/* ADDRESS: GOLDDE 0x00511890 */
void init_AssignBuildingNames(void)
{
	int cnt;
	char* volatile p;
	unsigned char* e;
	char* q;
	int i;
	char line[0x100];
	char tmp[0x200];
	char tbl[0x300];
	char msg[0x200];
	char* src;
	unsigned char* p2;
	int j;

	e = gm_StartFilteredEntitySearch(1, 6);
	while (e != 0) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category != 0x1c) {
			e[5] = str_empty[0];
		}
		e = gm_FindNextFilteredEntity();
	}
	e = gm_StartFilteredEntitySearch(1, 6);
	if (e == 0) {
		return;
	}
	do {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category != 0x1c) {
			e[5] = str_empty[0];
			cnt = 0;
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
						cnt++;
						strcpy(p, line);
						p += 0x40;
					}
					else {
						sprintf(msg, BUILDING_NAME_FORMAT, line);
					}
				}
			}
			if (cnt != 0) {
				q = tbl + (gm_RandomMod((unsigned char) cnt) & 0xffff) * 0x40;
				if (strlen(q) < 0x20) {
					strcpy((char*) (e + 5), q);
				}
				else {
					sprintf(tmp, BUILDING_NAME_FORMAT, q);
					ReportClientMessage(tmp);
				}
			}
		}
		e = gm_FindNextFilteredEntity();
	} while (e != 0);
}
