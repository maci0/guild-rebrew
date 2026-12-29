/* Consolidated 3D object view layouts for all client editions. */
#ifndef D3_OBJECT_VIEW_H
#define D3_OBJECT_VIEW_H

#if defined(REBREW_GOLD)
#pragma pack(push, 1)
/* SIZE 0x228 */
typedef struct D3_OBJECT_VIEW_GOLD {
	char nameFirstChar;        /* +0x000 */
	unsigned char pad_1[0x3f]; /* +0x001 */
	int f_40;                  /* +0x040 */
	int f_44;                  /* +0x044 */
	unsigned char pad_48[0x4]; /* +0x048 */
	union {                    /* +0x04c */
		float f32;
		int s32;
	} positionX;
	union { /* +0x050 */
		float f32;
		int s32;
	} positionY;
	union { /* +0x054 */
		float f32;
		int s32;
	} positionZ;
	unsigned char pad_58[0x4]; /* +0x058 */
	int lightColorRed;         /* +0x05c */
	int lightColorGreen;       /* +0x060 */
	int lightColorBlue;        /* +0x064 */
	unsigned char pad_68[0x4]; /* +0x068 */
	union {                    /* +0x06c */
		float f32;
		int s32;
	} transformOffsetX;
	union { /* +0x070 */
		float f32;
		int s32;
	} transformOffsetY;
	union { /* +0x074 */
		float f32;
		int s32;
	} transformOffsetZ;
	union { /* +0x078 */
		float f32;
		int s32;
	} positionOffsetX;
	union { /* +0x07c */
		float f32;
		int s32;
	} positionOffsetY;
	union { /* +0x080 */
		float f32;
		int s32;
	} positionOffsetZ;
	int rotationX; /* +0x084 */
	union {        /* +0x088 */
		float f32;
		int s32;
	} rotationY;
	int rotationZ;              /* +0x08c */
	int lightRange;             /* +0x090 */
	int lightIntensity;         /* +0x094 */
	int lightAttenuationScale;  /* +0x098 */
	unsigned char pad_9c[0xf0]; /* +0x09c */
	float transformXX;          /* +0x18c */
	float transformXY;          /* +0x190 */
	float transformXZ;          /* +0x194 */
	unsigned char pad_198[0x4]; /* +0x198 */
	float transformYX;          /* +0x19c */
	float transformYY;          /* +0x1a0 */
	float transformYZ;          /* +0x1a4 */
	unsigned char pad_1a8[0x4]; /* +0x1a8 */
	float transformZX;          /* +0x1ac */
	float transformZY;          /* +0x1b0 */
	float transformZZ;          /* +0x1b4 */
	unsigned char pad_1b8[0x4]; /* +0x1b8 */
	union {                     /* +0x1bc */
		float f32;
		int s32;
	} matrixTranslationX;
	union { /* +0x1c0 */
		float f32;
		int s32;
	} matrixTranslationY;
	union { /* +0x1c4 */
		float f32;
		int s32;
	} matrixTranslationZ;
	unsigned char pad_1c8[0x4]; /* +0x1c8 */
	union {                     /* +0x1cc */
		char* p;
		int s32;
		void* vp;
	} kontext;
	int pathAnimation; /* +0x1d0 */
	union {            /* +0x1d4 */
		int s32;
		void* vp;
	} eventTable;
	unsigned char pad_1d8[0x10]; /* +0x1d8 */
	union {                      /* +0x1e8 */
		char* p;
		void* vp;
	} lightInfo;
	union { /* +0x1ec */
		float f32;
		int* ip;
		char* p;
		unsigned char u8;
	} zeichendaten;
	union { /* +0x1f0 */
		char* p;
		int s32;
	} naechstes;
	int voriges; /* +0x1f4 */
	union {      /* +0x1f8 */
		char* p;
		int s32;
	} parent;
	union { /* +0x1fc */
		char* p;
		int s32;
	} kinder;
	int userData;    /* +0x200 */
	int f_204;       /* +0x204 */
	char* universe;  /* +0x208 */
	int soundSource; /* +0x20c */
	union {          /* +0x210 */
		char c;
		unsigned char u8;
	} flags0;
	union { /* +0x211 */
		char c;
		unsigned char u8;
	} zusatz_flag;
	union { /* +0x212 */
		char c;
		unsigned char u8;
	} darstellungsflag;
	union { /* +0x213 */
		char c;
		unsigned char u8;
	} rest2;
	union { /* +0x214..+0x217 */
		int s32;
		char c[4];
		unsigned char u8[4];
	} f_214;
	union { /* +0x218..+0x21b */
		int s32;
		unsigned char u8[4];
	} objectKind;
	int savedObjectKind; /* +0x21c */
	int scene_kind;      /* +0x220 */
	int pick_mask;       /* +0x224 */
} D3_OBJECT_VIEW_GOLD;
#pragma pack(pop)

