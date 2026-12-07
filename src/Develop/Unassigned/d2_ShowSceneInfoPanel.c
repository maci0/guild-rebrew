extern int g_62c418;
extern int *g_6f2f60;
extern int g_770b80[];
extern int g_6ed938;
extern short *g_6ed980;
extern short g_f8f39c[];
extern int g_6f3844;
extern int g_6f3874;

int __cdecl d2_CreateChildWindow(short x, short y, short width, short height, unsigned int flags, int parent);
int __cdecl d2_AddElementToWindow(short x, short y, int image, int window);
void __cdecl io_AppendText(int text);
/* ADDRESS: GOLD 0x005ba310 */
void __cdecl d2_ShowSceneInfoPanel(int parent, short x, short y, unsigned int index, int text)
{
    int *p;

    if (g_62c418 == -1)
    {
        p = &g_6f3844;
        do
        {
            p[-1] = -1;
            p[0] = 0;
            p += 2;
        }
        while ((int)p < (int)&g_6f3874);

        g_6f2f60 = &g_770b80[(index & 0xffff) * 135];
        g_62c418 = d2_CreateChildWindow(x, y, 0xcd, 0xc4, 0x10, parent);
        d2_AddElementToWindow(0, 0, 0x587, g_62c418);
        d2_CreateChildWindow(0, 0x2c, g_6ed980[4], 0x1e, 0x110, g_6ed938);
        g_f8f39c[g_6ed938 * 482] = 0x54;
        io_AppendText(text);
    }
}
