#ifndef D2_ROUTE_STATE_H
#define D2_ROUTE_STATE_H

#include "Develop/DieGildeAddOn/game/route_point.h"

extern ROUTING_NODE* d2_ActiveRouteListHead;
extern int d2_RouteRadioSlotCount;
extern int d2_RouteRadioGroupId;

void d2_EditRoutePointDialog(ROUTING_NODE* route_point, int* ui_context);

#endif
