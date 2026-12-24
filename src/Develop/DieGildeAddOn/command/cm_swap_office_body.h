#ifndef CM_SWAP_OFFICE_BODY_H
#define CM_SWAP_OFFICE_BODY_H

#pragma pack(push, 1)
typedef struct CM_SWAP_OFFICE_BODY {
	int entity_id;
	unsigned char first_office_slot_id;
	unsigned char second_office_slot_id;
	int cost;
} CM_SWAP_OFFICE_BODY;
#pragma pack(pop)

typedef char CM_SWAP_OFFICE_BODY_size_check[(sizeof(CM_SWAP_OFFICE_BODY) == 0xa) ? 1 : -1];

#endif
