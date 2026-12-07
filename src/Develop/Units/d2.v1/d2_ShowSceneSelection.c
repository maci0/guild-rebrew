typedef struct SceneEntry {
    int fields[3];
    int image;
} SceneEntry;
typedef struct WindowElement {
    char prefix[0x14];
    short width;
    short height;
    char suffix[0x2d4];
} WindowElement;
typedef struct Player {
    int id;
    int suffix;
    int unused;
    int icon;
    char flag;
    char pad;
    char first[16];
    char second[1];
} Player;
typedef struct Element {
    char pad0[0x14];
    short x, height;
    char pad1[0x10];
    int marked;
    char pad2[0x20];
    int enabled;
    char pad3[0x170];
    int kind;
    char pad4[0x128];
} Element;

extern int g_62aa7c;
extern int g_62aa80;
extern int g_62aa84;
extern int g_62aa88, g_6ed938, g_6f5e00, g_6f5ea0;
extern int g_144abe8;
extern int g_144abec;
extern int g_144abf0;
extern int g_9364dc;
extern char *d2_Controls;
extern int *g_6f267c;
extern int g_6f5e2c;
extern char g_602548[], g_62aab4[];
extern unsigned char g_6f5e30;
extern unsigned char g_6f5e2b;
extern unsigned char g_6f5e31;
extern char g_6f5e32[];
extern char g_6f5e42[];
extern char g_62359c[];
extern char g_62aaac[];
extern char *g_143a614, *g_143a63c, *g_144abf4;
extern char *g_143a7fc[];
extern char *g_143a680[];
extern char *g_143b3d8[];
extern char *g_144abe0;
extern char *g_144abe4;
extern int g_6f5e80[8];
extern SceneEntry *g_6f5e78;

extern SceneEntry *d3_GetSceneById(int);
extern int d2_SetForm(int, int);
extern void io_AppendText(const char *);
extern int d2_AddElementToWindow(short, short, int, int);
extern int sprintf(char *, const char *, ...);
extern int d2_ShowTxt(short, short, const char *, int);

void d2_CreateButtonRow(int, int, int *, int, ...);
char *strcat(char *dest, const char *src);

/* ADDRESS: GOLD 0x0058ac10 */
void __cdecl d2_ShowPlayerSelectionForm(void)
{
    d2_SetForm(g_62aa88, 4);
    d2_CreateButtonRow(g_6ed938, 0, &g_62aa7c, 2, g_144abe8, g_144abec);
    d2_SetForm(g_62aa88, 8);
    d2_CreateButtonRow(g_6ed938, 0, &g_62aa84, 1, g_144abf0);
    if (g_9364dc == 0x7f)
    {
        *(int *)((char *)((int*) d2_Controls) + g_62aa80 * 748 + 0x3c) = 1;
    }
}

/* ADDRESS: GOLD 0x0058ae70 */
void __cdecl d2_ShowSceneSelectionInfo(void)
{
    char text[256];
    SceneEntry *scene;
    int element;
    int x;
    register int y;
    register int lineHeight;
    const char *value;

    scene = d3_GetSceneById(g_6f267c[g_6f5ea0 + 1]);
    if (scene != 0)
        g_6f5e2c = scene->image;

    d2_SetForm(g_62aa88, 3);
    io_AppendText(g_602548);
    element = d2_AddElementToWindow(5, 10, g_6f5e2c + 0x59a, g_6ed938);
    x = ((WindowElement*) d2_Controls)[element].width + 15;

    value = g_6f5e30 == 0 ? g_143a614 : g_143a63c;
    sprintf(text, g_62359c, value, g_6f5e32, g_6f5e42);
    element = d2_ShowTxt(x, 10, text, g_6ed938);
    y = 10;
    lineHeight = ((WindowElement*) d2_Controls)[element].height + 2;
    y += lineHeight;

    if (g_6f5e30 == 1)
        value = g_143a7fc[g_6f5e2b];
    else
        value = g_143a680[g_6f5e2b];

    sprintf(text, g_62aaac, g_144abe0, value);
    d2_ShowTxt(x, y, text, g_6ed938);
    sprintf(text, g_62aaac, g_144abe4, g_143b3d8[g_6f5e31]);
    y += lineHeight;
    d2_ShowTxt(x, y, text, g_6ed938);
}

/* ADDRESS: GOLD 0x0058b070 */
void __cdecl d2_ShowScenePlayerList(void)
{
    char text[256];
    int y = 10;
    int i;
    Player *player;
    int index;
    char *label;

    d2_SetForm(g_62aa88, 1);
    io_AppendText(g_602548);
    i = 0;
    do {
        player = d3_GetSceneById(g_6f267c[i + 1]);
        if (player != 0) {
            index = d2_AddElementToWindow(5, y, player->icon + 0x59a, g_6ed938);
            label = player->flag == 0 ? g_143a614 : g_143a63c;
            sprintf(text, g_62aab4, label, player->first, player->second);
            if (player->suffix != 0)
                strcat(text, g_144abf4);
            d2_ShowTxt(((Element*) d2_Controls)[index].x + 10, y, text, g_6ed938);
            y += ((Element*) d2_Controls)[index].height + 5;
            g_6f5e80[i] = index;
            if (player == g_6f5e78)
                g_6f5ea0 = i;
            else {
                ((Element*) d2_Controls)[index].enabled = 1;
                ((Element*) d2_Controls)[index].kind = 3;
            }
            if (g_6f5e00 == player->id)
                ((Element*) d2_Controls)[index].marked = 1;
        }
    } while (++i < 8);
}
