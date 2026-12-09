int he_FreeAction(int a);

typedef struct {
    char pad70[0x70];
    int f70;
    char pad74[0x38];
    unsigned char b_ac;
} HE_TIMER_ACTION;

/* ADDRESS: GOLD 0x00548510 */
/* ADDRESS: GOLDTL 0x005504c0 */
/* ADDRESS: GOLDDE 0x00536920 */
unsigned char he_StepActionTimer(HE_TIMER_ACTION *a)
{
    int v;

    v = a->f70;
    if (v == -2 || (v == 0 && a->b_ac <= 0)) {
        return he_FreeAction((int) a);
    }
    if (v == 0) {
        return --a->b_ac;
    }
    return v;
}
