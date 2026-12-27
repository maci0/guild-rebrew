#ifndef D2_PRODUCTION_ROWS_H
#define D2_PRODUCTION_ROWS_H

/* One production row of the dialog. SIZE 0x58 */
typedef struct Panel {
	int product_id;               /* 0x00 */
	int ingredient_item_ids[4];   /* 0x04 */
	int ingredient_quantities[4]; /* 0x14 */
	int window_x;                 /* 0x24 */
	int window_y;                 /* 0x28 */
	int element_ids[4];           /* 0x2c: selected column, window, icon, action overlay */
	int ingredient_image_ids[4];  /* 0x3c */
	int detail_window_id;         /* 0x4c */
	int x50;                      /* 0x50 */
	int x54;                      /* 0x54 */
} Panel;

/* 32 worker rows, 0x28 bytes each. Selection is at +0x10. */
#define PROD_WORKER_IDS ((int) ((char*) (&hud_State.d2_PlayerBarWorkerSlots)) + 0x10)
#define PROD_WORKER_END ((int) ((char*) (&hud_State.d2_PlayerBarWorkerSlots)) + 0x510)
#define PROD_WORKER_SELECTED ((int) ((char*) (&hud_State.d2_PlayerBarWorkerSlots)) + 0x20)
#define PROD_WORKER_SELECTED_END ((int) ((char*) (&hud_State.d2_PlayerBarWorkerSlots)) + 0x520)
#define PROD_ROWS ((int) produktion_Storage.d2_ProductionPanels)
#define PROD_ROW_CONTROL ((int) produktion_Storage.d2_ProductionPanels + 0x34)
#define PROD_ROW_LAST ((int) produktion_Storage.d2_ProductionPanels + 0x57f)
#define PROD_ROW_STOCK ((int) produktion_Storage.d2_ProductionPanels + 0x50)

#endif