typedef char D3_OBJECT_VIEW_GOLD_size_check[(sizeof(D3_OBJECT_VIEW_GOLD) == 0x228) ? 1 : -1];
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_SERVER)
#pragma pack(push, 1)
/* SIZE 0x228 */
typedef struct D3_OBJECT_VIEW_TL {
	union { /* +0x000 */
		int s32;
		char c;
	} f_0;
	int f_4;                    /* +0x004 */
	unsigned char pad_8[0x4];   /* +0x008 */
	int f_c;                    /* +0x00c */
	char f_10;                  /* +0x010 */
	unsigned char pad_11[0x1b]; /* +0x011 */
	int f_2c;                   /* +0x02c */
	int f_30;                   /* +0x030 */
	unsigned char pad_34[0xc];  /* +0x034 */
	int f_40;                   /* +0x040 */
	int f_44;                   /* +0x044 */
	union {                     /* +0x048..+0x04b */
		unsigned int u32;
		char c[4];
	} prototypeTag;
	union { /* +0x04c */
		float f32;
		int s32;
	} positionX;
	union { /* +0x050 */
		float f32;
		int s32;
	} positionY;
	union { /* +0x054 */
		float f32;
		int s32;
	} positionZ;
	unsigned char pad_58[0x4]; /* +0x058 */
	union {                    /* +0x05c */
		float f32;
		int s32;
	} lightColorRed;
	union { /* +0x060 */
		float f32;
		int s32;
	} lightColorGreen;
	union { /* +0x064 */
		float f32;
		int s32;
	} lightColorBlue;
	unsigned char pad_68[0x4]; /* +0x068 */
	union {                    /* +0x06c */
		float f32;
		int s32;
	} transformOffsetX;
	union { /* +0x070 */
		float f32;
		int s32;
	} transformOffsetY;
	union { /* +0x074 */
		float f32;
		int s32;
	} transformOffsetZ;
	union { /* +0x078 */
		float f32;
		int s32;
	} positionOffsetX;
	union { /* +0x07c */
		float f32;
		int s32;
	} positionOffsetY;
	union { /* +0x080 */
		float f32;
		int s32;
	} positionOffsetZ;
	union { /* +0x084 */
		float f32;
		int s32;
	} rotationX;
	union { /* +0x088 */
		float f32;
		int s32;
	} rotationY;
	union { /* +0x08c */
		float f32;
		int s32;
	} rotationZ;
	union { /* +0x090 */
		float f32;
		int s32;
	} lightRange;
	union { /* +0x094 */
		float f32;
		int s32;
	} lightIntensity;
	union { /* +0x098 */
		float f32;
		int s32;
	} lightAttenuationScale;
	unsigned char pad_9c[0xf0]; /* +0x09c */
	float transformXX;          /* +0x18c */
	float transformXY;          /* +0x190 */
	float transformXZ;          /* +0x194 */
	unsigned char pad_198[0x4]; /* +0x198 */
	float transformYX;          /* +0x19c */
	float transformYY;          /* +0x1a0 */
	float transformYZ;          /* +0x1a4 */
	unsigned char pad_1a8[0x4]; /* +0x1a8 */
	float transformZX;          /* +0x1ac */
	float transformZY;          /* +0x1b0 */
	float transformZZ;          /* +0x1b4 */
	unsigned char pad_1b8[0x4]; /* +0x1b8 */
	float matrixTranslationX;   /* +0x1bc */
	float matrixTranslationY;   /* +0x1c0 */
	float matrixTranslationZ;   /* +0x1c4 */
	unsigned char pad_1c8[0x4]; /* +0x1c8 */
	union {                     /* +0x1cc */
		int* ip;
		char* p;
		int s32;
		void* vp;
	} kontext;
	union { /* +0x1d0 */
		int* ip;
		int s32;
	} pathAnimation;
	union { /* +0x1d4 */
		int s32;
		void* vp;
	} eventTable;
	float lightVectorX; /* +0x1d8 */
	float lightVectorY; /* +0x1dc */
	float lightVectorZ; /* +0x1e0 */
	float f_1e4;        /* +0x1e4 */
	union {             /* +0x1e8 */
		char* p;
		int s32;
		void* vp;
	} lightInfo;
	union { /* +0x1ec */
		float f32;
		int* ip;
		char* p;
		int s32;
		unsigned char u8;
	} zeichendaten;
	unsigned char pad_1f0[0x4]; /* +0x1f0 */
	union {                     /* +0x1f4 */
		char* p;
		int s32;
	} naechstes;
	union { /* +0x1f8 */
		char* p;
		int s32;
	} voriges;
	union { /* +0x1fc */
		char* p;
		int s32;
		void* vp;
	} eltern;
	union { /* +0x200 */
		char* p;
		int s32;
	} kinder;
	union { /* +0x204 */
		char* p;
		int s32;
		unsigned int u32;
	} userData;
	union { /* +0x208 */
		char* p;
		int s32;
	} f_208;
	union { /* +0x20c */
		char* p;
		int s32;
	} universe;
	union { /* +0x210..+0x213 */
		int s32;
		char c[4];
		unsigned char u8[4];
	} soundSource;
	union { /* +0x214 */
		char c;
		unsigned char u8;
	} flags0;
	union { /* +0x215 */
		char c;
		unsigned char u8;
	} zusatz_flag;
	union { /* +0x216 */
		char c;
		unsigned char u8;
	} darstellungsflag;
	union { /* +0x217 */
		char c;
		unsigned char u8;
	} rest2;
	union { /* +0x218..+0x21b */
		int s32;
		unsigned char u8[4];
	} flags2;
	int art;        /* +0x21c */
	int scene_kind; /* +0x220 */
	union {         /* +0x224 */
		int s32;
		unsigned int u32;
	} pick_mask;
} D3_OBJECT_VIEW_TL;
#pragma pack(pop)

typedef char D3_OBJECT_VIEW_TL_size_check[(sizeof(D3_OBJECT_VIEW_TL) == 0x228) ? 1 : -1];
#endif

#endif /* D3_OBJECT_VIEW_H */
