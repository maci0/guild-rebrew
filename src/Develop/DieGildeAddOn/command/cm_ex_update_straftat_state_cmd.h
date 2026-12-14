#ifndef CM_EX_UPDATE_STRAFTAT_STATE_CMD_H
#define CM_EX_UPDATE_STRAFTAT_STATE_CMD_H

#pragma pack(push, 1)
/* SIZE 0x9c */
typedef struct CM_EX_UPDATE_STRAFTAT_STATE_CMD {
	unsigned char pad_0[0x10];  /* +0x000 */
	int actor_id;               /* +0x010 */
	int target_id;              /* +0x014 */
	int action_id;              /* +0x018 */
	int mode;                   /* +0x01c */
	unsigned char pad_20[0x7c]; /* +0x020 */
} CM_EX_UPDATE_STRAFTAT_STATE_CMD;
#pragma pack(pop)

typedef char CM_EX_UPDATE_STRAFTAT_STATE_CMD_size_check[(sizeof(CM_EX_UPDATE_STRAFTAT_STATE_CMD) == 0x9c) ? 1 : -1];

#endif /* CM_EX_UPDATE_STRAFTAT_STATE_CMD_H */
