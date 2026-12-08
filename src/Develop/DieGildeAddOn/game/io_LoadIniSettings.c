#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char *, const char *, int, const char *);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileStringA(const char *, const char *, const char *, char *, unsigned int, const char *);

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
#define INI_PATH      g_7e22c0
#define INI_ARR(off)  (0x7e1fa0 + (off))
#define INI_RES_TBL   0x6acf68
#define INI_SEC_GFX   g_6a471c
#define INI_SEC_SND   g_6a4710
#define INI_SEC_GAME g_6a81bc
#define INI_KEY_RES   g_6a4654
#define INI_DEF_STR   g_6a463c
#endif

#if defined(REBREW_GOLDDE)
#define g_776665 (*(unsigned char *)INI_CFG(0x05))
#define g_776664 (*(unsigned char *)INI_CFG(0x04))
#define g_776666 (*(unsigned char *)INI_CFG(0x06))
#define g_776667 (*(unsigned char *)INI_CFG(0x07))
#define g_776668 (*(unsigned char *)INI_CFG(0x08))
#define g_776669 (*(unsigned char *)INI_CFG(0x09))
#define g_77666a (*(unsigned char *)INI_CFG(0x0a))
#define g_77666b (*(unsigned char *)INI_CFG(0x0b))
#define g_77666c (*(unsigned char *)INI_CFG(0x0c))
#define g_776670 (*(float *)INI_CFG(0x10))
#define g_776674 (*(float *)INI_CFG(0x14))
#define g_776678 (*(float *)INI_CFG(0x18))
#define g_77667c (*(float *)INI_CFG(0x1c))
#define g_776680 (*(float *)INI_CFG(0x20))
#define g_776684 (*(float *)INI_CFG(0x24))
#define g_776688 (*(float *)INI_CFG(0x28))
#define g_77668c (*(float *)INI_CFG(0x2c))
#define g_776690 (*(float *)INI_CFG(0x30))
#define g_776694 (*(float *)INI_CFG(0x34))
#define g_776698 (*(float *)INI_CFG(0x38))
#define g_77669c (*(float *)INI_CFG(0x3c))
#define g_776660 (*(unsigned char *)INI_CFG(0x00))
#define g_7766a0 (*(unsigned char *)INI_CFG(0x40))
#define g_7766a1 (*(unsigned char *)INI_CFG(0x41))
#define g_7766a2 (*(unsigned char *)INI_CFG(0x42))
#define g_7766a3 (*(unsigned char *)INI_CFG(0x43))
#define g_7766a4 (*(unsigned char *)INI_CFG(0x44))
#define g_7766a8 (*(unsigned int *)INI_CFG(0x48))
#define g_7766b0 (*(unsigned int *)INI_CFG(0x50))
#define g_7766ac (*(unsigned char *)INI_CFG(0x4c))
#define g_7766b4 (*(unsigned int *)INI_CFG(0x54))
#define g_7766b8 (*(unsigned char *)INI_CFG(0x58))
#define g_7766b9 (*(unsigned char *)INI_CFG(0x59))
#define g_7766ba (*(unsigned char *)INI_CFG(0x5a))
#define g_7766bb (*(unsigned char *)INI_CFG(0x5b))
#define g_7766fc (*(unsigned int *)INI_CFG(0x9c))
#define g_776700 (*(unsigned int *)INI_CFG(0xa0))
#define g_776704 (*(unsigned int *)INI_CFG(0xa4))
#define g_776708 (*(unsigned char *)INI_CFG(0xa8))
#define g_776709 (*(unsigned char *)INI_CFG(0xa9))
#define g_77670a (*(unsigned char *)INI_CFG(0xaa))
#define g_77670b (*(unsigned char *)INI_CFG(0xab))
#define g_77670c (*(unsigned char *)INI_CFG(0xac))
#define g_7e1fa0 (*(unsigned int *)INI_ARR(0x00))
#define g_7e1fa4 (*(unsigned int *)INI_ARR(0x04))
#define g_7e1fa8 (*(unsigned int *)INI_ARR(0x08))
#define g_7e1fac (*(unsigned int *)INI_ARR(0x0c))
#define g_7e1fb0 (*(unsigned int *)INI_ARR(0x10))
#define g_7e1fb4 (*(unsigned int *)INI_ARR(0x14))
#define g_7e1fb8 (*(unsigned int *)INI_ARR(0x18))
#define g_6ad298 INI_KEY(0x26c)
#define g_6ad290 INI_KEY(0x264)
#define g_6ad280 INI_KEY(0x254)
#define g_6ad270 INI_KEY(0x244)
#define g_6ad25c INI_KEY(0x230)
#define g_6ad244 INI_KEY(0x218)
#define g_6ad238 INI_KEY(0x20c)
#define g_6ad224 INI_KEY(0x1f8)
#define g_6ad218 INI_KEY(0x1ec)
#define g_6ad208 INI_KEY(0x1dc)
#define g_6ad1f8 INI_KEY(0x1cc)
#define g_6ad1e8 INI_KEY(0x1bc)
#define g_6ad1d8 INI_KEY(0x1ac)
#define g_6ad1cc INI_KEY(0x1a0)
#define g_6ad1c0 INI_KEY(0x194)
#define g_6ad1b4 INI_KEY(0x188)
#define g_6ad1a8 INI_KEY(0x17c)
#define g_6ad1a0 INI_KEY(0x174)
#define g_6ad198 INI_KEY(0x16c)
#define g_6ad190 INI_KEY(0x164)
#define g_6ad188 INI_KEY(0x15c)
#define g_6ad254 INI_KEY(0x228)
#define g_6ad17c INI_KEY(0x150)
#define g_6ad174 INI_KEY(0x148)
#define g_6ad16c INI_KEY(0x140)
#define g_6ad160 INI_KEY(0x134)
#define g_6ad154 INI_KEY(0x128)
#define g_6ad14c INI_KEY(0x120)
#define g_6ad140 INI_KEY(0x114)
#define g_6ad120 INI_KEY(0x0f4)
#define g_6ad130 INI_KEY(0x104)
#define g_6ad110 INI_KEY(0x0e4)
#define g_6ad100 INI_KEY(0x0d4)
#define g_6ad0c8 INI_KEY(0x09c)
#define g_6ad0b8 INI_KEY(0x08c)
#define g_6ad0f8 INI_KEY(0x0cc)
#define g_6ad0ec INI_KEY(0x0c0)
#define g_6ad0e4 INI_KEY(0x0b8)
#define g_6ad0d8 INI_KEY(0x0ac)
#define g_6ad0ac INI_KEY(0x080)
#define g_6ad0a0 INI_KEY(0x074)
#define g_6ad094 INI_KEY(0x068)
#define g_6ad08c INI_KEY(0x060)
#define g_6ad080 INI_KEY(0x054)
#define g_6ad074 INI_KEY(0x048)
#define g_6ad068 INI_KEY(0x03c)
#define g_6ad05c INI_KEY(0x030)
#define g_6ad050 INI_KEY(0x024)
#define g_6ad044 INI_KEY(0x018)
#define g_6ad038 INI_KEY(0x00c)
#define g_6ad02c INI_KEY(0x000)
#define g_7766bc ((char *)INI_CFG(0x5c))
#define g_6acf68 ((unsigned int *)INI_RES_TBL)
#define g_6acf80 (*(unsigned int *)(INI_RES_TBL + 0x18))
#define g_6acf84 (*(unsigned int *)(INI_RES_TBL + 0x1c))
#else
extern char g_6a81bc[5];
extern char g_6a463c[9];
extern char g_6a4654[8];
extern char g_6a4710[6];
extern char g_6a471c[4];
extern char g_7e22c0[260];
extern unsigned char g_776665;
extern unsigned char g_776664;
extern unsigned char g_776666;
extern unsigned char g_776667;
extern unsigned char g_776668;
extern unsigned char g_776669;
extern unsigned char g_77666a;
extern unsigned char g_77666b;
extern unsigned char g_77666c;
extern float g_776670;
extern float g_776674;
extern float g_776678;
extern float g_77667c;
extern float g_776680;
extern float g_776684;
extern float g_776688;
extern float g_77668c;
extern float g_776690;
extern float g_776694;
extern float g_776698;
extern float g_77669c;
extern unsigned char g_776660;
extern unsigned char g_7766a0;
extern unsigned char g_7766a1;
extern unsigned char g_7766a2;
extern unsigned char g_7766a3;
extern unsigned char g_7766a4;
extern unsigned int g_7766a8;
extern unsigned int g_7766b0;
extern unsigned char g_7766ac;
extern unsigned int g_7766b4;
extern unsigned char g_7766b8;
extern unsigned char g_7766b9;
extern unsigned char g_7766ba;
extern unsigned char g_7766bb;
extern unsigned int g_7766fc;
extern unsigned int g_776700;
extern unsigned int g_776704;
extern unsigned char g_776708;
extern unsigned char g_776709;
extern unsigned char g_77670a;
extern unsigned char g_77670b;
extern unsigned char g_77670c;
extern unsigned int g_7e1fa0;
extern unsigned int g_7e1fa4;
extern unsigned int g_7e1fa8;
extern unsigned int g_7e1fac;
extern unsigned int g_7e1fb0;
extern unsigned int g_7e1fb4;
extern unsigned int g_7e1fb8;
extern char g_6ad298[];
extern char g_6ad290[];
extern char g_6ad280[];
extern char g_6ad270[];
extern char g_6ad25c[];
extern char g_6ad244[];
extern char g_6ad238[];
extern char g_6ad224[];
extern char g_6ad218[];
extern char g_6ad208[];
extern char g_6ad1f8[];
extern char g_6ad1e8[];
extern char g_6ad1d8[];
extern char g_6ad1cc[];
extern char g_6ad1c0[];
extern char g_6ad1b4[];
extern char g_6ad1a8[];
extern char g_6ad1a0[];
extern char g_6ad198[];
extern char g_6ad190[];
extern char g_6ad188[];
extern char g_6ad254[];
extern char g_6ad17c[];
extern char g_6ad174[];
extern char g_6ad16c[];
extern char g_6ad160[];
extern char g_6ad154[];
extern char g_6ad14c[];
extern char g_6ad140[];
extern char g_6ad120[];
extern char g_6ad130[];
extern char g_6ad110[];
extern char g_6ad100[];
extern char g_6ad0c8[];
extern char g_6ad0b8[];
extern char g_6ad0f8[];
extern char g_6ad0ec[];
extern char g_6ad0e4[];
extern char g_6ad0d8[];
extern char g_6ad0ac[];
extern char g_6ad0a0[];
extern char g_6ad094[];
extern char g_6ad08c[];
extern char g_6ad080[];
extern char g_6ad074[];
extern char g_6ad068[];
extern char g_6ad05c[];
extern char g_6ad050[];
extern char g_6ad044[];
extern char g_6ad038[];
extern char g_6ad02c[];
extern char g_7766bc[64];
extern unsigned int g_6acf68[6];
extern unsigned int g_6acf80;
extern unsigned int g_6acf84;
#endif

