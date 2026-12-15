#ifndef CM_ALLOC_CLIENT_SPIELER_CMD_H
#define CM_ALLOC_CLIENT_SPIELER_CMD_H

#pragma pack(push, 1)
/* SIZE 0x9c */
typedef struct CM_ALLOC_CLIENT_SPIELER_CMD {
	char command_id;          /* +0x000 */
	unsigned char pad_1[0xf]; /* +0x001 */
	int entity_id;            /* +0x010 */
	int mother_id;            /* +0x014 */
	int father_id;            /* +0x018 */
	union {                   /* +0x01c */
		short s16;
		unsigned short u16;
	} look;
	char face;       /* +0x01e */
	int random_seed; /* +0x01f */
	char hair;       /* +0x023 */
	union {          /* +0x024 */
		char c;
		unsigned char u8;
	} body;
	char name[16];              /* +0x025 */
	char family_name[16];       /* +0x035 */
	int f_45;                   /* +0x045 */
	unsigned char pad_49[0x53]; /* +0x049 */
} CM_ALLOC_CLIENT_SPIELER_CMD;
#pragma pack(pop)

typedef char CM_ALLOC_CLIENT_SPIELER_CMD_size_check[(sizeof(CM_ALLOC_CLIENT_SPIELER_CMD) == 0x9c) ? 1 : -1];

#endif /* CM_ALLOC_CLIENT_SPIELER_CMD_H */
