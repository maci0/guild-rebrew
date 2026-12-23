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
#if defined(REBREW_GOLD)
#define PROD_WORKER_IDS 0x75f290
#define PROD_WORKER_END 0x75f790
#define PROD_WORKER_SELECTED 0x75f2a0
#define PROD_WORKER_SELECTED_END 0x75f7a0
#define PROD_ROWS 0x6f5320
#define PROD_ROW_CONTROL 0x6f5354
#define PROD_ROW_LAST 0x6f589f
#define PROD_ROW_STOCK 0x6f5370
#elif defined(REBREW_GOLDDETL)
#define PROD_WORKER_IDS 0x78b450
#define PROD_WORKER_END 0x78b950
#define PROD_WORKER_SELECTED 0x78b460
#define PROD_WORKER_SELECTED_END 0x78b960
#define PROD_ROWS 0x7214e0
#define PROD_ROW_CONTROL 0x721514
#define PROD_ROW_LAST 0x721a5f
#define PROD_ROW_STOCK 0x721530
#else
#define PROD_WORKER_IDS 0x7e30d0
#define PROD_WORKER_END 0x7e35d0
#define PROD_WORKER_SELECTED 0x7e30e0
#define PROD_WORKER_SELECTED_END 0x7e35e0
#define PROD_ROWS 0x779160
#define PROD_ROW_CONTROL 0x779194
#define PROD_ROW_LAST 0x7796df
#define PROD_ROW_STOCK 0x7791b0
#endif

#endif
