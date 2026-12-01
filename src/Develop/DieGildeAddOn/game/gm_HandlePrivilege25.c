void *memset(void *, int, unsigned int);
int __cdecl io_FormatTextBuffer(void *, int, int);
int __cdecl d2_ShowPrivilegMessage(void *, int, int);

/* ADDRESS: GOLDTL 0x004f8800 */
/* ADDRESS: GOLDDE 0x004e45e0 */
int __cdecl gm_HandlePrivilege25(char *dx, int *si)
{
#if defined(REBREW_GOLDDE)
#define PRIVILEGE25_FORMAT 0x623dd8
#else
#define PRIVILEGE25_FORMAT 0x679060
#endif
    unsigned char buf[0x200];

    if (si[0] != 3 && si[0] != 1) return 1;
    if (dx[0x169] != 0x22) return 1;
    if (si[0] == 3 && dx[2] == 6) {
        memset(buf, 0, 0x200);
        io_FormatTextBuffer(buf, 0x1da8, dx[9] ? 0x29d : 0x275);
        d2_ShowPrivilegMessage(buf, 0, 0x657c7);
    } else if (si[0] == 1 && dx[2] == 6) {
        io_FormatTextBuffer(si + 5, PRIVILEGE25_FORMAT, 0x1da7);
    }
    return 2;
#undef PRIVILEGE25_FORMAT
}
