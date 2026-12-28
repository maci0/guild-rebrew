#ifndef D3_ANIMATION_H
#define D3_ANIMATION_H

#include "Develop/Units/d3/d3_animation_options.h"

/* Animation memory budget in bytes (inferred role). */
extern unsigned int d3_AnimCacheBudget;

/* Reconstructed animation byte views; no allocation ownership is implied. */
char* d3a_Attach(char* context, char* name, D3_ANIMATION_OPTIONS options);
char* d3a_Find(const char* name);
char* d3_LoadAnimStream(char* path, char* name, char loop);
char* d3_LoadBinaryAnimStream(char* path, char* name, char loop);
void d3a_Delete(char* animation, char force);
char ecmd_AttachAnimLoopedToAllHelper(char* scene_object, char* motion_record);

#ifndef REBREW_SERVER
char MakeAnimCacheSpace(int need, int have);
#endif
unsigned int d3t_SetObjectDirect(
	char* object,
	float targetX,
	float targetY,
	float targetZ,
	float targetRotX,
	float targetRotY,
	float targetRotZ,
	unsigned int duration,
	unsigned char flags
);

#endif
