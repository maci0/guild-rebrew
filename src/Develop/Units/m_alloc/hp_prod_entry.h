#ifndef HP_PROD_ENTRY_H
#define HP_PROD_ENTRY_H

typedef struct HP_PROD_SHARE {
	unsigned int product_id;
	unsigned char product_share_percent;
	unsigned char is_locked;
	char pad[2];
} HP_PROD_SHARE;

/* GOLDTL 0x774a78: head of a singly linked list of these. */
typedef struct HP_PROD_ENTRY {
	int entity_id;
	int random_state;
	unsigned char share_adjust_cursor;
	char pad9[3];
	HP_PROD_SHARE product_shares[7];
	float sell_price_factor;
	struct HP_PROD_ENTRY* next;
} HP_PROD_ENTRY;
/* SIZE 0x4c */

extern HP_PROD_ENTRY* hp_ProdEntryList;
HP_PROD_ENTRY* hp_FindProdSettingNode(int key);

#endif
