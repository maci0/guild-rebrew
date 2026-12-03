extern int d2_DialogCloseRequested;
extern unsigned short gm_LocalPlayerSlot;
/* ADDRESS: GOLDTL 0x005373b0 */
void __cdecl main_PopFrameLoopsToBase(void)
{
    int a;
    int b;

    if (gm_LocalPlayerSlot == 0xffff) {
        return;
    }
    a = *(int*) 0x774650;
    b = *(int*) 0x774658;
    if (a > b) {
        d2_DialogCloseRequested = a - b;
    }
}
