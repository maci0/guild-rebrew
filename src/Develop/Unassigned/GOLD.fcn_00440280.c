/* ADDRESS: GOLD 0x00440280 */
int __cdecl d3_FindMappedVertex(char *p, int position, int kind, unsigned char value)
{
    int result;
    int *entry;
    result = 0;
    if (p && (entry = *(int **)(p + 0x34)) != 0) {
        for (; entry[1] >= 0; entry += 5) {
            if (kind == entry[1] && position >= entry[2] && position <= entry[3]) {
                if (*(unsigned char *)(entry + 4) == 255)
                    *(unsigned char *)(entry + 4) = value;
                result = (entry[0] - entry[2] + position) * 0x50 + *(int *)(p + 0x1c);
                break;
            }
        }
    }
    return result;
}
