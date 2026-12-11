extern int d2_InfoPanelChildWindowId;
extern int *g_6f2f60;
extern unsigned char g_slot_table[];
extern int d2_CurrentWindowId;
extern char *d2_CurrentWindow;
extern short g_f8f39c[];
extern int g_6f3844;
extern int g_6f3874;

int d2_CreateChildWindow(short x, short y, short width, short height, unsigned int flags, int parent);
int d2_AddElementToWindow(short x, short y, int image, int window);
void io_AppendText(int text);
/* ADDRESS: GOLD 0x005ba310 */
void d2_CreateInfoPanelChild(int parent, short x, short y, unsigned int index, int text)
{
    int *p;

    if (d2_InfoPanelChildWindowId == -1)
    {
        p = &g_6f3844;
        do
        {
            p[-1] = -1;
            p[0] = 0;
            p += 2;
        }
        while ((int)p < (int)&g_6f3874);

        g_6f2f60 = (int *) &g_slot_table[(index & 0xffff) * 135 * 4];
        d2_InfoPanelChildWindowId = d2_CreateChildWindow(x, y, 0xcd, 0xc4, 0x10, parent);
        d2_AddElementToWindow(0, 0, 0x587, d2_InfoPanelChildWindowId);
        d2_CreateChildWindow(0, 0x2c, *(short *) (d2_CurrentWindow + 8), 0x1e, 0x110, d2_CurrentWindowId);
        g_f8f39c[d2_CurrentWindowId * 482] = 0x54;
        io_AppendText(text);
    }
}
