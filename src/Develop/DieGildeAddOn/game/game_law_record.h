#ifndef GAME_LAW_RECORD_H
#define GAME_LAW_RECORD_H

typedef struct GM_LAW_ENTRY {
	unsigned char id;
	unsigned char category;
	char pad2[2];
	int minimum;
	int maximum;
	int severity;
	int initial_count;
	unsigned char comparison;
	char pad15[3];
	int value;
	char kind;
	unsigned char sub;
	char pad1e[2];
	int (*check)(int actor, int kind, int* out);
} GM_LAW_ENTRY;

int gm_FindLawByKindAndSub(char* obj, int sub, GM_LAW_ENTRY* out);
int gm_SetLawValue(unsigned short* entity, unsigned char lawId, int value);

#endif
