extern unsigned char main_ResolutionIndex;
extern char str_cur_res[];
#include <stdlib.h>

__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char *, const char *, const char *, const char *);

/* German twin GOLDDE 0x5c2830: its key strings sit 0x764 lower, its section
 * name 4 higher and its INI path and value slots 0xda0 lower than the GoldTL offsets (D18). */
#if defined(REBREW_GOLDDE)
#define INI_KEY_ADJ (-0x764)
#define INI_SECTION_ADJ 4
#define INI_ARR_ADJ (-0xda0)
#define INI_GFX_ADJ 0
#define INI_FLD_ADJ 0
#elif defined(REBREW_GOLD)
#define INI_KEY_ADJ (-0x77c)
#define INI_SECTION_ADJ (-0x1c)
#define INI_ARR_ADJ (-0x1a88)
#define INI_GFX_ADJ (-0x1c)
#define INI_FLD_ADJ (-0xce8)
#else
#define INI_KEY_ADJ 0
#define INI_SECTION_ADJ 0
#define INI_ARR_ADJ 0
#define INI_GFX_ADJ 0
#define INI_FLD_ADJ 0
#endif
#define INI_KEY(off) ((char *)((int) &str_cur_res + (off) + INI_KEY_ADJ))
#define INI_SECTION ((char *)((int) &str_cur_res + 0x3b68 + INI_SECTION_ADJ))
#define INI_ARR(off) ((char *)((int) &main_ResolutionIndex + (off) + INI_ARR_ADJ))

/* ADDRESS: GOLDTL 0x005e12d0 */
/* ADDRESS: GOLDDE 0x005c2830 */
/* ADDRESS: GOLD 0x005d4dc0 */
void io_SaveIniSettings(void)
{
    char v1[32];
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1319),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8c44),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1318) & 0xff),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8c3c),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131a),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8c2c),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131b),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8c1c),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131c) & 0xff),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8c08),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1314) & 0xff),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8c00),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131d),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8bf0),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131e),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8be4),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8bd0),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1320) & 0xff),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8bc4),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)&main_ResolutionIndex & 0xff),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),(char *)&str_cur_res,v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1324) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8bb4),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1328) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8ba4),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x132c) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b94),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1330) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b84),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1334) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b78),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1338) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b6c),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x133c) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b60),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1340) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b54),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1344) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b4c),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1348) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b44),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x134c) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b3c),v1,INI_ARR(0x6cf74));
    _itoa((int)(*(float *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1350) * 1e+02f),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xc8),INI_KEY(0x8b34),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1354) & 0xff),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xbc),INI_KEY(0x8b28),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1355),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xbc),INI_KEY(0x8b20),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1356),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xbc),INI_KEY(0x8b18),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1357),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xbc),INI_KEY(0x8b0c),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1358) & 0xff),v1,10);
    WritePrivateProfileStringA((char *)((int) &str_cur_res + INI_GFX_ADJ + 0xbc),INI_KEY(0x8b00),v1,INI_ARR(0x6cf74));
    _itoa(*(int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x135c),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8af8),v1,INI_ARR(0x6cf74));
    _itoa(*(int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1364),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8aec),v1,INI_ARR(0x6cf74));
    _itoa(*(int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1368),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8adc),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1360) & 0xff),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8acc),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136c) & 0xff),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8abc),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136d),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8aac),v1,INI_ARR(0x6cf74));
    WritePrivateProfileStringA(
        INI_SECTION, INI_KEY(0x8aa4),
        (char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1370), INI_ARR(0x6cf74));
    _itoa(*(int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13b0),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a98),v1,INI_ARR(0x6cf74));
    _itoa(*(int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13b4),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a90),v1,INI_ARR(0x6cf74));
    _itoa(*(int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13b8),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a84),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136e),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a74),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136f),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a64),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13bc) & 0xff),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a58),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13bd),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a4c),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13be),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a40),v1,INI_ARR(0x6cf74));
    _itoa(*(unsigned char *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13bf),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a38),v1,INI_ARR(0x6cf74));
    _itoa((*(unsigned int *)((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13c0) & 0xff),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a2c),v1,INI_ARR(0x6cf74));
    _itoa(*(int *) INI_ARR(0x6cc54),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a20),v1,INI_ARR(0x6cf74));
    _itoa(*(int *) INI_ARR(0x6cc58),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a14),v1,INI_ARR(0x6cf74));
    _itoa(*(int *) INI_ARR(0x6cc5c),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x8a08),v1,INI_ARR(0x6cf74));
    _itoa(*(int *) INI_ARR(0x6cc60),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x89fc),v1,INI_ARR(0x6cf74));
    _itoa(*(int *) INI_ARR(0x6cc64),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x89f0),v1,INI_ARR(0x6cf74));
    _itoa(*(int *) INI_ARR(0x6cc68),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x89e4),v1,INI_ARR(0x6cf74));
    _itoa(*(int *) INI_ARR(0x6cc6c),v1,10);
    WritePrivateProfileStringA(INI_SECTION,INI_KEY(0x89d8),v1,INI_ARR(0x6cf74));
}
