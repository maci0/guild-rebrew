#ifndef HP_PROD_ENTRY_H
#define HP_PROD_ENTRY_H

/* GOLDTL 0x774a78: head of a singly linked list of these. */
typedef struct HP_PROD_ENTRY {
	int entity_id;
	int random_state;
	char pad8[0xc - 0x8];
	char product_shares[7][8];
	float sell_price_factor;
	struct HP_PROD_ENTRY* next;
} HP_PROD_ENTRY;
/* SIZE 0x4c */

extern HP_PROD_ENTRY* hp_ProdEntryList;
HP_PROD_ENTRY* hp_FindProdSettingNode(int key);

#endif
