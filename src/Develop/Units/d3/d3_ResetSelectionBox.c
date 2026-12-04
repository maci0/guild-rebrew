

extern int g_00760440; /* 0x00760440 */
extern char* ch_ContextCharacters[32];
extern int d3_ActiveScene;
extern float flt_0_0;
extern unsigned short gm_LocalPlayerSlot;
extern short io_CursorXGold;
extern short io_CursorYGold;

void __cdecl d3_ResetSelectionBox(void)
{
    g_00760440 = 0;
}

/* Inferred: update character highlight flags inside the active drag rectangle. */
/* ADDRESS: GOLD 0x0052ef10 */
void __cdecl d3_UpdateSelectionBoxHighlights(void)
{
    int x, y, left, top, right, bottom, i, k, flags, reciprocal;
    char *character, *owner, *mesh, *vertex;
    float sx, sy, sz;
    if (!*(int*)0x760440) return;
    x = io_CursorXGold;
    if (x < *(int*)0xfc2930) x = *(int*)0xfc2930;
    if (x >= *(int*)0xfc2938 - 1) x = *(int*)0xfc2938 - 1;
    y = io_CursorYGold;
    if (y < *(int*)0xfc2934) y = *(int*)0xfc2934;
    if (y >= *(int*)0xfc293c - 1) y = *(int*)0xfc293c - 1;
    *(int*)0x76044c = x;
    *(int*)0x760450 = y;
    left = *(int*)0x760444 < x ? *(int*)0x760444 : x;
    right = *(int*)0x760444 > x ? *(int*)0x760444 : x;
    top = *(int*)0x760448 < y ? *(int*)0x760448 : y;
    bottom = *(int*)0x760448 > y ? *(int*)0x760448 : y;
    for (i = 0; i < 32; ++i) {
        character = (ch_ContextCharacters)[i];
        if (!character || !character[8]) continue;
        flags = ((int (__cdecl*)(unsigned int, int, int, char*))0x503530)(gm_LocalPlayerSlot, 0, 0, character);
        character[0x188] = 0;
        if (!(flags & 0x800)) continue;
        owner = *(char**)(character + 0x184);
        if (!owner || *(int*)(owner + 0x88) != d3_ActiveScene) continue;
        mesh = *(char**)(*(char**)(owner + 0x34) + 0x1cc);
        if (!mesh) continue;
        vertex = *(char**)mesh;
        sx = sy = sz = flt_0_0;
        for (k = 0; k < 8; ++k, vertex += 0x50) {
            sx += *(float*)vertex;
            sy += *(float*)(vertex + 4);
            sz += *(float*)(vertex + 8);
        }
        sx = (float)(sx * *(double*)0x5eeb90);
        sy = (float)(sy * *(double*)0x5eeb90);
        /* Native52f081..52f090 converts the reciprocal to int before projection. */
        reciprocal = (int)(*(double*)0x5eb8a8 / (sz * *(double*)0x5eeb90));
        x = (int)(*(float*)0xfc5348 * (float)reciprocal * sx + *(float*)0xfe75fc);
        y = (int)(*(float*)0xfc2944 * (float)reciprocal * sy + *(float*)0xfe7604);
        if (x >= left && x <= right && y >= top && y <= bottom) character[0x188] = 1;
    }
}

int __cdecl gm_GetEntityControlMask(int, char*);

/* Inferred: update character highlight flags inside the active drag rectangle. */
/* ADDRESS: GOLD 0x0052f100 */
void __cdecl d3_UpdateControllableBoxHighlights(void)
{
    int x, y, left, top, right, bottom, i, k, flags, reciprocal;
    char *character, *owner, *mesh, *vertex;
    float sx, sy, sz;
    if (!*(int*)0x760440) return;
    x = io_CursorXGold;
    if (x < *(int*)0xfc2930) x = *(int*)0xfc2930;
    if (x >= *(int*)0xfc2938 - 1) x = *(int*)0xfc2938 - 1;
    y = io_CursorYGold;
    if (y < *(int*)0xfc2934) y = *(int*)0xfc2934;
    if (y >= *(int*)0xfc293c - 1) y = *(int*)0xfc293c - 1;
    *(int*)0x76044c = x;
    *(int*)0x760450 = y;
    left = *(int*)0x760444 < x ? *(int*)0x760444 : x;
    right = *(int*)0x760444 > x ? *(int*)0x760444 : x;
    top = *(int*)0x760448 < y ? *(int*)0x760448 : y;
    bottom = *(int*)0x760448 > y ? *(int*)0x760448 : y;
    for (i = 0; i < 32; ++i) {
        character = (ch_ContextCharacters)[i];
        if (!character || !character[8]) continue;
        flags = gm_GetEntityControlMask(gm_LocalPlayerSlot, character);
        character[0x188] = 0;
        if (!(flags & 0x800)) continue;
        owner = *(char**)(character + 0x184);
        if (!owner || *(int*)(owner + 0x88) != d3_ActiveScene) continue;
        mesh = *(char**)(*(char**)(owner + 0x34) + 0x1cc);
        if (!mesh) continue;
        vertex = *(char**)mesh;
        sx = sy = sz = flt_0_0;
        for (k = 0; k < 8; ++k, vertex += 0x50) {
            sx += *(float*)vertex;
            sy += *(float*)(vertex + 4);
            sz += *(float*)(vertex + 8);
        }
        sx = (float)(sx * *(double*)0x5eeb90);
        sy = (float)(sy * *(double*)0x5eeb90);
        /* Native52f26d..52f27c converts the reciprocal to int before projection. */
        reciprocal = (int)(*(double*)0x5eb8a8 / (sz * *(double*)0x5eeb90));
        x = (int)(*(float*)0xfc5348 * (float)reciprocal * sx + *(float*)0xfe75fc);
        y = (int)(*(float*)0xfc2944 * (float)reciprocal * sy + *(float*)0xfe7604);
        if (x >= left && x <= right && y >= top && y <= bottom) character[0x188] = 1;
    }
}

void __cdecl dd_DrawLine(int, int, int, int, int);

/* Inferred: draw the four edges of the active Gold drag-selection rectangle. */
/* ADDRESS: GOLD 0x0052f2f0 */
void __cdecl d3_DrawDragSelectionBox(void)
{
    if (*(int*)0x760440) {
        dd_DrawLine(*(int*)0x760444, *(int*)0x760448,
            *(int*)0x76044c, *(int*)0x760448, -1);
        dd_DrawLine(*(int*)0x76044c, *(int*)0x760448,
            *(int*)0x76044c, *(int*)0x760450 + 1, -1);
        dd_DrawLine(*(int*)0x76044c, *(int*)0x760450,
            *(int*)0x760444, *(int*)0x760450, -1);
        dd_DrawLine(*(int*)0x760444, *(int*)0x760450,
            *(int*)0x760444, *(int*)0x760448, -1);
    }
}
