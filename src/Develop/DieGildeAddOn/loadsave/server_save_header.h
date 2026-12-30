#ifndef SERVER_SAVE_HEADER_H
#define SERVER_SAVE_HEADER_H

typedef struct LS_SAVE_HEADER {
	int version;
	unsigned char host_flags;
	unsigned char header_data[247];
} LS_SAVE_HEADER;

extern LS_SAVE_HEADER g_save_info;

#endif
