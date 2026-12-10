extern void *g_6ed9dc;
extern char *g_f8f080;
extern int g_5febc4;
extern int g_f8a664;
extern int g_f8a66c;
extern int g_5f323c;
extern int g_6310b4;
/* ADDRESS: GOLD 0x00477520 */
void d2_ResetSelectedControl(void)
{
    int i;

    if (g_6ed9dc != 0) {
        i = *(int *)((char *)g_6ed9dc + 0x134);
        *(int *)(g_f8f080 + i * 187 * 4 + 0x2c) = 0;
        g_6ed9dc = 0;
        if (g_5febc4 != -1) {
            g_5febc4 = -1;
            g_5f323c = g_f8a664;
            g_6310b4 = g_f8a66c;
        }
    }
}
