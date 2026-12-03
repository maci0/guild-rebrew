

extern int g_00760440; /* 0x00760440 */
extern int d3_SelectionBoxActive;
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;
extern float d3_ViewportCenterX;
extern float d3_ViewportCenterY;
extern char* ch_ContextCharacters[32];
extern int d3_ActiveScene;
extern float d3_ProjectionDist;
extern float flt_0_0;
extern double g_6629c8;
extern unsigned short gm_LocalPlayerSlot;
extern short io_CursorXGold;
extern short io_CursorYGold;

void __cdecl d3_ResetSelectionBox(void)
{
    g_00760440 = 0;
}

#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#define MINV(a, b) ((a) < (b) ? (a) : (b))

typedef struct D3_VEC4 {
    float x;
    float y;
    float z;
    float w;
} D3_VEC4;

typedef struct D3_VERTEX80 {
    float x;
    float y;
    float z;
    char pad[0x44];
} D3_VERTEX80;

int __cdecl gm_GetEntityUiFlags(int, int, int, char*);

/* Inferred: update character highlight flags inside the active drag rectangle. */
/* ADDRESS: GOLD 0x0052ef10 */
void __cdecl d3_UpdateSelectionBoxHighlights(void)
{
    int x, y, left, top, right, bottom, k, i;
    int minX, maxX, minY, maxY;
    float reciprocal;
    char *character, *owner;
    D3_VERTEX80 *v;
    D3_VEC4 c;
    if (d3_SelectionBoxActive != 0) {
        minX = *(int*)0xfc2930;
        maxX = *(int*)0xfc2938 - 1;
        d3_SelectionBoxEndX = MINV(MAXV(minX, io_CursorXGold), maxX);
        minY = *(int*)0xfc2934;
        maxY = *(int*)0xfc293c - 1;
        d3_SelectionBoxEndY = MINV(MAXV(minY, io_CursorYGold), maxY);
        left = MINV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
        top = MINV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
        right = MAXV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
        bottom = MAXV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
        for (k = 0; k < 32; k++) {
            character = ch_ContextCharacters[k];
            if (character == 0 || character[8] == 0) continue;
            i = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, 0, character);
            character[0x188] = 0;
            if ((i & 0x800) == 0) continue;
            owner = *(char**)(character + 0x184);
            if (owner == 0 || *(int*)(owner + 0x88) != d3_ActiveScene) continue;
            owner = *(char**)(owner + 0x34);
            if (*(char**)(owner + 0x1cc) == 0) continue;
            c.x = 0.0f;
            c.y = 0.0f;
            c.z = 0.0f;
            v = **(D3_VERTEX80***)(owner + 0x1cc);
            for (i = 0; i < 8; i++) {
                c.x += v[i].x;
                c.y += v[i].y;
                c.z += v[i].z;
            }
            c.x = (float)(c.x * 0.125);
            c.y = (float)(c.y * 0.125);
            /* Native52f081..52f090 converts the reciprocal to int before projection. */
            reciprocal = (float)(int)(1.0 / (c.z * 0.125));
            x = (int)(d3_ProjectionDist * reciprocal * c.x + d3_ViewportCenterX);
            y = (int)(*(float*)0xfc2944 * reciprocal * c.y + d3_ViewportCenterY);
            if (x >= left && x <= right && y >= top && y <= bottom) character[0x188] = 1;
        }
    }
}

int __cdecl gm_GetEntityControlMask(int, char*);

/* Inferred: update character highlight flags inside the active drag rectangle. */
/* ADDRESS: GOLD 0x0052f100 */
void __cdecl d3_UpdateControllableBoxHighlights(void)
{
    int x, y, left, top, right, bottom, k, i;
    int minX, maxX, minY, maxY;
    float reciprocal;
    char *character, *owner;
    D3_VERTEX80 *v;
    D3_VEC4 c;
    if (d3_SelectionBoxActive != 0) {
        minX = *(int*)0xfc2930;
        maxX = *(int*)0xfc2938 - 1;
        d3_SelectionBoxEndX = MINV(MAXV(minX, io_CursorXGold), maxX);
        minY = *(int*)0xfc2934;
        maxY = *(int*)0xfc293c - 1;
        d3_SelectionBoxEndY = MINV(MAXV(minY, io_CursorYGold), maxY);
        left = MINV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
        top = MINV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
        right = MAXV(d3_SelectionBoxStartX, d3_SelectionBoxEndX);
        bottom = MAXV(d3_SelectionBoxStartY, d3_SelectionBoxEndY);
        for (k = 0; k < 32; k++) {
            character = ch_ContextCharacters[k];
            if (character == 0 || character[8] == 0) continue;
            i = gm_GetEntityControlMask(gm_LocalPlayerSlot, character);
            character[0x188] = 0;
            if ((i & 0x800) == 0) continue;
            owner = *(char**)(character + 0x184);
            if (owner == 0 || *(int*)(owner + 0x88) != d3_ActiveScene) continue;
            owner = *(char**)(owner + 0x34);
            if (*(char**)(owner + 0x1cc) == 0) continue;
            c.x = 0.0f;
            c.y = 0.0f;
            c.z = 0.0f;
            v = **(D3_VERTEX80***)(owner + 0x1cc);
            for (i = 0; i < 8; i++) {
                c.x += v[i].x;
                c.y += v[i].y;
                c.z += v[i].z;
            }
            c.x = (float)(c.x * 0.125);
            c.y = (float)(c.y * 0.125);
            /* Native52f26d..52f27c converts the reciprocal to int before projection. */
            reciprocal = (float)(int)(1.0 / (c.z * 0.125));
            x = (int)(d3_ProjectionDist * reciprocal * c.x + d3_ViewportCenterX);
            y = (int)(*(float*)0xfc2944 * reciprocal * c.y + d3_ViewportCenterY);
            if (x >= left && x <= right && y >= top && y <= bottom) character[0x188] = 1;
        }
    }
}

void __cdecl dd_DrawLine(int, int, int, int, int);

/* Inferred: draw the four edges of the active Gold drag-selection rectangle. */
/* ADDRESS: GOLD 0x0052f2f0 */
void __cdecl d3_DrawDragSelectionBox(void)
{
    if (d3_SelectionBoxActive) {
        dd_DrawLine(d3_SelectionBoxStartX, d3_SelectionBoxStartY,
            d3_SelectionBoxEndX, d3_SelectionBoxStartY, -1);
        dd_DrawLine(d3_SelectionBoxEndX, d3_SelectionBoxStartY,
            d3_SelectionBoxEndX, d3_SelectionBoxEndY + 1, -1);
        dd_DrawLine(d3_SelectionBoxEndX, d3_SelectionBoxEndY,
            d3_SelectionBoxStartX, d3_SelectionBoxEndY, -1);
        dd_DrawLine(d3_SelectionBoxStartX, d3_SelectionBoxEndY,
            d3_SelectionBoxStartX, d3_SelectionBoxStartY, -1);
    }
}
