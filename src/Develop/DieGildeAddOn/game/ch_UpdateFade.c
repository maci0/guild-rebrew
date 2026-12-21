/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct Col {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Col;
/* SIZE 0x4 */

typedef struct {
	char* ent;
	char pad4[0x7c];
} Hit;
/* SIZE 0x80 */

typedef struct {
	char pad0[0xc];
	int started;
	char pad10[4];
	char* ent;
	char pad18[0x30 - 0x18];
	int fade_in;
	char pad34[0x50 - 0x34];
	float start;
} Fade;
/* SIZE 0x54 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void ch_SetVisible(char*, int);
void d3_ChangeObjectTransparency(char*, int, Col);

/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_queue.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0040a930 */
/* ADDRESS: GOLDDE 0x0040ac00 */
void ch_UpdateFade(Fade* f)
{
	char* e;
	Col col;
	float alpha;
	Hit hit;

	e = f->ent;
	if (f->started == 0) {
		if (*(int*) (*(char**) (e + 0x34) + 0x1cc) == 0) {
			ch_RemoveQueueEntry((char*) (f));
			return;
		}
		if (ch_RenderSceneId != *(int*) (e + 0x2c) || ch_RenderSectorId != *(int*) (e + 0x30)) {
			if (*(int*) (e + 0x2c) != -1) {
				ch_SetVisible(e, 0);
			}
			else {
				ch_SetVisible(e, f->fade_in);
			}
			ch_RemoveQueueEntry((char*) (f));
			return;
		}
		ch_SetVisible(e, 1);
		memset(&col, 0, sizeof(col));
		col.c &= 0xfe;
		col.a = 0xff;
		d3_ChangeObjectTransparency(*(char**) (e + 0x34), *(int*) (*(char**) (e + 0x34) + 0x1cc), col);
		if (*(char***) (e + 0x124) != 0) {
			d3_ChangeObjectTransparency(**(char***) (e + 0x124), *(int*) (**(char***) (e + 0x124) + 0x1cc), col);
		}
		if (*(char**) (e + 0x22c) != 0) {
			d3_ChangeObjectTransparency(*(char**) (e + 0x22c), *(int*) (*(char**) (e + 0x22c) + 0x1cc), col);
		}
		f->start = (ch_UpdateTime - 1);
		*(unsigned short*) (e + 0x8c) = (*(unsigned short*) (e + 0x8c) & 0xbfff) | 0x40;
	}
	alpha = f->fade_in == 0 ? 1.0f - (ch_UpdateTime - f->start) * 0.02f : (ch_UpdateTime - f->start) * 0.02f;
	if (!(alpha > 0.0f)) {
		alpha = 0.0f;
	}
	else if (!(alpha < 1.0f)) {
		alpha = 1.0f;
	}
	if (*(int*) (e + 0x88) == d3_ActiveScene && f->fade_in != 0 && (*(unsigned short*) (e + 0x8c) & 0x4000) == 0 &&
		alpha < 0.1 && ch_FindNearbyCharacters(e, &hit.ent, 30.0f) != 0) {
		f->start = (ch_UpdateTime - 1);
		*(unsigned short*) (hit.ent + 0x8c) |= 0x4000;
		ch_InsertAction(e, (char*) f, 0x3b, 0x4b);
		return;
	}
	alpha *= 255.0f;
	memset(&col, 0, sizeof(col));
	col.c &= 0xfe;
	col.a = alpha;
	if (alpha != 255.0f && alpha != 0.0f) {
		d3_ChangeObjectTransparency(*(char**) (e + 0x34), *(int*) (*(char**) (e + 0x34) + 0x1cc), col);
		if (*(char***) (e + 0x124) != 0) {
			d3_ChangeObjectTransparency(**(char***) (e + 0x124), *(int*) (**(char***) (e + 0x124) + 0x1cc), col);
		}
		if (*(char**) (e + 0x22c) != 0) {
			d3_ChangeObjectTransparency(*(char**) (e + 0x22c), *(int*) (*(char**) (e + 0x22c) + 0x1cc), col);
		}
	}
	if (alpha == 0.0f || alpha == 255.0f) {
		*(unsigned short*) (e + 0x8c) &= 0xffbf;
		col.c &= 0xfe;
		col.a = 0xff;
		d3_ChangeObjectTransparency(*(char**) (e + 0x34), *(int*) (*(char**) (e + 0x34) + 0x1cc), col);
		if (*(char***) (e + 0x124) != 0) {
			d3_ChangeObjectTransparency(**(char***) (e + 0x124), *(int*) (**(char***) (e + 0x124) + 0x1cc), col);
		}
		if (*(char**) (e + 0x22c) != 0) {
			d3_ChangeObjectTransparency(*(char**) (e + 0x22c), *(int*) (*(char**) (e + 0x22c) + 0x1cc), col);
		}
		if (alpha == 0.0f) {
			ch_SetVisible(e, 0);
		}
		else if (alpha == 255.0f) {
			ch_SetVisible(e, 1);
		}
		ch_RemoveQueueEntry((char*) (f));
	}
}
