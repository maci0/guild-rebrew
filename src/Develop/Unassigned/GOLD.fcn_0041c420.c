/* ADDRESS: GOLD 0x0041c420 */
int __cdecl dd_GetBitDepthFlag(int param)
{
    if (param == 8) {
        return 0x800;
    } else if (param == 0x10) {
        return 0x400;
    } else if (param == 0x18) {
        return 0x200;
    }
    return param == 0x20 ? 0x100 : 0;
}
