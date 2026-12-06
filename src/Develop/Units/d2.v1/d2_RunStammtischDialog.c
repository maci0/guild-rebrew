extern int g_772514;
extern unsigned char *g_772500;
extern unsigned char *g_77255c;
extern int g_14ce8e0;
extern int g_774654;
extern char g_6aa924[];

void * __cdecl memset(void *, int, unsigned int);
void * __cdecl d2_LoadForm(int, int, char *);
void __cdecl d2_CenterDialogWindows(void *);
void __cdecl d2_SetForm(void *, int);
void __cdecl d2_InitWindowBounds(int);
void __cdecl d2_SetOverlayAnimation(int, int);
int __cdecl gm_LookupEntityRecordById(int);
void __cdecl d2_ClearWindowChildren(int, int);
int __cdecl io_AppendText(int, ...);
void __cdecl d2_BuildPersonStatusDesc(void *);
void __cdecl d2_DrawPersonCard(int, int, int, int, void *, int);
int __cdecl main_RunFrameLoop(void (__cdecl *)(int, int *), unsigned int);
void __cdecl d2_DestroyForm(void *);

typedef struct PersonCard {
    int entity;
    int unknown_04[3];
    int x;
    int y;
    int unknown_18[6];
    int active;
    int unknown_34;
} PersonCard;

/* ADDRESS: GOLDDE 0x00586cc0 */
/* ADDRESS: GOLDTL 0x005a1e40 */
void __cdecl d2_RunStammtischDialog(int gebaeude, int *objekt)
{
    int changed;
    void *dlg;
    int *src;
    PersonCard sel[4];
    PersonCard *p;
    register int n;
    register int *q;
    int ent;
    int i;

    memset(sel, 0, sizeof(sel));
    dlg = d2_LoadForm(0, 0, g_6aa924);
    d2_CenterDialogWindows(dlg);
    d2_SetForm(dlg, 0);
    d2_InitWindowBounds(g_772514);
    d2_SetOverlayAnimation(0, 0);
    src = objekt + 7;
    do {
        q = src;
        n = 0;
        changed = 0;
        p = sel;
        i = 4;
        do {
            ent = gm_LookupEntityRecordById(*q);
            if (ent != p->entity)
                changed = 1;
            if (ent != 0) {
                p->entity = ent;
                n++;
                p++;
            }
            q++;
        } while (--i);
        if (n < 4) {
            p = &sel[n];
            i = 4 - n;
            do {
                p->entity = 0;
                p++;
            } while (--i);
        }
        if (changed) {
            d2_SetForm(dlg, 1);
            d2_ClearWindowChildren(g_772514, 1);
            io_AppendText(0x188c, gebaeude);
            if (n == 0) {
                io_AppendText(0x188e);
            } else {
                int width = *(int *)(g_77255c + 0xc) - *(short *)(g_772500 + 0x1ebd8) * 2;
                int remainder_half;
                changed = width / 3;
                remainder_half = (width % 3) / 2;
                for (i = 0; i < n; i++) {
                    int col = i % 2;
                    int x = (col + 1) * changed + (remainder_half + (*(short *)(g_772500 + 0x1ebd8) + 10) * col) - 10;
                    sel[i].active = 1;
                    sel[i].x = x;
                    sel[i].y = (i / 2) * 130 + 100;
                    d2_BuildPersonStatusDesc(&sel[i]);
                    d2_DrawPersonCard(sel[i].x, sel[i].y, g_772514, 0x54, &sel[i], 1);
                }
            }
            d2_SetForm(dlg, 2);
            d2_ClearWindowChildren(g_772514, 1);
            if (n == 4)
                io_AppendText(0x1892);
        }
        if (g_14ce8e0)
            g_774654 = 1;
    } while (main_RunFrameLoop(d2_RunStammtischDialog, 0x677c7));
    d2_DestroyForm(dlg);
}

