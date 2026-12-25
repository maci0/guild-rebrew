#ifndef ANIM_SLOT_H
#define ANIM_SLOT_H

#ifdef REBREW_GOLD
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
#else
struct SHP_BANK;
/* SIZE 0x14 */
typedef struct {
	struct SHP_BANK* seq;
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

extern Anim d2_AnimationSlots[48];
#endif

#endif
