extern int __cdecl d2_LockSurface(char *s);
extern int __cdecl d3_UnlockSurfaceHandle(void *obj);
void *__cdecl memset(void *dst, int c, unsigned int count);

typedef struct tagRECT {
    int left;
    int top;
    int right;
    int bottom;
} RECT;

typedef struct tagDDBLTFX {
    int dwSize;
    int dwDDFX;
    int dwROP;
    int dwDDROP;
    int dwRotationAngle;
    int dwZBufferOpCode;
    int dwZBufferLow;
    int dwZBufferHigh;
    int dwZBufferBaseDest;
    int dwZDestConstBitDepth;
    int dwZDestConst;
    int dwZSrcConstBitDepth;
    int dwZSrcConst;
    int dwAlphaEdgeBlendBitDepth;
    int dwAlphaEdgeBlend;
    int dwReserved;
    int dwAlphaDestConstBitDepth;
    int dwAlphaDestConst;
    int dwAlphaSrcConstBitDepth;
    int dwAlphaSrcConst;
    int dwFillColor;
    int ddckDestColorkeyLow;
    int ddckDestColorkeyHigh;
    int ddckSrcColorkeyLow;
    int ddckSrcColorkeyHigh;
} DDBLTFX;

typedef int (__stdcall *BLTPROC)(void *self, RECT *dest, void *src,
                                 RECT *srcRect, unsigned long flags,
                                 DDBLTFX *fx);
/* ADDRESS: GOLD 0x004797c0 */
int __cdecl d2_ClearSurfaceClippedRect(int param_1, int param_2, int param_3, int param_4, char *param_5)
{
    DDBLTFX fx;
    RECT rc;
    int handle;

    if (param_5 == 0)
        return 0;

    handle = *(int *)(param_5 + 0x34);
    if (handle != 0)
        d3_UnlockSurfaceHandle(param_5);

    if (*(int *)(param_5 + 0x20) == 0) {
        memset(*(void **)(param_5 + 0x1c), 0,
               *(int *)(param_5 + 0xc) * *(int *)(param_5 + 8));
    } else {
        if (param_1 < *(int *)(param_5 + 0x24))
            param_1 = *(int *)(param_5 + 0x24);
        rc.left = param_1;
        rc.top = param_2;
        rc.right = rc.left + param_3;
        rc.bottom = param_2 + param_4;
        if (rc.right > *(int *)(param_5 + 4) - 1)
            rc.right = *(int *)(param_5 + 4);
        if (rc.bottom > *(int *)(param_5 + 8) - 1)
            rc.bottom = *(int *)(param_5 + 8);
        if (rc.left < *(int *)(param_5 + 4) && param_2 < *(int *)(param_5 + 8)) {
            memset(&fx, 0, sizeof(fx));
            fx.dwFillColor = 0;
            fx.dwSize = sizeof(fx);
            (*(BLTPROC *)(*(int *)(*(int *)(param_5 + 0x20)) + 0x14))(
                *(void **)(param_5 + 0x20), &rc, 0, 0, 0x1000400, &fx);
        }
    }

    if (handle != 0) {
        d2_LockSurface(param_5);
        return 1;
    }
    d3_UnlockSurfaceHandle(param_5);
    return 1;
}
