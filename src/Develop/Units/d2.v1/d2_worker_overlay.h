#ifndef D2_WORKER_OVERLAY_H
#define D2_WORKER_OVERLAY_H

/*
 * The carts in the worker window of a building: up to three rows with the cart, the button that
 * enters its destination and the label. One object in every client (GOLDTL 0x00777cc0,
 * GOLD 0x006f40a0).
 */
typedef struct D2_WORKER_OVERLAY {
	int count;
	char* carts[3];
	int buttons[3];
	int labels[3];
} D2_WORKER_OVERLAY;

extern D2_WORKER_OVERLAY d2_WorkerOverlay;

#endif
