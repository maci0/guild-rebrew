/* ADDRESS: GOLD 0x0043faa0 */
void* __cdecl d3_AcquireFloorTextureCacheSlot(void)
{
    char* slot;
    char* oldest;
    unsigned int count;
    unsigned int now;
    unsigned int stamp;
    unsigned int i;

    slot = *(char**)0x63374c;
    count = *(unsigned int*)0x633744;
    now = *(unsigned int*)0x63343c;
    oldest = 0;
    stamp = now;
    for (i = 0; i < count; i++, slot += 0x44) {
        if (*(char**)slot == 0) {
            *(unsigned int*)(slot + 4) = now;
            return slot;
        }
        if (*(unsigned int*)(slot + 4) < stamp) {
            stamp = *(unsigned int*)(slot + 4);
            oldest = slot;
        }
    }
    if (oldest) {
        char* resource;
        resource = *(char**)oldest;
        *(unsigned int*)(oldest + 4) = now;
        if (resource)
            *(int*)(resource + 0x58) = 0;
    }
    return oldest;
}
