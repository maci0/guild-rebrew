/* Control record under one name for both client generations.  The Gold record has the T&L members at
 * other offsets; members named value_XXX keep the name of their T&L offset. */
#ifndef D2_GUI_CONTROL_H
#define D2_GUI_CONTROL_H

#ifdef REBREW_GOLD
/* SIZE 0x2ec */
typedef struct D2_GUI_CONTROL {
	int value_000;              /* 0x000 */
	int value_004;              /* 0x004 */
	int value_008;              /* 0x008 */
	void* data;                 /* 0x00c */
	short x;                    /* 0x010 */
	short y;                    /* 0x012 */
	short width;                /* 0x014 */
	short height;               /* 0x016 */
	int kind;                   /* 0x018 */
	short mode;                 /* 0x01c */
	short clip_left;            /* 0x01e */
	short clip_right;           /* 0x020 */
	short clip_top;             /* 0x022 */
	short clip_bottom;          /* 0x024 */
	unsigned char unk_026[0x2]; /* 0x026 */
	int value_038;              /* 0x028 */
	int value_03c;              /* 0x02c */
	void* parent;               /* 0x030 */
	unsigned char unk_034[0x4]; /* 0x034 */
	int value_048;              /* 0x038 */
	int disabled;               /* 0x03c */
	int value_050;              /* 0x040 */
	int value_054;              /* 0x044 */
	int value_058;              /* 0x048 */
	int value_05c;              /* 0x04c */
	int value_060;              /* 0x050 */
	int value_064;              /* 0x054 */
	int value_068;              /* 0x058 */
	int value_06c;              /* 0x05c */
	int value_070;              /* 0x060 */
	int value_074;              /* 0x064 */
	int value_078;              /* 0x068 */
	unsigned char value_07c;    /* 0x06c */
	unsigned char value_07d;    /* 0x06d */
	unsigned char unk_06e[0x2]; /* 0x06e */
	int value_080;              /* 0x070 */
	short font;                 /* 0x074 */
	unsigned char unk_076[0x2]; /* 0x076 */
	int value_088;              /* 0x078 */
	union {
		struct {
			int value_08c;           /* 0x07c */
			int value_090;           /* 0x080 */
			int value_094;           /* 0x084 */
			int value_098;           /* 0x088 */
			int value_09c;           /* 0x08c */
			int value_0a0;           /* 0x090 */
			int value_0a4;           /* 0x094 */
			unsigned char value_0a8; /* 0x098 */
		} fields;
		unsigned char bytes[0x140];
	} payload;                      /* 0x07c */
	int value_1cc;                  /* 0x1bc */
	int flags_1d0;                  /* 0x1c0 */
	int value_1d4;                  /* 0x1c4 */
	int value_1d8;                  /* 0x1c8 */
	int value_1dc;                  /* 0x1cc */
	int value_1e0;                  /* 0x1d0 */
	int overlay_sprite_resource_id; /* 0x1d4 */
	int overlay_sprite_offset_x;    /* 0x1d8 */
	int overlay_sprite_offset_y;    /* 0x1dc */
	int value_1f0;                  /* 0x1e0 */
	union {
		float real;
		int bits;
	} value_1f4;                  /* 0x1e4 */
	unsigned char unk_1e8[0x100]; /* 0x1e8 */
	void* associated_object;      /* 0x2e8 */
} D2_GUI_CONTROL;

typedef char D2_GUI_CONTROL_size_check[(sizeof(D2_GUI_CONTROL) == 0x2ec) ? 1 : -1];

/* Record sizes and the view of each window's frame control id. */
#define D2_WINDOW_SIZE 0x3c4
#define D2_FORM_SIZE 0x2ac
#define D2_WINDOW_MARGINS 0x398
#define D2_WINDOW_FRAME_IDS d2_GoldWindowElementIdView
extern char d2_GoldWindowElementIdView[];

/* Screen coordinates in the parameters of the GUI functions. */
typedef short D2_COORD;
#else
#define D2_WINDOW_SIZE 0x3cc
#define D2_FORM_SIZE 0x2bc
#define D2_WINDOW_MARGINS 0x3a8
#define D2_WINDOW_FRAME_IDS ((char*) ((char*) &d2_FramePool.d2_Windows + 0x27c))

typedef int D2_COORD;
#define D2_GUI_CONTROL D2_CONTROL_TL
#endif

#endif /* D2_GUI_CONTROL_H */
