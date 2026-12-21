/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern int gm_TargetPersonTypeMask;
extern int gm_TargetPersonFilter;

int gm_LookupEntityRecordById(unsigned int);
unsigned short gm_RandomMod(unsigned short);
void cm_SendCopyEntityData(void*);
void io_FormatTextBuffer(char*, int);
int d2_OpenTargetPicker(void*, char*, int, void*);
/* Two dialog outcomes: the shop path builds a 0xf8-byte request record from
 * the owner id and four random-range globals; the quest path fills a
 * five-dword descriptor and looks up the record for id 0x1d66. */

typedef struct {
	unsigned char pad00[4];
	char type;
	unsigned char pad05[3];
	int actor_a;
	int actor_b;
	unsigned char pad10[0x18];
	pos14_7f4c00 time;
	char flag36;
	unsigned char pad37[0x21];
	int actor_c;
	int target_id;
	unsigned short id;
	unsigned short owner;
	unsigned char pad64[0x94];
} DuelRec;
/* ADDRESS: GOLDTL 0x005d6030 */
/* ADDRESS: GOLDDETL 0x005b7890 */
/* ADDRESS: GOLDDE 0x005c9c50 */
int gm_RunDuelChallengeAction(char* actor, char* request)
{
	unsigned int init[20];
	char name[64];
	unsigned short owner;
	int found;
	unsigned short id;
	int ret;
	int actor_id;

	ret = 2;
	if (*(unsigned char*) (actor + 2) != 6 && *(unsigned char*) (actor + 2) != 7) {
		found = gm_LookupEntityRecordById(*(unsigned int*) (request + 0x214));
		if (found == 0) {
			return 0x60;
		}
		{
			DuelRec rec;

			owner = gm_RandomMod(9);
			owner += 0x1d76;
			id = gm_RandomMod(9);
			id += 0x1d6d;
			memset(&rec, 0, sizeof(rec));
			actor_id = *(int*) (actor + 4);
			rec.type = 0x47;
			rec.flag36 = 2;
			rec.time = gm_GameTime;
			rec.actor_a = actor_id;
			rec.actor_b = actor_id;
			rec.actor_c = actor_id;
			rec.id = id;
			rec.owner = owner;
			rec.target_id = *(int*) (found + 4);
			cm_SendCopyEntityData(&rec);
			cm_RequestModifyHealth(*(int*) (actor + 4), -2);
			return 0x10;
		}
	}
	memset(init, 0, sizeof(init));
	init[1] = 0x400;
	init[4] = 6;
	init[2] = gm_TargetPersonTypeMask;
	init[3] = gm_TargetPersonFilter;
	io_FormatTextBuffer(name, 0x1d66);
	found = d2_OpenTargetPicker(init, name, 0, (void*) d2_ShowDuelChallengeDialog);
	if (found != 0 && (*(unsigned int*) (found + 0x1c8) & 0x400) != 0) {
		ret = 0x81;
	}
	return ret;
}
