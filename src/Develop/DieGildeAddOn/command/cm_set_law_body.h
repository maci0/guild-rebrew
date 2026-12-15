#ifndef CM_SET_LAW_BODY_H
#define CM_SET_LAW_BODY_H

#pragma pack(push, 1)
typedef struct CM_SET_LAW_BODY {
	int entity_id;
	unsigned char law_id;
	int law_value;
} CM_SET_LAW_BODY;

typedef struct CM_SET_LAW_REQUEST {
	CM_SET_LAW_BODY body;
	char trailing_local_bytes[3];
} CM_SET_LAW_REQUEST;
#pragma pack(pop)

typedef char CM_SET_LAW_BODY_size_check[(sizeof(CM_SET_LAW_BODY) == 0x9) ? 1 : -1];
typedef char CM_SET_LAW_REQUEST_size_check[(sizeof(CM_SET_LAW_REQUEST) == 0xc) ? 1 : -1];

#endif
