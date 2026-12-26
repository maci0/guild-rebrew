#ifndef GOODS_PLAN_H
#define GOODS_PLAN_H

typedef struct GOODS_PLAN_ENTRY {
	int goods_id;
	int parent_index;
	char* supplier;
	char* container;
	int unk_10;
	int requested;
	int sell_quantity;
	float price;
	float margin;
	int allocated;
	int stock;
	int capacity;
	int state_30;
	int planned_quantity;
	int container_quantity;
	int flags;
} GOODS_PLAN_ENTRY;
/* SIZE 0x40 */

extern GOODS_PLAN_ENTRY ai_ResourceRequests[];

#endif
