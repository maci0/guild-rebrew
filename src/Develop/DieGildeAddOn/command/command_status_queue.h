#ifndef COMMAND_STATUS_QUEUE_H
#define COMMAND_STATUS_QUEUE_H

#include "Develop/client_types.h"

#pragma pack(push, 1)
typedef struct CM_COMMAND_STATUS_SLOT {
	char status;
	char f1;
	int sequence_id;
	int result;
} CM_COMMAND_STATUS_SLOT;
#pragma pack(pop)

#endif
