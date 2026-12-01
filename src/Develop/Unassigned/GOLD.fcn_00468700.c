extern int __cdecl fcn_00467c90(char *, char *, char *, int, int, int, int, int, int);
/* ADDRESS: GOLD 0x00468700 */
int __cdecl fcn_00468700(char *p, int value, unsigned int count)
{
    int result;
    if (!p || !value || *(int *)(p + 0x7c))
        return -102;
    *(int *)(p + 0x14) = value;
    *(unsigned int *)(p + 0x10) = count;
    result = fcn_00467c90(p, p + 0x28, p + 0x78, 0, 0, 0, 0, 0, 0);
    *(int *)(p + 0x18) = result == 0;
    return result;
}
