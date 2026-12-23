#include <string.h>

extern char g_6a23b8[];
extern int ls_SaveVersion;
extern unsigned char gm_PlayerCount;
extern unsigned char g_773d75;
extern unsigned short g_774970;
extern char g_868060[];
extern char g_7f4c00[];
extern char g_7f4cd0[];
extern char g_7f4ce0[];
extern char g_7f4cac[];
extern char g_7f4cf4[];
extern char g_7f4e04[];
extern char g_7f4e06[];
extern char g_7f4cad[];
extern char g_7f4ca9[];
extern char g_773de8;
extern char* g_7746c4;
extern char* g_7746c8;
extern char* g_7746cc;
extern char g_7f3ac4[];
extern unsigned short g_7ea3c0[];
extern int g_7747b4;
extern char g_7e2480[];

char* m_alloc(int, char*);
void m_FreeTracked(void*);
unsigned int vfs_fwrite(void*, int, int, void*);
void gfx_UnpackPixelRgb(unsigned int, char*, char*, char*);
int gm_CalcPersonWealth(unsigned short);
int gm_AmountToUnits(int, unsigned char);

/* ADDRESS: GOLDTL 0x0051e490 */
/* ADDRESS: GOLDDETL 0x00507760 */
/* ADDRESS: GOLDDE 0x005194c0 */
int ls_WriteSaveHeader(void* f, int a1)
{
    char b0;
    char b1;
    char b2;
    char b3;
    int negOne;
    int amount;
    int count;
    char* buf;
    int version;
    char hdr[16] = "SCENARIO";
    char header[0xfc];
    char* base;
    char* q;
    char* p;
    char* s;
    int i;
    int j;
    int no_id;

    b1 = 0;
    b3 = 0;
    b0 = 0;
    b2 = 0;
    no_id = -1;
    negOne = no_id;
    i = 0;
    buf = m_alloc(0xe100, "ls:tmp");
    version = 0x1005a;
    ls_SaveVersion = 0x1005a;
    if (vfs_fwrite(&version, 4, 1, f) <= 0) {
        goto fail;
    }
    if (vfs_fwrite(&a1, 1, 1, f) <= 0) {
        goto fail;
    }

    base = g_868060 + g_773d75 * 0x2f4;
    p = header + 5;
    q = base;
    do {
        *p = *q;
        p++;
    } while (*q++ != 0);
    *(int*)(header + 0x28) = *(int*)(base + 0x40);
    *(int*)(header + 0x2c) = *(int*)(base + 0x44);
    header[0x30] = base[0x48];
    header[0x31] = gm_PlayerCount;

    if (vfs_fwrite(header + 5, 0x20, 1, f) <= 0) {
        goto fail;
    }
    if (vfs_fwrite(header + 0x28, 8, 1, f) <= 0) {
        goto fail;
    }
    if (vfs_fwrite(header + 0x30, 1, 1, f) <= 0) {
        goto fail;
    }
    if (vfs_fwrite(header + 0x31, 1, 1, f) <= 0) {
        goto fail;
    }
    if (vfs_fwrite(g_7f4c00, 0xe, 1, f) <= 0) {
        goto fail;
    }

    if (g_774970 != 0xffff) {
        if (vfs_fwrite(g_7f4cd0 + g_774970 * 0x21c, 0x10, 1, f) <= 0) {
            goto fail;
        }
        if (vfs_fwrite(g_7f4ce0 + g_774970 * 0x21c, 0x10, 1, f) <= 0) {
            goto fail;
        }
        if (vfs_fwrite(g_7f4cac + g_774970 * 0x21c, 1, 1, f) <= 0) {
            goto fail;
        }
        if (vfs_fwrite(g_7f4cf4 + g_774970 * 0x21c, 4, 1, f) <= 0) {
            goto fail;
        }
        if (vfs_fwrite(g_7f4e04 + g_774970 * 0x21c, 1, 1, f) <= 0) {
            goto fail;
        }
        if (vfs_fwrite(g_7f4e06 + g_774970 * 0x21c, 1, 1, f) <= 0) {
            goto fail;
        }
        if (vfs_fwrite(g_7f4cad + g_774970 * 0x21c, 1, 1, f) <= 0) {
            goto fail;
        }
        amount = gm_AmountToUnits(gm_CalcPersonWealth(g_774970), g_773d75);
        if (vfs_fwrite(&amount, 4, 1, f) <= 0) {
            goto fail;
        }
        if (vfs_fwrite(g_7f4ca9 + g_774970 * 0x21c, 1, 1, f) <= 0) {
fail:
            return 0;
        }
    } else {
        if (vfs_fwrite(hdr, 0x10, 1, f) <= 0) {
            return 0;
        }
        if (vfs_fwrite(&b1, 1, 1, f) <= 0) {
            return 0;
        }
        if (vfs_fwrite(&b3, 1, 1, f) <= 0) {
            return 0;
        }
        if (vfs_fwrite(&b0, 1, 1, f) <= 0) {
            return 0;
        }
        if (vfs_fwrite(&amount, 4, 1, f) <= 0) {
            return 0;
        }
        if (vfs_fwrite(&b2, 1, 1, f) <= 0) {
            return 0;
        }
    }

    if (vfs_fwrite(&g_773de8, 1, 1, f) <= 0) {
        return 0;
    }

    if (g_7746c4 != 0) {
        negOne = *(int*)(g_7746c4 + 1);
    } else if (g_7746c8 != 0) {
        negOne = *(int*)(g_7746c8 + 1);
    } else {
        negOne = no_id;
    }
    vfs_fwrite(&negOne, 4, 1, f);

    if (g_7746cc != 0) {
        negOne = *(int*)(g_7746cc + 2);
    } else {
        negOne = no_id;
    }
    vfs_fwrite(&negOne, 4, 1, f);

    q = g_7f3ac4;
    while ((int)q < (int)(g_7f3ac4 + 0x40)) {
        vfs_fwrite(q, 4, 1, f);
        q += 8;
    }

    count = 0x78;
    do {
        p = buf + i * 3 + 1;
        j = 0xa0;
        do {
            gfx_UnpackPixelRgb(g_7ea3c0[i], p - 1, p, p + 1);
            i++;
            p += 3;
            j--;
        } while (j != 0);
        count--;
    } while (count != 0);

    if (vfs_fwrite(buf, 0xe100, 1, f) <= 0) {
        return 0;
    }
    if (buf != 0) {
        m_FreeTracked(buf);
    }
    vfs_fwrite(&g_7747b4, 4, 1, f);
    vfs_fwrite(g_7e2480, 0x60, 1, f);
    return 1;
}
