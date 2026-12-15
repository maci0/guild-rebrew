#ifndef ROUTE_POINT_H
#define ROUTE_POINT_H

typedef struct {
	int ware_id;
	int quantity;
} ROUTE_POINT_WARE_SLOT;

typedef struct {
	ROUTE_POINT_WARE_SLOT slots[3];
} ROUTE_POINT_WARE_LIST;

typedef struct ROUTING_NODE ROUTING_NODE;

/* Native route-point allocation: 0x40 bytes. */
struct ROUTING_NODE {
	int owner_entity_id;
	int target_table_id;
	ROUTE_POINT_WARE_LIST upper_ware_slots;
	ROUTE_POINT_WARE_LIST lower_ware_slots;
	ROUTING_NODE* prev;
	ROUTING_NODE* next;
};

ROUTING_NODE* rt_AllocRoutePoint(ROUTING_NODE* head);
ROUTING_NODE* rt_CloneRoutePoints(ROUTING_NODE* source);

#endif
