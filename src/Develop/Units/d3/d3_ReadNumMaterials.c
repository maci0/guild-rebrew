extern void __cdecl fcn_004011f0(void *p, void *field);
extern void *__cdecl m_alloc(int size, void *pool);
extern char str_d3_io_b_BGIMaterialBuffer;

/* ADDRESS: GOLDTL 0x0044dcf0 */
/* ADDRESS: GOLDDE 0x00443a30 */
void __cdecl d3_ReadNumMaterials(void *p, char *obj)
{
    int count;

    fcn_004011f0(p, obj + 0xc);
    count = *(int *)(obj + 0xc);
    *(int *)(obj + 8) = 0;
    if (count > 0)
        *(void **)(obj + 0x10) = m_alloc(count * 224, &str_d3_io_b_BGIMaterialBuffer);
}
