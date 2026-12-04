/* ADDRESS: GOLD 0x005729a0 */
void he_ClearActionProgress(int param)
{
    *(int*) (param + 0x70) = 0;
}
