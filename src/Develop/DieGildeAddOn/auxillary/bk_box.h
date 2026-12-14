#ifndef BK_BOX_H
#define BK_BOX_H

typedef struct BK_BOX {
	char name[0x40];
	float lo[4];
	float hi[4];
} BK_BOX;

extern BK_BOX* g_aux_entity_buffer;
extern int g_aux_entity_count;

#endif
