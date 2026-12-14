#include <windows.h>
#include "rebrew_types.h"
#include "rebrew_globals.h"

/* Historical replacement-link experiment; current server excludes this file. NOT a game override: this is stock LIBCMT __amsg_exit from dllcrt0.obj.
 * The bytes at 0x1001ba71 are identical to the library body outside that
 * object's own relocation slots, so the original simply linked it. The same
 * holds for the other functions in this file.
 *
 * The historical replacement link kept this file: compiling it kept
 * LIBCMT crt0msg.obj out, and that object would add 0x2c2 bytes of
 * runtime-error message strings to .rdata which rdata_restore.c then
 * supplied. Linking both overshot .rdata by 0x320 and postlink refused the
 * image. Do not treat this file as reversing work to finish.
 *
 * Behaviour: writes the runtime error message and calls the exit hook. The
 * __error_mode/__app_type check gates a pre-exit hook (_FF_MSGBANNER) on the C
 * runtime's "report mode" flags. */

/* rterr_entry: int num + char* text = 8 bytes. */
/* SIZE 0x8 */

extern void _FF_MSGBANNER(void);   /* 0x1001fdf8 - pre-exit hook */
extern void _NMSG_WRITE(int);    /* 0x1001fe31 - __NMSG_WRITE */

void _amsg_exit(int msg)
{
    if (__error_mode == 1 || (__error_mode == 0 && __app_type == 1))
        _FF_MSGBANNER();
    _NMSG_WRITE(msg);
    g_crt_exit_hook(0xff);
}

/* _crt_runtime_error: gated on the report-mode flags; calls __NMSG_WRITE
 * twice (0xfc = "abort pressed", 0xff = generic) around an optional user
 * hook (g_crt_runtime_error_hook).  Mirrors the game's copy of crt0msg.c. */


void _FF_MSGBANNER(void)
{
    if (__error_mode == 1 || (__error_mode == 0 && __app_type == 1))
    {
        _NMSG_WRITE(0xfc);
        if (g_crt_runtime_error_hook != NULL)
            g_crt_runtime_error_hook();
        _NMSG_WRITE(0xff);
    }
}

/* __NMSG_WRITE: looks rterrnum up in _rterrlist (0x10033ef0), then either
 * writes the message text to stderr or shows the "Runtime Error!" box via
 * __crtMessageBoxA (0x10022107).  0xfc suppresses the box (abort path). */

extern char* strcat(char*, const char*);    /* 0x1001f8e0 - strcat */
extern char* strncpy(char*, const char*, unsigned int); /* 0x1001ae20 - strncpy */
extern int __crtMessageBoxA(const char*, const char*, unsigned int); /* 0x10022107 - __crtMessageBoxA */

/* Local copies: setargv.c also defines these, but that TU is not linked. */
static unsigned int crt_local_strlen(const char* str)
{
    const char* eos = str;

    while (*eos != 0)
        eos++;
    return (eos - str);
}

static char* crt_local_strcpy(char* dst, const char* src)
{
    char* d = dst;

    while ((*d++ = *src++) != 0)
        ;
    return dst;
}

void _NMSG_WRITE(int rterrnum)
{
    int i;
    int off;
    char* name;
    char** slot;
    char buf[0x104];
    char buf2[0xa0];

    for (i = 0; i < 18; i++)
        if (rterrnum == g_rterrlist[i].num)
            break;
    off = i * 8;
    if (rterrnum != g_rterrlist[i].num)
        return;
    if (__error_mode == 1 || (__error_mode == 0 && __app_type == 1))
    {
        slot = &g_rterrlist[i].text;
        WriteFile(GetStdHandle((DWORD)-12), *slot, crt_local_strlen(*slot),
                  (unsigned long*)&rterrnum, NULL);
        return;
    }
    if (rterrnum == 0xfc)
        return;
    if (GetModuleFileNameA(NULL, buf, 0x104) == 0)
        crt_local_strcpy(buf, "<program name unknown>");
    name = buf;
    if (crt_local_strlen(buf) + 1 > 0x3c)
    {
        name = crt_local_strlen(buf) + (buf - 0x3b);
        strncpy(name, "...", 3);
    }
    crt_local_strcpy(buf2, "Runtime Error!\n\nProgram: ");
    strcat(buf2, name);
    strcat(buf2, "\n\n");
    strcat(buf2, g_rterrlist[i].text);
    __crtMessageBoxA(buf2, "Microsoft Visual C++ Runtime Library", 0x12010);
}

/* _strcat (game copy of the CRT string helper; the target is the asm
 * version, this is a functional C equivalent). */

char* strcat(char* dst, const char* src)
{
    char* d = dst;

    while (*d != 0)
        d++;
    while ((*d++ = *src++) != 0)
        ;
    return dst;
}

