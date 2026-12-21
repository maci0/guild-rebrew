#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"

#include <string.h>
typedef struct House {
	char pad0[0x21c];
} House;
/* SIZE 0x21c */

typedef struct Query {
	int kind;
	char pad4[0x220 - 4];
} Query;
/* SIZE 0x220 */

extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_Spionage[];
extern char str_SPIONAGE[];

unsigned char* gm_LookupEntityRecordById(int id);
unsigned short gm_RandomMod(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int gm_CheckPrivilege(int k, House* h, Query* q);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);
int cm_SendSetHE(int, char*);

/* `close` is set in two if arms: one combined condition keeps it in a
 * register, three arms give it more slot weight than `o`. */
/* ADDRESS: GOLDDETL 0x00548360 */
/* ADDRESS: GOLD 0x00559f70 */
/* ADDRESS: GOLDDE 0x00559d20 */
void he_InitSpionage(char* u)
{
	Query q;
	BUILDING_RECORD* o;
	HE_ACTION_RECORD* e;
	unsigned char* p;
	House* h;
	int close;
	int count;
	int r;

	close = 0;
	count = 0;
	if (u[0x78] & 4) {
		return;
	}
	((HE_ACTION_RECORD*) u)->f_d8 = -1;
	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_c4.s32);
	if (p == 0) {
		((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
		return;
	}
	((HE_ACTION_RECORD*) u)->f_bc = gm_RandomMod(0x100);
	((HE_ACTION_RECORD*) u)->f_c0 = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	((HE_ACTION_RECORD*) u)->f_b8 = 0;
	((HE_ACTION_RECORD*) u)->f_b4.s32 = -1;
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
	for (e = (HE_ACTION_RECORD*) he_StartHandlungSearch(1, 0, 0x18); e != 0; e = (HE_ACTION_RECORD*) he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) u)->house == e->house && e->serial != ((HE_ACTION_RECORD*) u)->serial &&
			e->f_c4.s32 == ((HE_ACTION_RECORD*) u)->f_c4.s32) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
		if (e->f_d8 != -1) {
			count++;
		}
	}
	gm_ResolveEntityById((void**) (&o), 0, 0, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (o == 0) {
		((int (*)(House* h, int kind, __int64 f, int c, float r, int* out)) ai_FindEntityInFavorRange)(
			&((House*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house],
			6,
			gm_TargetPersonTypeMask,
			0,
			100.0f,
			(int*) (u + 0xac)
		);
		gm_ResolveEntityById((void**) (&o), 0, 0, ((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (o == 0) {
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			return;
		}
	}
	memset(&q, 0, sizeof(q));
	q.kind = 1;
	h = &((House*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house];
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0xc8) = gm_GameTime;
	if (gm_CheckPrivilege(0x26, h, &q) == 2) {
		gm_AddTime((pos14_7f4c00*) (u + 0xc8), (((HE_ACTION_RECORD*) u)->f_e8 + 4) * 24, 0, 0);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (u + 0xc8), (((HE_ACTION_RECORD*) u)->f_e8 + 3) * 24, 0, 0);
	}
	if (((char*) h)[2] == 6) { /* NOLINT(bugprone-branch-clone): Combining these branches loses the byte match. */
		close = 1;
	}
	else if (p[2] == 6 || p[2] == 7 || count < 8) {
		close = 1;
	}
	cm_SendLogAction(str_Spionage);
	if (close != 0) {
		((HE_ACTION_RECORD*) u)->f_d8 = cm_SendAllocCharacter(0x11, o->entity_id.s32, -1, 0, 0, 0, str_SPIONAGE);
		r = cm_SendSetHE(0, u);
	}
	else {
		*(pos14_7f4c00*) (u + 0x52) = *(pos14_7f4c00*) (u + 0xc8);
		r = cm_SendSetHE(4, u);
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = r;
	cm_SendTraceEnd(str_Spionage);
}
