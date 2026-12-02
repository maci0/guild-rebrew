/* ADDRESS: GOLD 0x004ecdb0 */
/* ADDRESS: GOLDTL 0x004eebb0 */
/* ADDRESS: GOLDDE 0x004daf80 */
int __cdecl ahm_AccumulateClampedValue(void *a, void *b)
{
    float t;

    t = *(float *)((char *)a + 0x10) + *(float *)((char *)b + 4);
    t = (t > 0.0f ? t : 0.0f) < 1.0f
        ? (t > 0.0f ? t : 0.0f) : 1.0f;
    *(float *)((char *)b + 4) = t;
    return 1;
}
