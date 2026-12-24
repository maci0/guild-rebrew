/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdio.h>
/* clang-format on */

typedef struct {
	float speed;
	int ticks;
	int handle;
	char* owner;
	int arg;
} Timer14;
/* SIZE 0x14 */

extern Timer14 d3_ActionTimers[16];

char d3_GetObjectScreenRect(void*, int*);
void d2_PositionControl(int x, int y, int slot);
void d2_SetSlotVisibility(int slot, int flag);

/* ADDRESS: GOLDTL 0x004cfca0 */
/* ADDRESS: GOLDDETL 0x004bd180 */
/* ADDRESS: GOLD 0x004cee20 */
/* ADDRESS: GOLDDE 0x004cee20 */
void d2_UpdateFloatingStatTexts(void)
{
	int r[4];
	char buf[64];
	int i;
	int px;
	int py;
	char* owner;

	for (i = 0; i < 16; i++) {
		if (d3_ActionTimers[i].ticks == 0) {
			continue;
		}
		owner = d3_ActionTimers[i].owner;
		if (!d3_GetObjectScreenRect((void*) *(int*) (*(char**) (owner + 0x184) + 0x34), r)) {
			if (d3_ActionTimers[i].handle != -1) {
				d2_SetSlotVisibility(d3_ActionTimers[i].handle, 0);
			}
			return;
		}
		px = r[0] + 0x10;
		py = r[1] - 0x30;
		if (d3_ActionTimers[i].handle == -1) {
			if (d3_ActionTimers[i].arg == 1) {
				sprintf(buf, "%c-%i%c", 0x5c, d3_ActionTimers[i].ticks, 0x5d);
			}
			else if (d3_ActionTimers[i].arg == 2) {
				sprintf(buf, "%c-%i%c", 0x5e, d3_ActionTimers[i].ticks, 0x5f);
			}
			else {
				sprintf(buf, "-%i", d3_ActionTimers[i].ticks);
			}
			d3_ActionTimers[i].handle = d2_CreateShowTxtElement(px, ((float) py + d3_ActionTimers[i].speed), buf);
		}
		else {
			d2_PositionControl(px, ((float) py + d3_ActionTimers[i].speed), d3_ActionTimers[i].handle);
		}
		if (d3_ActionTimers[i].handle != -1) {
			d2_SetSlotVisibility(d3_ActionTimers[i].handle, 1);
		}
		d3_ActionTimers[i].speed = d3_ActionTimers[i].speed - 0.5;
		if (d3_ActionTimers[i].speed <= 0.0f) {
			d2_DestroyElement(d3_ActionTimers[i].handle);
			d3_ActionTimers[i].ticks = 0;
			d3_ActionTimers[i].handle = -1;
			d3_ActionTimers[i].owner = 0;
		}
	}
}
