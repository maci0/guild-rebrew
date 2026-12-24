/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* txt_TextEntries[];
/* clang-format on */
extern char str_empty[];

unsigned char* gm_StartFilteredEntitySearch(int, ...);
unsigned char* gm_FindNextFilteredEntity(void);
unsigned short gm_RandomMod(unsigned short);
void ReportMessage(char*);

#define BUILDING_NAME_FORMAT "Building name too long: %s"

typedef struct {
	char* name;
	char* unknown04;
	char* alias[12];
} BUILDING_NAME_ROW;

/* ADDRESS: GOLDTL 0x00515010 */
/* ADDRESS: GOLDDETL 0x004ffa80 */
/* ADDRESS: GOLDDE 0x00511890 */
void init_AssignBuildingNames(void)
{
	char tmp[0x200];
	char tbl[12][0x40];
	char msg[0x200];
	unsigned char* e;
	int i;
	int j;
	int cnt;

	for (e = gm_StartFilteredEntitySearch(1, 6); e; e = gm_FindNextFilteredEntity()) {
		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category != 0x1c) {
			e[5] = str_empty[0];
		}
	}
	for (e = gm_StartFilteredEntitySearch(1, 6); e; e = gm_FindNextFilteredEntity()) {
		char line[0x100];

		if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e].category == 0x1c) {
			continue;
		}
		e[5] = str_empty[0];
		cnt = 0;
		for (i = 0; i < 12; i++) {
			if (*((BUILDING_NAME_ROW*) &txt_TextEntries[1166])[*e].alias[i] == 0) {
				continue;
			}
			strcpy(line, ((BUILDING_NAME_ROW*) &txt_TextEntries[1166])[*e].alias[i]);
			for (j = 0; j < 0x100; j++) {
				if (lpGebaeudeINST[j * 0xa9] != 0 && strcmp((char*) &lpGebaeudeINST[j * 0xa9] + 5, line) == 0) {
					break;
				}
			}
			if (j < 0x100) {
				continue;
			}
			if (strlen(line) < 0x20) {
				strcpy(tbl[cnt++], line);
			}
			else {
				sprintf(msg, BUILDING_NAME_FORMAT, line);
			}
		}
		if (cnt) {
			char* q;

			q = tbl[gm_RandomMod((unsigned char) cnt)];
			if (strlen(q) < 0x20) {
				strcpy((char*) (e + 5), q);
			}
			else {
				sprintf(tmp, BUILDING_NAME_FORMAT, q);
				ReportMessage(tmp);
			}
		}
	}
}
