/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
typedef struct Query {
	int kind;
	int a;
	int b;
	char padc[0x214 - 0xc];
	int c;
	int d;
	char* p;
} Query;
/* SIZE 0x220 */

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
char* gm_LookupEntityRecordById(int id);
int gm_CheckPrivilege(int k, char* e, Query* q);

/* ADDRESS: GOLDDETL 0x00498400 */
/* ADDRESS: GOLDDE 0x004a9fa0 */
int ai_ExecuteAmtAction(char* entity, char* cmd, char* params)
{
	Query query;
	HE_ACTION_RECORD* r;
	int k;

	if (*cmd != 0x10) {
		return 0;
	}
	memset(&query, 0, sizeof(query));
	query.p = 0;
	if ((*(int*) (entity + 0x1c8) & 0x100) && *(int*) (cmd + 8) == 4) {
		for (r = he_StartHandlungSearch(1, 0, 0x45); r != 0; r = he_fn_Handlung()) {
			if (r->f_ac.s32 == *(int*) (entity + 4)) {
				break;
			}
		}
		if (r == 0) {
			return 0;
		}
		query.p = gm_LookupEntityRecordById(r->f_b0);
	}
	query.kind = *(int*) (cmd + 8);
	k = *(int*) (cmd + 4);
	switch (k) {
	case 0x13:
	case 0x14:
		query.a = *(int*) (params + 4);
		query.b = *(int*) (params + 8);
		break;
	case 0x1c:
		query.c = *(int*) (params + 4);
		query.a = *(int*) (params + 8);
		break;
	case 0x27:
		query.c = *(int*) (params + 4);
		break;
	case 0x25:
	case 0x28:
	case 0x2a:
		query.c = *(int*) (params + 4);
		query.d = *(int*) (params + 8);
		break;
	case 0x2b:
		query.a = *(int*) (cmd + 0x10);
		break;
	case 0x12:
	case 0x2c:
	case 0x31:
	case 0x32:
	case 0x35:
	case 0x37:
		query.c = *(int*) (params + 4);
		break;
	case 0x1d:
	case 0x21:
	case 0x24:
	case 0x29:
	case 0x2d:
		break;
	default:
		return 0;
	}
	return !(gm_CheckPrivilege(k, entity, &query) & 0x60);
}
