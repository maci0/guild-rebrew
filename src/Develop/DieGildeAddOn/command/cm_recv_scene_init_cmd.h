#ifndef CM_RECV_SCENE_INIT_CMD_H
#define CM_RECV_SCENE_INIT_CMD_H

#pragma pack(push, 1)
/* SIZE 0x9c */
typedef struct CM_RECV_SCENE_INIT_CMD {
	unsigned char pad_0[0x10];  /* +0x000 */
	unsigned int magic;         /* +0x010 */
	int client_id;              /* +0x014 */
	int session_param;          /* +0x018 */
	unsigned char pad_1c[0x80]; /* +0x01c */
} CM_RECV_SCENE_INIT_CMD;
#pragma pack(pop)

typedef char CM_RECV_SCENE_INIT_CMD_size_check[(sizeof(CM_RECV_SCENE_INIT_CMD) == 0x9c) ? 1 : -1];

#endif /* CM_RECV_SCENE_INIT_CMD_H */
