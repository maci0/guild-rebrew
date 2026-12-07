extern int g_62aa7c;
extern int g_62aa80;
extern int g_62aa84;
extern int g_62aa88;
extern int g_6ed938;
extern int g_144abe8;
extern int g_144abec;
extern int g_144abf0;
extern int g_9364dc;
extern char *d2_Controls;

void __cdecl d2_SetForm(int form, int value);
int __cdecl d2_CreateButtonRow();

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
