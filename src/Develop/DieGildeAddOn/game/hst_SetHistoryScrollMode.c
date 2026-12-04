

extern unsigned char hst_HistoryTextActive; /* 0x006f0724 */

void __cdecl hst_SetHistoryScrollMode(unsigned char value)
{
    hst_HistoryTextActive = value;
}
#include <string.h>
#include <stdio.h>

/* Name attested by the Gold syntax-error diagnostic. */
/* ADDRESS: GOLD 0x004b1fa0 */
int __cdecl hst_ParseText_Fake_1st_Pass(char* output, int id)
{
    char buffer[0x17d0];
    char message[0x100];
    char *open, *hash, *p;

    open = 0;
    hash = 0;
    if (*(int*)0xfe7c20 == 0) return 0;
    memset(buffer, 0, sizeof(buffer));
    if (id < 0x4800) {
        p = ((char**)0x143a1c0)[id];
        if (p == 0) return 0;
        if (strlen(p) > 0x17c0) {
            sprintf(message, (char*)0x601c88, id);
            return 0;
        }
        strncpy(buffer, p, 0x17c0);
    } else {
        strcpy(buffer, (char*)id);
    }
    p = buffer;
    while (*p) {
        if (*p == '[') {
            if (open != 0) goto syntax_error;
            open = p;
            ++p;
        } else if (*p == '#') {
            if (open == 0 || hash != 0) goto syntax_error;
            hash = p;
            ++p;
        } else if (*p == ']') {
            if (open == 0 || hash == 0) goto syntax_error;
            memcpy(p, p+1, strlen(p+1)+1);
            memcpy(open, hash+1, strlen(hash+1)+1);
            p += (open-hash)-1;
            hash = 0;
            open = 0;
        } else ++p;
    }
    if (open != 0 || hash != 0) goto syntax_error;
    sprintf(output, "%s", buffer);
    return 1;
syntax_error:
    sprintf(message, (char*)0x601c48, id-*(int*)0x601038);
    return 0;
}
