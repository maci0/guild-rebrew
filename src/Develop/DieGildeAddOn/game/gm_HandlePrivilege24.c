void *memset(void *, int, unsigned int);
int __cdecl io_FormatTextBuffer(void *, int, int);
int __cdecl d2_ShowPrivilegMessage(void *, int, int);

/* ADDRESS: GOLDTL 0x004f8730 */
/* ADDRESS: GOLDDE 0x004e4510 */
int __cdecl gm_HandlePrivilege24(char *dx, int *si)
{
#if defined(REBREW_GOLDDE)
#define PRIVILEGE24_FORMAT 0x623dd8
#else
#define PRIVILEGE24_FORMAT 0x679060
#endif
    unsigned char buf[0x200];

    if (si[0] != 3 && si[0] != 1) return 1;
    if (dx[0x169] != 0x1d) return 1;
    if (si[0] == 3 && dx[2] == 6) {
        memset(buf, 0, 0x200);
        io_FormatTextBuffer(buf, 0x1da6, dx[9] ? 0x298 : 0x270);
        d2_ShowPrivilegMessage(buf, 0, 0x657c7);
    } else if (si[0] == 1 && dx[2] == 6) {
        io_FormatTextBuffer(si + 5, PRIVILEGE24_FORMAT, 0x1da5);
    }
    return 2;
#undef PRIVILEGE24_FORMAT
}
