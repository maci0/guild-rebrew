/* ADDRESS: GOLD 0x004ceb70 */
int gm_GetObjectField200(int param)
{
    int* ptr = (int*) (param + 0x200);
    return *ptr;
}
