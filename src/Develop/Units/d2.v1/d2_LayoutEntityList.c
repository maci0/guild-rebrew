#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_CurrentWindow;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_ObjektNameTable[];
void d2_PositionControl(int, int, int);

/* Slot scan + descending name sort + exit-loop render.
 * Return contract: int, returns 0. Native leaves EAX as leftover (no
 * xor eax on any exit); the sole observed caller at 0x005a5744 ignores
 * EAX (overwrites at 0x005a574c). Return 0 documented as scoped
 * limitation, not native-evidenced void. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x589ed0: addresses read from its body (D18) */
#define ADDR_6AAC68 0x654de0
#else
#define ADDR_6AAC68 0x6aac68
#endif
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x589ed0: paired native operands (D18) */
#define ADDR_6AAC58 0x654dd0
#define ADDR_6AAC5C 0x654dd4
#define ADDR_6AAC60 0x654dd8
#define ADDR_6AAC64 0x654ddc
#define ADDR_6AAC6C 0x654de4
#define ADDR_8680B4 0x810154
#else
#define ADDR_6AAC58 0x6aac58
#define ADDR_6AAC5C 0x6aac5c
#define ADDR_6AAC60 0x6aac60
#define ADDR_6AAC64 0x6aac64
#define ADDR_6AAC6C 0x6aac6c
#define ADDR_8680B4 0x8680b4
#endif
/* ADDRESS: GOLDTL 0x005a51c0 */
/* ADDRESS: GOLDDE 0x00589ed0 */
int d2_LayoutEntityList(unsigned char* entity)
{
	int* p;
	int i;
	int slot;
	int k;
	int j;
	int remaining;
	char* slot_ptr;
	char* prev_ptr;
	char* next_field;
	char* next_record;
	unsigned short sort_key;
	int slot_val;
	unsigned char* byte_idx;
	int cl;
	char name_a[0x80];
	char name_b[0x80];
	char tmp[0x1c];
	int* gbase;
	int* obj_tbl;
	int off;
	int count;
	char* str;
	int cmp;

	slot = 0;
	p = (int*) (entity + 0x1a4);
	i = 0xf;
	do {
		if (p[3] != 0 && p[0] != -1) {
			slot = i + 1;
			break;
		}
		i--;
		p = (int*) ((char*) p - 0x1c);
	} while (i >= 0);
	if (slot <= 0)
		return 0;
	slot_ptr = (char*) entity + 0xc;
	for (k = 1; k < slot; k++) {
		remaining = slot - k;
		prev_ptr = slot_ptr - 0xc;
		next_field = slot_ptr + 0x1c;
		j = remaining;
		while (j > 0) {
			byte_idx = &gm_ActiveTownIndex;
			cl = *byte_idx;
			sort_key = *(unsigned short*) (ADDR_8680B4 + cl * 0x2f4);
			slot_val = *(int*) slot_ptr;
			if (slot_val == (int) sort_key) {
				*(int*) name_a = *(int*) ADDR_6AAC64;
				*(int*) (name_a + 4) = *(int*) ADDR_6AAC68;
				*(unsigned short*) (name_a + 8) = *(unsigned short*) ADDR_6AAC6C;
			} else if (slot_val == 0) {
				*(int*) name_a = *(int*) ADDR_6AAC58;
				*(int*) (name_a + 4) = *(int*) ADDR_6AAC5C;
				*(unsigned short*) (name_a + 8) = *(unsigned short*) ADDR_6AAC60;
			} else {
				str = *(char**) ((char*) d2_ObjektNameTable + slot_val * 8);
				strcpy(name_a, str);
			}
			slot_val = *(int*) next_field;
			if (slot_val == (int) sort_key) {
				*(int*) name_b = *(int*) ADDR_6AAC64;
				*(int*) (name_b + 4) = *(int*) ADDR_6AAC68;
				*(unsigned short*) (name_b + 8) = *(unsigned short*) ADDR_6AAC6C;
			} else if (slot_val == 0) {
				*(int*) name_b = *(int*) ADDR_6AAC58;
				*(int*) (name_b + 4) = *(int*) ADDR_6AAC5C;
				*(unsigned short*) (name_b + 8) = *(unsigned short*) ADDR_6AAC60;
			} else {
				str = *(char**) ((char*) d2_ObjektNameTable + slot_val * 8);
				strcpy(name_b, str);
			}
			cmp = strcmp(name_a, name_b);
			if (cmp == 1) {
				next_record = next_field - 0xc;
				memcpy(tmp, prev_ptr, 0x1c);
				memcpy(prev_ptr, next_record, 0x1c);
				memcpy(next_record, tmp, 0x1c);
			}
			next_field += 0x1c;
			j--;
		}
		slot_ptr += 0x1c;
	}
	p = (int*) entity;
	off = 0;
	count = slot;
	while (count > 0) {
		int owner;
		int rec1;
		owner = p[0];
		rec1 = p[1];
		if (owner != -1) {
			gbase = (int*) d2_CurrentWindow;
			obj_tbl = (int*) d2_Controls;
			d2_PositionControl(*&((D2_CONTROL_TL*)obj_tbl)[owner].x, *(int*) ((char*) gbase + 8) + off, owner);
			gbase = (int*) d2_CurrentWindow; obj_tbl = (int*) d2_Controls; rec1 = p[1];
			d2_PositionControl(*&((D2_CONTROL_TL*)obj_tbl)[rec1].x, *(int*) ((char*) gbase + 8) + off + 0x30, rec1);
			off += 0x4c;
		}
		p = (int*) ((char*) p + 0x1c);
		count--;
	}
	return 0;
}
