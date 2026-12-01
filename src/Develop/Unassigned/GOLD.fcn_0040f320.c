int __cdecl m_is_tracked(void* pointer);
void __cdecl evt_LogScriptError(char* script, unsigned int position, const char* message);
/* ADDRESS: GOLD 0x0040f320 */
int __cdecl fcn_0040f320(char **handle, int *x, int *y, int *z)
{
    char *p = *handle;
    float fy, fz;
    if (!m_is_tracked(p)) {
        char *script = *(char **)0x6332b8;
        evt_LogScriptError(script, *(unsigned int *)(script + 0x118), "SetEmitterVelocity: invalid handle...");
        return 0;
    }
    fy = *y * *(float *)0x5eb7f0;
    fz = *z * *(float *)0x5eb7f0;
    *(float *)(p + 0x78) = *x * *(float *)0x5eb7f0;
    *(float *)(p + 0x7c) = fy;
    *(float *)(p + 0x80) = fz;
    return 0;
}
