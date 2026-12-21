/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} Query;
/* SIZE 0x50 */

char* gm_LookupEntityRecordById(int);
int gm_CalcBecircenFavor(char*, char*, int);
void cm_RequestCopyEntityData(int, int, int, int);
void io_FormatTextBuffer(void*, int, ...);
int d2_OpenTargetPicker(Query*, char*, int, void*);

/* ADDRESS: GOLDDETL 0x005b8920 */
/* ADDRESS: GOLDDE 0x005cacd0 */
int gm_HandleBecircen(char* e, char* o)
{
	int r;
	int n;
	int v;
	char* p;

	r = 0;
	if (e[2] != 6 && e[2] != 7) {
		n = *(int*) (o + 4);
		if (*(int*) (e + 0x194) < n || n < 1 || n > 5) {
			return 0x60;
		}
		p = gm_LookupEntityRecordById(*(int*) (o + 0x214));
		if (p == 0) {
			return 0x60;
		}
		n = *(int*) (o + 4);
		v = gm_CalcBecircenFavor(e, p, n);
		cm_RequestModifyHealth(*(int*) (e + 4), -n);
		cm_RequestCopyEntityData(*(int*) (e + 4), ((ENTITY_SLOT*) p)->entity_id.s32, v, 1);
		return 0x10;
	}
	else {
		Query q;
		char buf[0x40];

		memset(&q, 0, sizeof(q));
		q.x4 = 0x400;
		q.x10 = 6;
		q.mask = gm_TargetPersonTypeMask;
		if (e[9] == 0) {
			io_FormatTextBuffer(buf, 0x1dae, 0x1daf);
		}
		else {
			io_FormatTextBuffer(buf, 0x1dae, 0x1db0);
		}
		if (d2_OpenTargetPicker(&q, buf, 0, (void*) d2_ShowBecircenDialog) != 0) {
			r = 1;
		}
	}
	return r;
}
