/* Leading window record members under one name for both client generations. */
#ifndef D2_GUI_WINDOW_H
#define D2_GUI_WINDOW_H

#ifdef REBREW_GOLD
typedef struct D2_GUI_WINDOW {
	int index;           /* 0x00 */
	short x;             /* 0x04 */
	short y;             /* 0x06 */
	short width;         /* 0x08 */
	short height;        /* 0x0a */
	char unk_0c[0xc];    /* 0x0c */
	int* control_ids;    /* 0x18 */
	short control_count; /* 0x1c */
} D2_GUI_WINDOW;

/* d2_DialogButtonAction when the dialog is confirmed. */
#define D2_ACTION_CONFIRM 0
#else
typedef struct D2_GUI_WINDOW {
	int index;         /* 0x00 */
	int x;             /* 0x04 */
	int y;             /* 0x08 */
	int width;         /* 0x0c */
	int height;        /* 0x10 */
	char unk_14[0x14]; /* 0x14 */
	int* control_ids;  /* 0x28 */
	int control_count; /* 0x2c */
} D2_GUI_WINDOW;

#define D2_ACTION_CONFIRM 2
#endif

#endif /* D2_GUI_WINDOW_H */
