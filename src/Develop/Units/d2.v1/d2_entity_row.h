#ifndef D2_ENTITY_ROW_H
#define D2_ENTITY_ROW_H

/* One 0x1c-byte inventory row. d2_PopulateInventoryGrid fills 16 of them and
 * d2_LayoutEntityList sorts and positions their controls. Inferred name. */
typedef struct {
	int icon;
	int label;
	int pad8;
	int key;
	int pad10;
	int ent;
	int count;
} D2_ENTITY_ROW;
/* SIZE 0x1c */

void d2_LayoutEntityList(D2_ENTITY_ROW* rows);

#endif
