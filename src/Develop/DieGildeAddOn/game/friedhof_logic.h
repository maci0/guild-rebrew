#ifndef FRIEDHOF_LOGIC_H
#define FRIEDHOF_LOGIC_H

/* A graveyard field, held by its building at +0x65. */
/* SIZE 0x24 */
typedef struct {
	int id;                  /* 0x00 */
	int type;                /* 0x04 */
	char data[0x10];         /* 0x08 */
	char work_type_0_active; /* 0x18 */
	char work_type_1_active; /* 0x19 */
	char work_type_2_active; /* 0x1a */
	char work_type_3_active; /* 0x1b */
	void* worker;            /* 0x1c */
	void* entry_table;       /* 0x20 */
} GraveyardSlot;

int gv_AllocGraveyardField(unsigned char* field);
int gv_SaveGraveyardField(void* stream_ctx, unsigned char* field);

#endif
