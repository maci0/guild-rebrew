/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	unsigned short id;
	unsigned char x2;
	char pad3;
	int x4;
	char pad8[0x54];
	int x5c;
	int x60;
	int x64;
	int x68[5];
	char pad7c[0x1a0];
} Ent21c;
/* SIZE 0x21c */

#pragma pack(push, 1)
typedef struct {
	int id;
	char p4[0xe];
	int x12;
	char p16[0xf];
	unsigned int x25;
	char p29[4];
} Rec2d;
/* SIZE 0x2d */
#pragma pack(pop)

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Rec2d_9a3800 cm_CrimeRecords[512];

/* ADDRESS: GOLDDETL 0x004f5790 */
/* ADDRESS: GOLDDE 0x005075c0 */
int gm_CanDeleteEntity(unsigned char* p)
{
	int id;
	int i;
	int j;
	int found;
	int cnt;

	if (p[2] == 6 || p[2] == 7) {
		return 0;
	}
	id = *(int*) (p + 4);
	for (i = 0; i < 768; i++) {
		found = 0;
		cnt = 0;
		if (((Ent21c*) gm_EntitySlotTable)[i].x4 != id &&
			(((Ent21c*) gm_EntitySlotTable)[i].x2 == 6 || ((Ent21c*) gm_EntitySlotTable)[i].x2 == 7)) {
			if (((Ent21c*) gm_EntitySlotTable)[i].x5c == id || ((Ent21c*) gm_EntitySlotTable)[i].x60 == id ||
				((Ent21c*) gm_EntitySlotTable)[i].x64 == id) {
				return 0;
			}
			for (j = 0; j < 5; j++) {
				if (((Ent21c*) gm_EntitySlotTable)[i].x68[j] == id) {
					found |= 1;
					cnt++;
				}
				else if (((Ent21c*) gm_EntitySlotTable)[i].x68[j] != -1) {
					cnt++;
				}
			}
			if (found && cnt < 5) {
				return 0;
			}
		}
	}
	if (0x300 - gm_EntityCount < 0x20) {
		return 1;
	}
	for (i = 0; i < 512; i++) {
		if (((Rec2d*) cm_CrimeRecords)[i].x12 == id && ((Rec2d*) cm_CrimeRecords)[i].x25 != 0) {
			return 0;
		}
	}
	return 1;
}
