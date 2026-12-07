struct d2_TextObj
{
    char pad0[0x14];
    unsigned short f14;
    char pad1[0x46];
    int f5c;
    int f60;
    char pad2[0x10];
    short f74;
    char pad3[0x02];
    char *f78;
    char pad4[0x270];
};

extern char *d2_Controls;
unsigned short __cdecl d2_CalcTextWidth(char *text, int width);
/* ADDRESS: GOLD 0x004734c0 */
void __cdecl d2_SetControlTextByIndex(int index, char *text)
{
    char c;
    char *s;
    char *d;

    s = text;
    d = ((struct d2_TextObj*) d2_Controls)[index].f78;
    do
    {
        c = *s++;
        *d++ = c;
    } while (c != 0);

    if (((struct d2_TextObj*) d2_Controls)[index].f5c == 0 && ((struct d2_TextObj*) d2_Controls)[index].f60 == 0)
        ((struct d2_TextObj*) d2_Controls)[index].f14 = d2_CalcTextWidth(text, ((struct d2_TextObj*) d2_Controls)[index].f74);
}
