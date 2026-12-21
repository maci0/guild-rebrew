/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
unsigned short* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);

int gm_CheckEntityType(char*);
unsigned short gm_RandomMod(unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004b9420 */
/* ADDRESS: GOLDTL 0x004b97d0 */
/* ADDRESS: GOLDDETL 0x004a7880 */
/* ADDRESS: GOLDDE 0x004b9420 */
int gm_HandleEntityMsg26(int* request)
{
	char* x2;
	char* x1;
	char* y;
	char* ys[8];
	char* ss[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	char* s;
	int n;
	int cnt;
	int r;

	n = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (s = he_StartHandlungSearch(1, 0, 0xf); s != 0 && n < 8; s = he_fn_Handlung()) {
		gm_ResolveEntityById(0, (void**) (&y), 0, *(int*) (s + 0xac));
		if (y != 0 && *(int*) (y + 0xa) == e->entity_index.u16) {
			gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
			gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
			if ((x1 != 0 && gm_CheckEntityType(x1) != 0) || (x2 != 0 && gm_CheckEntityType(x2) != 0)) {
				if ((x2 != 0 && x1 != 0 && *x2 != 'G') || *x1 != 'G') {
					ss[n] = s;
					ys[n] = y;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	cnt = gm_RandomMod(3) + 2;
	r = gm_RandomMod(n);
	s = ss[r];
	y = ys[r];
	gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
	gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
	if (x2 != 0 && x1 != 0) {
		io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, x2, x1, cnt);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x5ef, 0);
	}
	return 0;
}
