typedef struct Anim {
	void* seq;
	unsigned char frame;
	unsigned char b5;
	unsigned short w6;
	int looping;
	char running;
	char padd;
	short x;
	short y;
	short pad12;
} Anim;
/* SIZE 0x14 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Anim_100e7a0 d2_AnimationSlots[0x30];

void d2_DrawDimmedSpriteFrame(int x, int y, int tex, void* seq, int frame);
void d2_DrawSpriteFromSet(int x, int y, int tex, void* seq, int frame);

/* ADDRESS: GOLDTL 0x0047cd70 */
/* ADDRESS: GOLDDETL 0x0046bd40 */
void d2_DrawAnimationSlot(int i, int tex)
{
	short x;
	short y;

	if (((Anim*) d2_AnimationSlots)[i].seq) {
		x = ((Anim*) d2_AnimationSlots)[i].x;
		y = ((Anim*) d2_AnimationSlots)[i].y;
		if (((Anim*) d2_AnimationSlots)[i].looping) {
			d2_DrawDimmedSpriteFrame(
				x + 6,
				y + 6,
				tex,
				((Anim*) d2_AnimationSlots)[i].seq,
				((Anim*) d2_AnimationSlots)[i].w6
			);
		}
		d2_DrawSpriteFromSet(x, y, tex, ((Anim*) d2_AnimationSlots)[i].seq, ((Anim*) d2_AnimationSlots)[i].w6);
	}
}
