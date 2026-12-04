__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char *, const char *, int, const char *);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileStringA(const char *, const char *, const char *, char *, unsigned int, const char *);

extern unsigned char main_ResolutionIndex;
extern char io_GameIniPath[260];
extern char str_Augsburg[9];
extern char str_Game[5];
extern char str_Gfx[4];
extern char str_Sound[6];
extern char str_cur_res[8];
#if defined(REBREW_GOLDDE)
#define INI_CFG(off)  (0x71f780 + (off))
#define INI_KEY(off)  ((char *)(0x656b34 + (off)))
#define INI_PATH io_GameIniPath
#define INI_ARR(off)  (0x78a320 + (off))
#define INI_RES_TBL   0x656a70
#define INI_SEC_GFX str_Gfx
#define INI_SEC_SND str_Sound
#define INI_SEC_GAME str_Game
#define INI_KEY_RES str_cur_res
#define INI_DEF_STR str_Augsburg
#else
#define INI_CFG(off)  (0x776660 + (off))
#define INI_KEY(off)  ((char *)(0x6ad02c + (off)))
#define INI_PATH      ((char *)0x7e22c0)
#define INI_ARR(off)  (0x7e1fa0 + (off))
#define INI_RES_TBL   0x6acf68
#define INI_SEC_GFX   ((char *)0x6a471c)
#define INI_SEC_SND   ((char *)0x6a4710)
#define INI_SEC_GAME  ((char *)0x6a81bc)
#define INI_KEY_RES   ((char *)0x6a4654)
#define INI_DEF_STR   ((char *)0x6a463c)
#endif

/* ADDRESS: GOLDTL 0x005e1ca0 */
/* ADDRESS: GOLDDE 0x005c3200 */
void __cdecl io_LoadIniSettings(void)
{
    unsigned char resIndex;
    unsigned int off;
    *(unsigned char *)INI_CFG(0x05) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x26c),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x04) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x264),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x06) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x254),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x07) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x244),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x08) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x230),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x09) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x218),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x0a) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x20c),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x0b) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x1f8),1,INI_PATH);
    *(unsigned char *)INI_CFG(0x0c) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x1ec),0,INI_PATH);
    *(float *)INI_CFG(0x10) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x1dc),0,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x14) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x1cc),0,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x18) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x1bc),0,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x1c) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x1ac),0x32,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x20) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x1a0),100,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x24) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x194),100,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x28) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x188),100,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x2c) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x17c),100,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x30) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x174),100,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x34) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x16c),100,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x38) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x164),100,INI_PATH) * 0.01f);
    *(float *)INI_CFG(0x3c) = (GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x15c),100,INI_PATH) * 0.01f);
    *(unsigned char *)INI_CFG(0x00) = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY(0x228),0,INI_PATH);
    resIndex = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY_RES,0,INI_PATH);
    main_ResolutionIndex = resIndex;
    off = (*(unsigned int *)&main_ResolutionIndex & 255) * 8;
    *(unsigned int *)(INI_RES_TBL + 0x18) = *(unsigned int *)((char *)INI_RES_TBL + off);
    *(unsigned int *)(INI_RES_TBL + 0x1c) = *(unsigned int *)((char *)(INI_RES_TBL + 4) + off);
    *(unsigned char *)INI_CFG(0x40) = GetPrivateProfileIntA(INI_SEC_SND,INI_KEY(0x150),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x41) = GetPrivateProfileIntA(INI_SEC_SND,INI_KEY(0x148),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x42) = GetPrivateProfileIntA(INI_SEC_SND,INI_KEY(0x140),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x43) = GetPrivateProfileIntA(INI_SEC_SND,INI_KEY(0x134),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x44) = GetPrivateProfileIntA(INI_SEC_SND,INI_KEY(0x128),0,INI_PATH);
    *(unsigned int *)INI_CFG(0x48) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x120),0,INI_PATH);
    *(unsigned int *)INI_CFG(0x50) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x114),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x4c) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x0f4),0,INI_PATH);
    *(unsigned int *)INI_CFG(0x54) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x104),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x58) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x0e4),0,INI_PATH);
    *(unsigned char *)INI_CFG(0x59) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x0d4),1,INI_PATH);
    *(unsigned char *)INI_CFG(0x5a) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x09c),1,INI_PATH);
    *(unsigned char *)INI_CFG(0x5b) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x08c),1,INI_PATH);
    *(unsigned char *)INI_CFG(0x58) = 0;
    GetPrivateProfileStringA(INI_SEC_GAME,INI_KEY(0x0cc),INI_DEF_STR,(char *)INI_CFG(0x5c),0x40,INI_PATH);
    *(unsigned int *)INI_CFG(0x9c) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x0c0),0,INI_PATH);
    *(unsigned int *)INI_CFG(0xa0) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x0b8),1,INI_PATH);
    *(unsigned int *)INI_CFG(0xa4) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x0ac),1,INI_PATH);
    *(unsigned char *)INI_CFG(0xa8) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x080),1,INI_PATH);
    *(unsigned char *)INI_CFG(0xa9) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x074),1,INI_PATH);
    *(unsigned char *)INI_CFG(0xaa) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x068),1,INI_PATH);
    *(unsigned char *)INI_CFG(0xab) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x060),1,INI_PATH);
    *(unsigned char *)INI_CFG(0xac) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x054),1,INI_PATH);
    *(unsigned int *)INI_ARR(0x00) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x048),2,INI_PATH);
    *(unsigned int *)INI_ARR(0x04) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x03c),2,INI_PATH);
    *(unsigned int *)INI_ARR(0x08) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x030),2,INI_PATH);
    *(unsigned int *)INI_ARR(0x0c) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x024),2,INI_PATH);
    *(unsigned int *)INI_ARR(0x10) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x018),2,INI_PATH);
    *(unsigned int *)INI_ARR(0x14) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x00c),2,INI_PATH);
    *(unsigned int *)INI_ARR(0x18) = GetPrivateProfileIntA(INI_SEC_GAME,INI_KEY(0x000),2,INI_PATH);
}
