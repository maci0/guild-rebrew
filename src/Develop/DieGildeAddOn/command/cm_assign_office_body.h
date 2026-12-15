#ifndef CM_ASSIGN_OFFICE_BODY_H
#define CM_ASSIGN_OFFICE_BODY_H

#pragma pack(push, 1)
typedef struct CM_ASSIGN_OFFICE_BODY {
	int owner_id;
	unsigned char office_slot_id;
	unsigned char alternate_office_slot_id;
	unsigned char office_kind;
} CM_ASSIGN_OFFICE_BODY;
#pragma pack(pop)

typedef char CM_ASSIGN_OFFICE_BODY_size_check[(sizeof(CM_ASSIGN_OFFICE_BODY) == 0x7) ? 1 : -1];

#endif
