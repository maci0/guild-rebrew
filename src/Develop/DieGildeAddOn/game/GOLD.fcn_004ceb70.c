/* ADDRESS: GOLD 0x004ceb70 */
int d3_GetObjectEntity(int param)
{
    int* ptr = (int*) (param + 0x200);
    return *ptr;
}
