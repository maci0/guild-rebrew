#ifndef ANIM_SLOT_H
#define ANIM_SLOT_H

#pragma pack(push, 1)
/* SIZE 0x11 */
typedef struct {
	unsigned char* seq;
	char frame;
	char b5;
	unsigned short w6;
	int looping;
	char padc;
	short x;
	short y;
} Anim;
#pragma pack(pop)

extern Anim d2_AnimationSlots[16];

#endif
