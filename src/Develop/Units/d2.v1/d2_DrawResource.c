#if !defined(REBREW_GOLD)
extern int d2_ResourceCount;
extern signed char d2_ResourceResolutionTier;
#endif

// SIZE 0x54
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

extern char* d2_FileObjTable;

int __cdecl d2_GetResourceData(int);
#if defined(REBREW_GOLD)
int __cdecl d2_LockSurface(char* s);
int __cdecl d3_UnlockSurfaceHandle(void* obj);
void __cdecl d2_DrawShapeFrame(int, int, int, char*, unsigned char);
void __cdecl d2_AddDirtyRect();
#else
int __cdecl d2_DrawSpriteFromSet(int, int, int, int, int);
#endif


/* ADDRESS: GOLD 0x0046d030 */
/* ADDRESS: GOLDTL 0x00469ea0 */
int __cdecl d2_DrawResource(int x, int y, int idx, int surface)
{
	int result;
	int base;
#if defined(REBREW_GOLD)
	int type;

	result = 0;
	if (idx <= *(int*) 0x6ed91c) {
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
			idx += *(signed char*) 0x6ed934;
		}
		if (result == 0) {
			result = ((Rec*)d2_FileObjTable)[idx].x34;
		}
		type = (base == -1) ? ((Rec*)d2_FileObjTable)[idx].type : ((Rec*)d2_FileObjTable)[base].type;
		if (d2_LockSurface((char*) surface)) {
			switch (type) {
			case 1:
			case 4:
				d2_DrawShapeFrame((short) x, (short) y, surface, (char*) result, 0);
				break;
			case 17:
				((void (__cdecl *)(int, int, int, int)) 0x541cb0)(x, y, surface, result);
				break;
			case 5:
			case 8:
				if (base != -1) {
					d2_DrawShapeFrame((short) x, (short) y, surface, (char*) result, (base - idx));
				} else {
					d2_DrawShapeFrame((short) x, (short) y, surface, (char*) result, 0);
				}
				break;
			}
			d2_AddDirtyRect((short) x, (short) y, ((Rec*)d2_FileObjTable)[idx].w, ((Rec*)d2_FileObjTable)[idx].h);
			d3_UnlockSurfaceHandle((void*) surface);
		}
	}

	/* Gold callers discard EAX; native has no result return. */
#else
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
