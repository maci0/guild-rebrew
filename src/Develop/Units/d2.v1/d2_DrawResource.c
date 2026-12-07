#if defined(REBREW_GOLD)
typedef struct {
    char pad0[0x30];
    int x30;
    char *data;
    int pad38;
    int type;
    int pad40;
    int flags;
    int pad48;
    int link;
    short width;
    short height;
} Rec;

typedef struct {
    int x;
    int y;
} DrawPosition;

extern char *d2_FileObjTable;
extern int g_6ed91c;
extern signed char g_6ed934;

extern char *d2_GetResourceData(int);
extern int d2_LockSurface(char *);
extern void d3_UnlockSurfaceHandle(void *);
extern void d2_DrawShapeFrame(int, int, int, char *, unsigned char);
extern void d2_AddDirtyRect(int, int, int, int);
extern void d2_NoOp541cb0(int, int, int, char *);

typedef void DrawResourceResult;
#else
extern int d2_ResourceCount;
extern signed char d2_ResourceResolutionTier;

typedef struct {
    char p0[0x30];
    int x30;
    int x34;
    int p38;
    int type;
    int p40;
    int flags;
    int p48;
    int link;
    short w;
    short h;
} Rec;

extern char *d2_FileObjTable;
int d2_GetResourceData(int);
int d2_DrawSpriteFromSet(int, int, int, int, int);
typedef int DrawResourceResult;
#endif

/* ADDRESS: GOLDTL 0x00469ea0 */
/* ADDRESS: GOLD 0x0046d030 */
DrawResourceResult d2_DrawResource(
#if defined(REBREW_GOLD)
    DrawPosition pos,
#else
    int x, int y,
#endif
    int idx, int surface)
{
#if defined(REBREW_GOLD)
    char *data;
    int base;
    int type;

    data = 0;
    if (idx <= g_6ed91c) {
        base = -1;
        if ((((Rec*) d2_FileObjTable)[idx].type == 5 || ((Rec*) d2_FileObjTable)[idx].type == 8) &&
            ((Rec*) d2_FileObjTable)[idx].x30 == 0) {
            if (((Rec*) d2_FileObjTable)[((Rec*) d2_FileObjTable)[idx].link].data == 0) {
                data = d2_GetResourceData(idx);
            }
            base = idx;
            idx = ((Rec*) d2_FileObjTable)[idx].link;
        } else if (((Rec*) d2_FileObjTable)[idx].data == 0) {
            data = d2_GetResourceData(idx);
        }
        if (((Rec*) d2_FileObjTable)[idx].flags & 2) {
            idx += g_6ed934;
        }
        if (data == 0) {
            data = ((Rec*) d2_FileObjTable)[idx].data;
        }
        type = (base == -1) ? ((Rec*) d2_FileObjTable)[idx].type : ((Rec*) d2_FileObjTable)[base].type;
        if (d2_LockSurface((char *)surface)) {
            switch (type) {
            case 1:
            case 4:
                d2_DrawShapeFrame((short)pos.x, (short)pos.y, surface, data, 0);
                break;
            case 17:
                d2_NoOp541cb0(pos.x, pos.y, surface, data);
                break;
            case 5:
            case 8:
                if (base != -1) {
                    d2_DrawShapeFrame((short)pos.x, (short)pos.y, surface, data, base - idx);
                } else {
                    d2_DrawShapeFrame((short)pos.x, (short)pos.y, surface, data, 0);
                }
                break;
            }
            d2_AddDirtyRect((short)pos.x, (short)pos.y, ((Rec*) d2_FileObjTable)[idx].width, ((Rec*) d2_FileObjTable)[idx].height);
            d3_UnlockSurfaceHandle((void *)surface);
        }
    }
#else
	int result;
	int base;
	result = 0;
	if (idx <= d2_ResourceCount) {
		base = -1;
		if ((((Rec*)d2_FileObjTable)[idx].type == 5 || ((Rec*)d2_FileObjTable)[idx].type == 8) && ((Rec*)d2_FileObjTable)[idx].x30 == 0) {
			if (((Rec*)d2_FileObjTable)[((Rec*)d2_FileObjTable)[idx].link].x34 == 0) {
				result = d2_GetResourceData(idx);
			}
			base = idx;
			idx = ((Rec*)d2_FileObjTable)[idx].link;
		} else if (((Rec*)d2_FileObjTable)[idx].x34 == 0) {
			result = d2_GetResourceData(idx);
		}
		if (((Rec*)d2_FileObjTable)[idx].flags & 2) {
			idx += d2_ResourceResolutionTier;
		}
		if (result == 0) {
			result = ((Rec*)d2_FileObjTable)[idx].x34;
		}
		switch ((base == -1) ? ((Rec*)d2_FileObjTable)[idx].type : ((Rec*)d2_FileObjTable)[base].type) {
		case 5:
		case 8:
			if (base != -1) {
				result = d2_DrawSpriteFromSet(x, y, surface, result, base - idx);
				break;
			}
		case 1:
		case 4:
			result = d2_DrawSpriteFromSet(x, y, surface, result, 0);
			break;
		case 2:
		case 3:
		case 6:
		case 7:
			return result;
		}
	}
	return result;
#endif
}
