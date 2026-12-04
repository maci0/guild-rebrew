#ifndef D3_ANIMATION_H
#define D3_ANIMATION_H

/* Inferred names; the native call passes all 12 bytes by value. */
typedef struct D3_ANIMATION_OPTIONS {
	unsigned char mode;
	unsigned char layer;
	unsigned char pad2[2];
	unsigned int loop : 1;
	unsigned int reverse : 1;
	unsigned int pad4 : 30;
	unsigned char blend : 1;
	unsigned char queue : 1;
	unsigned char pad8[3];
} D3_ANIMATION_OPTIONS;

/* Animation memory budget in bytes (inferred role). */
extern unsigned int d3_AnimCacheBudget;

/* Reconstructed animation byte views; no allocation ownership is implied. */
char* d3_AttachAnimationToContext(char* context, char* name, D3_ANIMATION_OPTIONS options);
char* d3_FindAnimByName(const char* name);
char* d3_LoadAnimStream(char* path, char* name, char loop);
char* d3_LoadBinaryAnimStream(char* path, char* name, char loop);
void d3_ReleaseAnim(char* animation, char force);
char d3_AttachMatchingAnimation(char* a0, char* a1);

#ifndef REBREW_SERVER
char d3_ReleaseUnusedAnimations(int need, int have);
#endif
unsigned int d3_AnimateObjectToTransform( char* object, float targetX, float targetY, float targetZ, float targetRotX, float targetRotY, float targetRotZ, unsigned int duration, unsigned char flags);

#endif
