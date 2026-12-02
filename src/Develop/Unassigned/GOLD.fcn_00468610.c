/* ADDRESS: GOLD 0x00468610 */
int __cdecl unz_GetCurrentFilePosition(int param)
{
    int ptr;
    if (param == 0) {
        return 0xffffff9a;
    }
    ptr = *(int*)(param + 0x7c);
    if (ptr == 0) {
        return 0xffffff9a;
    }
    return *(int*)(ptr + 0x18);
}
