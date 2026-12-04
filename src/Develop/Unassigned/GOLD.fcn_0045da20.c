void* __cdecl m_alloc(unsigned int size, const char* file_and_line);
void __cdecl fcn_0045d680(void *p, int flag);
extern int gm_GameTicks;
/* ADDRESS: GOLD 0x0045da20 */
void *__cdecl fcn_0045da20(unsigned int a, unsigned int b, unsigned int c)
{
    char *p = m_alloc(0xacc, "d3_sky:Create");
    if (p) {
        *(int *)(p + 0xaa4) = -1;
        *(int *)(p + 0xac0) = 0;
        *(unsigned int *)(p + 0xab4) = a;
        *(unsigned int *)(p + 0xac4) = *(unsigned int *) &gm_GameTicks;
        *(int *)(p + 0xac8) = 0;
        *(unsigned int *)(p + 0xab8) = b;
        *(unsigned int *)(p + 0xabc) = c;
        fcn_0045d680(p, 1);
    }
    return p;
}
