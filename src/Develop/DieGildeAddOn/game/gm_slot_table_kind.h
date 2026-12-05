#ifndef GM_SLOT_TABLE_KIND_H
#define GM_SLOT_TABLE_KIND_H

/* GOLDTL 0x7f4ca2: 768 records indexed by the handle at entity + 0x27. */
typedef struct {
	unsigned char kind;
	char pad1[0x161];
	unsigned char b;
	char pad163[0x21c - 0x163];
} GM_SLOT_TABLE_KIND;
/* SIZE 0x21c */

#endif
