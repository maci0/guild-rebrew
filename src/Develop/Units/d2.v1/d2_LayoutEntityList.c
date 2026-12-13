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
extern char str_ZZZZZZZZZ[10];
extern char str_AAAAAAAAA[10];
#define ADDR_6AAC58 ((int) str_ZZZZZZZZZ)
#define ADDR_6AAC5C ((int) (str_ZZZZZZZZZ + 4))
#define ADDR_6AAC60 ((int) (str_ZZZZZZZZZ + 8))
#define ADDR_6AAC64 ((int) str_AAAAAAAAA)
#define ADDR_6AAC68 ((int) (str_AAAAAAAAA + 4))
#define ADDR_6AAC6C ((int) (str_AAAAAAAAA + 8))
#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x589ed0: paired native operands (D18) */
#define ADDR_8680B4 0x810154
#else
#define ADDR_8680B4 0x8680b4
#endif
/* ADDRESS: GOLDTL 0x005a51c0 */
/* ADDRESS: GOLDDE 0x00589ed0 */
int d2_LayoutEntityList(unsigned char* entity)
{
	int* p;
	int i;
	volatile int slot;
	int k;
	int j;
	char* slot_ptr;
	char* prev_ptr;
	char* next_field;
	int sort_key;
	int slot_val;
	unsigned char cl;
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
	if (slot > 0) {
		slot_ptr = (char*) entity + 0xc;
		for (k = 1; k - 1 < slot; k++, slot_ptr += 0x1c) {
			if (k < slot) {
				prev_ptr = slot_ptr - 0xc;
				next_field = slot_ptr + 0x1c;
				j = slot - k;
				do {
					cl = gm_ActiveTownIndex;
					sort_key = *(unsigned short*) (ADDR_8680B4 + cl * 0x2f4);
					slot_val = *(int*) slot_ptr;
					if (slot_val == sort_key) {
						strcpy(name_a, "AAAAAAAAA");
					}
					else if (slot_val == 0) {
						strcpy(name_a, "ZZZZZZZZZ");
					}
					else {
						str = *(char**) ((char*) d2_ObjektNameTable + slot_val * 8);
						strcpy(name_a, str);
					}
					slot_val = *(int*) next_field;
					if (slot_val == sort_key) {
						strcpy(name_b, "AAAAAAAAA");
					}
					else if (slot_val == 0) {
						strcpy(name_b, "ZZZZZZZZZ");
					}
					else {
						str = *(char**) ((char*) d2_ObjektNameTable + slot_val * 8);
						strcpy(name_b, str);
					}
					cmp = strcmp(name_a, name_b);
					if (cmp == 1) {
						memcpy(tmp, prev_ptr, 0x1c);
						memcpy(prev_ptr, next_field - 0xc, 0x1c);
						memcpy(next_field - 0xc, tmp, 0x1c);
					}
					next_field += 0x1c;
				} while (--j);
			}
		}
	}
	if (slot > 0) {
		p = (int*) entity;
		off = 0;
		count = slot;
		do {
			int owner;
			int rec1;
			owner = p[0];
			if (owner != -1) {
				gbase = (int*) d2_CurrentWindow;
				obj_tbl = (int*) d2_Controls;
				d2_PositionControl(*&((D2_CONTROL_TL*) obj_tbl)[owner].x, *(int*) ((char*) gbase + 8) + off, owner);
				gbase = (int*) d2_CurrentWindow;
				obj_tbl = (int*) d2_Controls;
				rec1 = p[1];
				d2_PositionControl(
					*&((D2_CONTROL_TL*) obj_tbl)[rec1].x,
					*(int*) ((char*) gbase + 8) + off + 0x30,
					rec1
				);
				off += 0x4c;
			}
			p = (int*) ((char*) p + 0x1c);
		} while (--count);
	}
}
