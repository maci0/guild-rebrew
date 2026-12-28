#ifndef CLIENT_SCENE_TRANSFORM_H
#define CLIENT_SCENE_TRANSFORM_H

/* Inferred declaration home; object pointers are byte-access views. */
void d3r_WorldMember(char* object, float* position, float* result);
void d3_GetObjectWorldPosition(float* result, char* object);
void rd_ProjectWorldToSupermap(float* x, float* y, float* position, char* object, char** context);

int vCmp(float* a, float* b, float range);

#endif
