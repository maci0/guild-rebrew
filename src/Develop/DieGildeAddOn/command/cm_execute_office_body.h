#ifndef CM_EXECUTE_OFFICE_BODY_H
#define CM_EXECUTE_OFFICE_BODY_H

#pragma pack(push, 1)
typedef struct CM_EXECUTE_OFFICE_BODY {
	unsigned char office_slot_id;
	int owner_entity_id;
	unsigned char office_status;
	unsigned char validation_mode;
	int setter_entity_id;
	unsigned char opaque_tail[4];
} CM_EXECUTE_OFFICE_BODY;
#pragma pack(pop)

typedef char CM_EXECUTE_OFFICE_BODY_size_check[(sizeof(CM_EXECUTE_OFFICE_BODY) == 0xf) ? 1 : -1];

#endif
