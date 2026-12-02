extern int __cdecl unzlocal_GetCurrentFileInfoInternal(char *, char *, char *, int, int, int, int, int, int);
/* ADDRESS: GOLD 0x00468700 */
int __cdecl unz_ReadCurrentFileMetadata(char *p, int value, unsigned int count)
{
    int result;
    if (!p || !value || *(int *)(p + 0x7c))
        return -102;
    *(int *)(p + 0x14) = value;
    *(unsigned int *)(p + 0x10) = count;
    result = unzlocal_GetCurrentFileInfoInternal(p, p + 0x28, p + 0x78, 0, 0, 0, 0, 0, 0);
    *(int *)(p + 0x18) = result == 0;
    return result;
}
