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

extern int *g_6f267c;
extern int g_6f5ea0;
extern int g_6f5e2c;
extern int g_62aa88;
extern char g_602548[];
extern int g_6ed938;
extern char *d2_Controls;
extern unsigned char g_6f5e30;
extern unsigned char g_6f5e2b;
extern unsigned char g_6f5e31;
extern char g_6f5e32[];
extern char g_6f5e42[];
extern char g_62359c[];
extern char g_62aaac[];
extern char *g_143a614;
extern char *g_143a63c;
extern char *g_143a7fc[];
extern char *g_143a680[];
extern char *g_143b3d8[];
extern char *g_144abe0;
extern char *g_144abe4;

extern SceneEntry *__cdecl d3_GetSceneById(int);
extern int __cdecl d2_SetForm(int, int);
extern void __cdecl io_AppendText(const char *);
extern int __cdecl d2_AddElementToWindow(short, short, int, int);
extern int __cdecl fcn_005de7a2(char *, const char *, ...);
extern int __cdecl d2_ShowTxt(int, int, const char *, int);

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
    fcn_005de7a2(text, g_62359c, value, g_6f5e32, g_6f5e42);
    element = d2_ShowTxt(x, 10, text, g_6ed938);
    y = 10;
    lineHeight = ((WindowElement*) d2_Controls)[element].height + 2;
    y += lineHeight;

    if (g_6f5e30 == 1)
        value = g_143a7fc[g_6f5e2b];
    else
        value = g_143a680[g_6f5e2b];

    fcn_005de7a2(text, g_62aaac, g_144abe0, value);
    d2_ShowTxt(x, y, text, g_6ed938);
    fcn_005de7a2(text, g_62aaac, g_144abe4, g_143b3d8[g_6f5e31]);
    y += lineHeight;
    d2_ShowTxt(x, y, text, g_6ed938);
}
