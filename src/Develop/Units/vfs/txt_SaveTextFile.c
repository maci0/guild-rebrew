extern int __cdecl sprintf(void *, unsigned long, unsigned long, unsigned long, void *);
extern void *__cdecl _wfopen(void *, unsigned long);
extern void __cdecl fseek(void *, int, int);
extern void __cdecl fwrite(void *, int, int, void *);
extern void __cdecl fclose(void *);
extern void __cdecl m_FreeTracked(unsigned long);
#include "txt_text_buffer.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char txt_TextSourceDir[];
extern char txt_TextRecords[][0x50];
extern char main_IniLanguage[];
__declspec(dllimport) int __stdcall MessageBoxA(void*, const char*, const char*, unsigned int);

/* ADDRESS: GOLDTL 0x0042dac0 */
int __cdecl txt_SaveTextFile(int a)
{
    char buf[0x104];
    void* f;
    int n, v;
    int *first, *last;


    sprintf(buf, 0x679de4, (unsigned long) txt_TextSourceDir, (unsigned long) main_IniLanguage, txt_TextBanks[a]);
    f = _wfopen(buf, (unsigned long) str_wb);
    if (f == 0) {
        MessageBoxA(0, "Could not write ResourceFile!", "txt_SaveTextFile", 0x30);
        m_FreeTracked((unsigned long) txt_TextBuffer);
        txt_TextBuffer = 0;
        return 0;
    }
    fseek(f, 0, 0);
    first = (int*) (txt_TextBanks[a] + 0x60);
    last = (int*) (txt_TextBanks[a] + 0x64);
    n = *last - *first + 1;
    fwrite(&n, 4, 1, f);
    fwrite(first, 4, 1, f);
    fwrite(last, 4, 1, f);
    for (n = *first; n < *last + 1; n++) {
        v = (int) txt_TextEntries[n] - *(int *)(txt_TextBanks[a] + 0x68);
        fwrite(&v, 4, 1, f);
    }
    for (n = *first; n < *last + 1; n++) {
        fwrite(txt_TextRecords[n], 0x50, 1, f);
    }
    for (n = *first; n < *last + 1; n++) {
        fwrite(txt_EntryVariantKinds + n, 1, 1, f);
    }

    fwrite(txt_TextBanks[a] + 0x6c, 4, 1, f);
    fwrite(*(void**) (txt_TextBanks[a] + 0x68), *(int *)(txt_TextBanks[a] + 0x6c), 1, f);
    fclose(f);
    return 1;
}
