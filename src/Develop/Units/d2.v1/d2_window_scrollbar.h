#ifndef D2_WINDOW_SCROLLBAR_H
#define D2_WINDOW_SCROLLBAR_H

#if defined(REBREW_GOLD)
#define D2_WINDOW_SCROLLBAR d2_CreateWindowScrollbar
#else
#define D2_WINDOW_SCROLLBAR d2_CreateWindowScrollbar
#endif

int D2_WINDOW_SCROLLBAR(
	int x,
	int y,
	int owner_window,
	int scroll_window,
	int scroll_step,
	int* down_button_id,
	int* up_button_id,
	int* count_label_id
);

#endif