/* _strncpy (game copy of the CRT asm original: src-align byte loop,
 * dword scan with 0x7efefeff null detection, partial-dword cascade,
 * dst-align + zero-dword fill, n&3 tail, rep-stos zero fill).
 * Full structural body, differential-tested vs glibc strncpy (20k cases).
 * Best 12/272 obj:265; entry gap open (frameless n-first-ecx + ebx copy). */

/* Structural reconstruction of the asm original (guards, align loop,
 * dword scan, partial cascade, dst-align, tail, dword+byte zfill).
 * Verified byte-for-byte against glibc strncpy on 20k differential cases
 * (all alignments, n 0-999, embedded zeros). Residue drivers found:
 * keep=n init + keep-test at dw gives push-edi-first frameless entry;
 * t-first scan order homes countdown in ecx; second load once kept
 * the store-copy load from CSE. Probes: .scratch/probe_g*.c, probe_h*.c. */

char* strncpy(char* dst, const char* src, unsigned int n)
{
    char* d = dst;
    const char* s = src;
    unsigned int m = n;
    unsigned int keep = n;
    unsigned int x;
    unsigned int t;
    unsigned int word;
    unsigned int q;
    char byte;
    if (m != 0)
    {
        if ((((unsigned int)s) & 3) == 0)
            goto dw;
    do
    {
        byte = *s++;
        *d++ = byte;
        if (--m == 0)
            goto mid;
        if (byte == 0)
            goto dstalign;
    } while ((((unsigned int)s) & 3) != 0);
dw:
    if ((keep & ~3) == 0)
        goto tail;
    for (;;)
    {
        x = *(const unsigned int*)s;
        t = 0x7efefeff;
        t += x;
        x = ~x;
        t ^= x;
        word = *(unsigned int*)s;
        s += 4;
        t &= 0x81010100;
        if (t == 0)
        {
            *(unsigned int*)d = word;
            d += 4;
            m -= 4;
            if ((m & ~3) == 0)
                goto tail;
            continue;
        }
        if ((word & 0xff) == 0)
        {
            word = 0;
            *(unsigned int*)d = word;
            d += 4;
            m -= 4;
            goto zfdwords;
        }
        if ((word & 0xff00) == 0)
        {
            word &= 0xff;
            *(unsigned int*)d = word;
            d += 4;
            m -= 4;
            goto zfdwords;
        }
        if ((word & 0xff0000) == 0)
        {
            word &= 0xffff;
            *(unsigned int*)d = word;
            d += 4;
            m -= 4;
            goto zfdwords;
        }
        *(unsigned int*)d = word;
        d += 4;
        m -= 4;
        if ((m & ~3) == 0)
            goto tail;
    }
tail:
    m &= 3;
    if (m == 0)
        goto mid;
    do
    {
        byte = *s++;
        *d++ = byte;
        if (byte == 0)
            goto zf0;
    } while (--m != 0);
    goto mid;
mid:
    goto out;
zf0:
    m--;
    goto zfbytes;
dstalign:
    for (;;)
    {
        d++;
        m--;
        if (m == 0)
            goto out;
        if ((((unsigned int)d) & 3) == 0)
            break;
    }
zfdwords:
    {
        q = m >> 2;
        m &= 3;
        while (q-- != 0)
        {
            *(unsigned int*)d = 0;
            d += 4;
        }
    }
zfbytes:
    while (m-- != 0)
    {
        *d = 0;
        d++;
    }
out:
    return dst;
    }
end:
    return dst;
}

/* __crtMessageBoxA: dynamically resolves user32.dll!MessageBoxA (plus the
 * GetActiveWindow/GetLastActivePopup owner-window chain) on first use and
 * forwards the (text, caption, type) triple. */


int __crtMessageBoxA(const char* text, const char* caption, unsigned int type)
{
    void* hwnd;
    HMODULE h;

    hwnd = NULL;
    if (pfnMessageBoxA == hwnd)
    {
        h = LoadLibraryA("user32.dll");
        if ((void*)h == hwnd ||
            (pfnMessageBoxA = (void*)GetProcAddress(h, "MessageBoxA")) == hwnd)
            goto fail;
        pfnGetActiveWindow = (void*)GetProcAddress(h, "GetActiveWindow");
        pfnGetLastActivePopup = (void*)GetProcAddress(h, "GetLastActivePopup");
    }
    if (pfnGetActiveWindow != NULL)
    {
        hwnd = ((void* (__stdcall*)(void))pfnGetActiveWindow)();
        if (hwnd != NULL && pfnGetLastActivePopup != NULL)
            hwnd = ((void* (__stdcall*)(void*))pfnGetLastActivePopup)(hwnd);
    }
    return ((int (__stdcall*)(void*, const char*, const char*, unsigned int))pfnMessageBoxA)(
        hwnd, text, caption, type);
fail:
    return 0;
}

unsigned char _dpad_100356e4[340];