/* ADDRESS: GOLDDE 0x005c3200 */
/* ADDRESS: GOLDTL 0x005e1ca0 */
/* ADDRESS: GOLD 0x005d5790 */
void io_LoadIniSettings(void)
{
    unsigned char resIndex;
    unsigned int off;
    unsigned int percentage;
    g_776665 = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad298,0,INI_PATH);
    g_776664 = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad290,0,INI_PATH);
    g_776666 = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad280,0,INI_PATH);
    g_776667 = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad270,0,INI_PATH);
    g_776668 = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad25c,0,INI_PATH);
    g_776669 = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad244,0,INI_PATH);
    g_77666a = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad238,0,INI_PATH);
    g_77666b = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad224,1,INI_PATH);
    g_77666c = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad218,0,INI_PATH);
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad208,0,INI_PATH);
    g_776674 = GetPrivateProfileIntA(INI_SEC_GFX,(g_776670 = percentage * 0.01f, g_6ad1f8),0,INI_PATH) * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad1e8,0,INI_PATH);
    g_776678 = (float)percentage * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad1d8,0x32,INI_PATH);
    g_77667c = (float)percentage * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad1cc,100,INI_PATH);
    g_776680 = (float)percentage * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad1c0,100,INI_PATH);
    g_776684 = (float)percentage * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad1b4,100,INI_PATH);
    g_776688 = (float)percentage * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad1a8,100,INI_PATH);
    g_77668c = (float)percentage * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad1a0,100,INI_PATH);
    g_776690 = (float)percentage * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad198,100,INI_PATH);
    g_776698 = GetPrivateProfileIntA(INI_SEC_GFX,(g_776694 = percentage * 0.01f, g_6ad190),100,INI_PATH) * 0.01f;
    percentage = GetPrivateProfileIntA(INI_SEC_GFX,g_6ad188,100,INI_PATH);
    g_776660 = GetPrivateProfileIntA(INI_SEC_GFX,(g_77669c = percentage * 0.01f, g_6ad254),0,INI_PATH);
    resIndex = GetPrivateProfileIntA(INI_SEC_GFX,INI_KEY_RES,0,INI_PATH);
    main_ResolutionIndex = resIndex;
    off = (*(unsigned int *)&main_ResolutionIndex & 255) * 8;
    g_6acf80 = *(unsigned int *)((char *)g_6acf68 + off);
    g_6acf84 = *(unsigned int *)(((char *)g_6acf68 + 4) + off);
    g_7766a0 = GetPrivateProfileIntA(INI_SEC_SND,g_6ad17c,0,INI_PATH);
    g_7766a1 = GetPrivateProfileIntA(INI_SEC_SND,g_6ad174,0,INI_PATH);
    g_7766a2 = GetPrivateProfileIntA(INI_SEC_SND,g_6ad16c,0,INI_PATH);
    g_7766a3 = GetPrivateProfileIntA(INI_SEC_SND,g_6ad160,0,INI_PATH);
    g_7766a4 = GetPrivateProfileIntA(INI_SEC_SND,g_6ad154,0,INI_PATH);
    g_7766a8 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad14c,0,INI_PATH);
    g_7766b0 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad140,0,INI_PATH);
    g_7766ac = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad120,0,INI_PATH);
    g_7766b4 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad130,0,INI_PATH);
    g_7766b8 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad110,0,INI_PATH);
    g_7766b9 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad100,1,INI_PATH);
    g_7766ba = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad0c8,1,INI_PATH);
    g_7766bb = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad0b8,1,INI_PATH);
    g_7766b8 = 0;
    GetPrivateProfileStringA(INI_SEC_GAME,g_6ad0f8,INI_DEF_STR,g_7766bc,0x40,INI_PATH);
    g_7766fc = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad0ec,0,INI_PATH);
    g_776700 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad0e4,1,INI_PATH);
    g_776704 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad0d8,1,INI_PATH);
    g_776708 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad0ac,1,INI_PATH);
    g_776709 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad0a0,1,INI_PATH);
    g_77670a = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad094,1,INI_PATH);
    g_77670b = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad08c,1,INI_PATH);
    g_77670c = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad080,1,INI_PATH);
    g_7e1fa0 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad074,2,INI_PATH);
    g_7e1fa4 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad068,2,INI_PATH);
    g_7e1fa8 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad05c,2,INI_PATH);
    g_7e1fac = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad050,2,INI_PATH);
    g_7e1fb0 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad044,2,INI_PATH);
    g_7e1fb4 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad038,2,INI_PATH);
    g_7e1fb8 = GetPrivateProfileIntA(INI_SEC_GAME,g_6ad02c,2,INI_PATH);
}
