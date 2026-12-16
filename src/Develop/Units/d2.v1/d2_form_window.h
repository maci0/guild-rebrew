#ifndef D2_FORM_WINDOW_H
#define D2_FORM_WINDOW_H

#if defined(REBREW_GOLD)
#define D2_GET_FORM_WINDOW d2_GetWindowChildByIndex
#else
#define D2_GET_FORM_WINDOW d2_GetFormWindow
#endif

int D2_GET_FORM_WINDOW(int form_id, int window_index);

#endif
