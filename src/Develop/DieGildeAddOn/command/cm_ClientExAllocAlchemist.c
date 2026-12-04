extern char gm_EntitySlotTable[];
extern char g_699364[];
extern int nt_ClientSocket;
int rand(void);
int srv_SeedRandom(int);
int ahm_ExAllocAlchemist(int *);

/* ADDRESS: GOLDTL 0x004cdb10 */
/* ADDRESS: GOLDDE 0x004bb2f0 */
int cm_ClientExAllocAlchemist(int *p, unsigned char *out)
{
    int v;

    if (out) {
        out[0] = 2;
        out[1] = 0;
        *(int *)(out + 6) = 0;
    }
    if (*&nt_ClientSocket != -1) {
        *(int *) &g_699364 = p[5];
    } else {
        p[4] = rand();
    }
    srv_SeedRandom(p[4]);
    v = ahm_ExAllocAlchemist(&p[4]);
    if (v == 0xffff) return -1;
    if (out) {
        out[0] = 1;
        out[1] = 1;
        *(int *)(out + 6) = 540 * v + (int) &gm_EntitySlotTable;
    }
    return 0;
}
