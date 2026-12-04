#ifndef DYNAMIC_ENTITY_SAVE_H
#define DYNAMIC_ENTITY_SAVE_H

/* SIZE 0xac */
typedef struct {
	short f00;
	char f02[0x10];
	char pad12[2];
	int f14;
	char pad18[4];
	int f1c;
	int f20;
	char pad24[4];
	int f28;
	int f2c;
	int f30;
	int f34;
	int f38;
	int f3c;
	int f40;
	int f44;
	int f48;
	int f4c;
	int f50;
	int f54;
	int f58;
	int f5c;
	int f60;
	int f64;
	int f68;
	int f6c;
	int f70;
	char f74[0x11];
	char pad85[3];
	int f88;
	char f8c[0x10];
	char f9c[0xc];
	int fa8;
} DYNAMIC_ENTITY_SAVE_ENTRY;

extern DYNAMIC_ENTITY_SAVE_ENTRY ls_DynamicEntitySaveEntries[16];
#endif
