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

extern int g_62aa88, g_6ed938, g_6f5e00, g_6f5ea0;
extern int *g_6f267c;
extern int g_6f5e80[8];
extern char *d2_Controls;
extern Player *g_6f5e78;
extern char g_602548[], g_62aab4[];
extern char *g_143a614, *g_143a63c, *g_144abf4;

int __cdecl d2_SetForm(int form, int index);
void __cdecl io_AppendText(const char *text);
Player *__cdecl d3_GetSceneById(int id);
int __cdecl d2_AddElementToWindow(short x, short y, int image, int window);
int __cdecl fcn_005de7a2(char *out, const char *format, ...);
void __cdecl d2_ShowTxt(short x, short y, const char *text, int window);
char *__cdecl strcat(char *dest, const char *src);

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
            fcn_005de7a2(text, g_62aab4, label, player->first, player->second);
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
