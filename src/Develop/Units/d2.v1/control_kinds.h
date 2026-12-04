#ifndef D2_CONTROL_KIND_H
#define D2_CONTROL_KIND_H

/* Inferred names; evidence: kind assignments in d2_CreateTextButton, d2_CreateWindow, d2_ShowTxt, d2_AppendWindowText and d2_CreateBitmapElement; inferred names. */
typedef enum D2_CONTROL_KIND {
    d2_CONTROL_TEXT_BUTTON = 0x9,
    d2_CONTROL_WINDOW = 0x40,
    d2_CONTROL_SHOW_TXT = 0x43,
    d2_CONTROL_WINDOW_TEXT = 0x46,
    d2_CONTROL_BITMAP_ELEMENT = 0x47
} D2_CONTROL_KIND;

#endif
