#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileStringA(
	const char*,
	const char*,
	const char*,
	char*,
	unsigned int,
	const char*
);

extern char str_Augsburg[9];
extern char str_Game[5];
extern char str_Gfx[4];
extern char str_Sound[6];
extern char str_cur_res[8];
#if defined(REBREW_GOLDDE)
#define INI_CFG(off) (0x71f780 + (off))
#define INI_KEY(off) ((char*) (0x656b34 + (off)))
#define INI_PATH io_GameIniPath
#define INI_ARR(off) (0x78a320 + (off))
#define INI_SEC_GFX str_Gfx
#define INI_SEC_SND str_Sound
#define INI_SEC_GAME str_Game
#define INI_KEY_RES str_cur_res
#define INI_DEF_STR str_Augsburg
#else
#define INI_CFG(off) (0x776660 + (off))
#define INI_KEY(off) ((char*) (0x6ad02c + (off)))
#define INI_PATH g_7e22c0
#define INI_ARR(off) (0x7e1fa0 + (off))
#define INI_SEC_GFX g_6a471c
#define INI_SEC_SND g_6a4710
#define INI_SEC_GAME g_6a81bc
#define INI_KEY_RES g_6a4654
#define INI_DEF_STR g_6a463c
#endif

#if defined(REBREW_GOLDDE)
#define d3_OptTextureScale (*(unsigned char*) INI_CFG(0x05))
#define g_776664 (*(unsigned char*) INI_CFG(0x04))
#define d3_OptLodHandling (*(unsigned char*) INI_CFG(0x06))
#define d3_OptShadowDetail (*(unsigned char*) INI_CFG(0x07))
#define g_776668 (*(unsigned char*) INI_CFG(0x08))
#define g_776669 (*(unsigned char*) INI_CFG(0x09))
#define g_77666a (*(unsigned char*) INI_CFG(0x0a))
#define g_77666b (*(unsigned char*) INI_CFG(0x0b))
#define g_77666c (*(unsigned char*) INI_CFG(0x0c))
#define g_776670 (*(float*) INI_CFG(0x10))
#define g_776674 (*(float*) INI_CFG(0x14))
#define g_776678 (*(float*) INI_CFG(0x18))
#define g_77667c (*(float*) INI_CFG(0x1c))
#define g_776680 (*(float*) INI_CFG(0x20))
#define g_776684 (*(float*) INI_CFG(0x24))
#define g_776688 (*(float*) INI_CFG(0x28))
#define g_77668c (*(float*) INI_CFG(0x2c))
#define g_776690 (*(float*) INI_CFG(0x30))
#define g_776694 (*(float*) INI_CFG(0x34))
#define g_776698 (*(float*) INI_CFG(0x38))
#define g_77669c (*(float*) INI_CFG(0x3c))
#define g_776660 (*(unsigned char*) INI_CFG(0x00))
#define g_7766a0 (*(unsigned char*) INI_CFG(0x40))
#define g_7766a1 (*(unsigned char*) INI_CFG(0x41))
#define g_7766a2 (*(unsigned char*) INI_CFG(0x42))
#define g_7766a3 (*(unsigned char*) INI_CFG(0x43))
#define g_7766a4 (*(unsigned char*) INI_CFG(0x44))
#define g_7766a8 (*(unsigned int*) INI_CFG(0x48))
#define g_7766b0 (*(unsigned int*) INI_CFG(0x50))
#define g_7766ac (*(unsigned char*) INI_CFG(0x4c))
#define g_7766b4 (*(unsigned int*) INI_CFG(0x54))
#define g_7766b9 (*(unsigned char*) INI_CFG(0x59))
#define g_7766ba (*(unsigned char*) INI_CFG(0x5a))
#define g_7766fc (*(unsigned int*) INI_CFG(0x9c))
#define g_776700 (*(unsigned int*) INI_CFG(0xa0))
#define g_776704 (*(unsigned int*) INI_CFG(0xa4))
#define g_776708 (*(unsigned char*) INI_CFG(0xa8))
#define g_776709 (*(unsigned char*) INI_CFG(0xa9))
#define g_77670a (*(unsigned char*) INI_CFG(0xaa))
#define g_77670b (*(unsigned char*) INI_CFG(0xab))
#define g_77670c (*(unsigned char*) INI_CFG(0xac))
#define g_7e1fa0 (*(unsigned int*) INI_ARR(0x00))
#define g_7e1fa4 (*(unsigned int*) INI_ARR(0x04))
#define g_7e1fa8 (*(unsigned int*) INI_ARR(0x08))
#define g_7e1fac (*(unsigned int*) INI_ARR(0x0c))
#define g_7e1fb0 (*(unsigned int*) INI_ARR(0x10))
#define g_7e1fb4 (*(unsigned int*) INI_ARR(0x14))
#define g_7e1fb8 (*(unsigned int*) INI_ARR(0x18))
#define str_ini_texture_scale INI_KEY(0x26c)
#define str_ini_details INI_KEY(0x264)
#define str_ini_lod_handling INI_KEY(0x254)
#define str_ini_shadow_detail INI_KEY(0x244)
#define str_ini_floor_mipmapping INI_KEY(0x230)
#define str_ini_camera_limits INI_KEY(0x218)
#define str_ini_floor_lod INI_KEY(0x20c)
#define str_ini_character_detail INI_KEY(0x1f8)
#define str_ini_fog_plane INI_KEY(0x1ec)
#define str_ini_brightness_r INI_KEY(0x1dc)
#define str_ini_brightness_g INI_KEY(0x1cc)
#define str_ini_brightness_b INI_KEY(0x1bc)
#define str_ini_brightness_a INI_KEY(0x1ac)
#define str_ini_contrast_r INI_KEY(0x1a0)
#define str_ini_contrast_g INI_KEY(0x194)
#define str_ini_contrast_b INI_KEY(0x188)
#define str_ini_contrast_a INI_KEY(0x17c)
#define str_ini_gamma_r INI_KEY(0x174)
#define str_ini_gamma_g INI_KEY(0x16c)
#define str_ini_gamma_b INI_KEY(0x164)
#define str_ini_gamma_a INI_KEY(0x15c)
#define str_ini_gfx_set INI_KEY(0x228)
#define str_ini_master_vol INI_KEY(0x150)
#define str_ini_sfx_vol INI_KEY(0x148)
#define str_ini_msx_vol INI_KEY(0x140)
#define str_ini_speech_vol INI_KEY(0x134)
#define str_ini_msx_freq INI_KEY(0x128)
#define str_ini_speed INI_KEY(0x120)
#define str_ini_mouse_speed INI_KEY(0x114)
#define str_ini_camera_speed INI_KEY(0x0f4)
#define str_ini_scroll_speed INI_KEY(0x104)
#define str_ini_invert_mouse INI_KEY(0x0e4)
#define str_ini_nachtwaechter INI_KEY(0x0d4)
#define str_ini_show_cursor_txt INI_KEY(0x09c)
#define str_ini_show_geb_info INI_KEY(0x08c)
#define str_ini_stadt INI_KEY(0x0cc)
#define str_ini_historie INI_KEY(0x0c0)
#define str_ini_mission INI_KEY(0x0b8)
#define str_ini_net_mission INI_KEY(0x0ac)
#define str_ini_panel_mode INI_KEY(0x080)
#define str_ini_help_events INI_KEY(0x074)
#define str_ini_difficulty INI_KEY(0x068)
#define str_ini_hints INI_KEY(0x060)
#define str_ini_panel_help INI_KEY(0x054)
#define str_ini_opponent_a INI_KEY(0x048)
#define str_ini_opponent_b INI_KEY(0x03c)
#define str_ini_opponent_c INI_KEY(0x030)
#define str_ini_opponent_d INI_KEY(0x024)
#define str_ini_opponent_e INI_KEY(0x018)
#define str_ini_opponent_f INI_KEY(0x00c)
#define str_ini_opponent_g INI_KEY(0x000)
#define g_7766bc ((char*) INI_CFG(0x5c))
#else
extern char g_6a81bc[5];
extern char g_6a463c[9];
extern char g_6a4654[8];
extern char g_6a4710[6];
extern char g_6a471c[4];
extern char g_7e22c0[260];
extern unsigned char d3_OptTextureScale;
extern unsigned char g_776664;
extern unsigned char d3_OptLodHandling;
extern unsigned char d3_OptShadowDetail;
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
extern unsigned char g_7766b9;
extern unsigned char g_7766ba;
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
extern char str_ini_texture_scale[];
extern char str_ini_details[];
extern char str_ini_lod_handling[];
extern char str_ini_shadow_detail[];
extern char str_ini_floor_mipmapping[];
extern char str_ini_camera_limits[];
extern char str_ini_floor_lod[];
extern char str_ini_character_detail[];
extern char str_ini_fog_plane[];
extern char str_ini_brightness_r[];
extern char str_ini_brightness_g[];
extern char str_ini_brightness_b[];
extern char str_ini_brightness_a[];
extern char str_ini_contrast_r[];
extern char str_ini_contrast_g[];
extern char str_ini_contrast_b[];
extern char str_ini_contrast_a[];
extern char str_ini_gamma_r[];
extern char str_ini_gamma_g[];
extern char str_ini_gamma_b[];
extern char str_ini_gamma_a[];
extern char str_ini_gfx_set[];
extern char str_ini_master_vol[];
extern char str_ini_sfx_vol[];
extern char str_ini_msx_vol[];
extern char str_ini_speech_vol[];
extern char str_ini_msx_freq[];
extern char str_ini_speed[];
extern char str_ini_mouse_speed[];
extern char str_ini_camera_speed[];
extern char str_ini_scroll_speed[];
extern char str_ini_invert_mouse[];
extern char str_ini_nachtwaechter[];
extern char str_ini_show_cursor_txt[];
extern char str_ini_show_geb_info[];
extern char str_ini_stadt[];
extern char str_ini_historie[];
extern char str_ini_mission[];
extern char str_ini_net_mission[];
extern char str_ini_panel_mode[];
extern char str_ini_help_events[];
extern char str_ini_difficulty[];
extern char str_ini_hints[];
extern char str_ini_panel_help[];
extern char str_ini_opponent_a[];
extern char str_ini_opponent_b[];
extern char str_ini_opponent_c[];
extern char str_ini_opponent_d[];
extern char str_ini_opponent_e[];
extern char str_ini_opponent_f[];
extern char str_ini_opponent_g[];
extern char g_7766bc[64];
#endif
/* Named in every edition: GOLDDE raw-address stores here kept loads and pushes in English order. */
extern unsigned char g_7766b8;
extern unsigned char g_7766bb;
extern unsigned int g_6acf68[6];
extern unsigned int g_6acf80;
extern unsigned int g_6acf84;

/* ADDRESS: GOLDDE 0x005c3200 */
/* ADDRESS: GOLDTL 0x005e1ca0 */
/* ADDRESS: GOLD 0x005d5790 */
void io_LoadIniSettings(void)
{
	unsigned char resIndex;
	unsigned int off;
	unsigned int percentage;
	d3_OptTextureScale = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_texture_scale, 0, INI_PATH);
	g_776664 = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_details, 0, INI_PATH);
	d3_OptLodHandling = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_lod_handling, 0, INI_PATH);
	d3_OptShadowDetail = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_shadow_detail, 0, INI_PATH);
	g_776668 = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_floor_mipmapping, 0, INI_PATH);
	g_776669 = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_camera_limits, 0, INI_PATH);
	g_77666a = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_floor_lod, 0, INI_PATH);
	g_77666b = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_character_detail, 1, INI_PATH);
	g_77666c = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_fog_plane, 0, INI_PATH);
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_brightness_r, 0, INI_PATH);
	g_776674 =
		GetPrivateProfileIntA(INI_SEC_GFX, (g_776670 = percentage * 0.01f, str_ini_brightness_g), 0, INI_PATH) * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_brightness_b, 0, INI_PATH);
	g_776678 = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_brightness_a, 0x32, INI_PATH);
	g_77667c = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_contrast_r, 100, INI_PATH);
	g_776680 = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_contrast_g, 100, INI_PATH);
	g_776684 = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_contrast_b, 100, INI_PATH);
	g_776688 = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_contrast_a, 100, INI_PATH);
	g_77668c = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_gamma_r, 100, INI_PATH);
	g_776690 = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_gamma_g, 100, INI_PATH);
	g_776698 =
		GetPrivateProfileIntA(INI_SEC_GFX, (g_776694 = percentage * 0.01f, str_ini_gamma_b), 100, INI_PATH) * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, str_ini_gamma_a, 100, INI_PATH);
	g_776660 = GetPrivateProfileIntA(INI_SEC_GFX, (g_77669c = percentage * 0.01f, str_ini_gfx_set), 0, INI_PATH);
	resIndex = GetPrivateProfileIntA(INI_SEC_GFX, INI_KEY_RES, 0, INI_PATH);
	main_ResolutionIndex = resIndex;
	off = (*(unsigned int*) &main_ResolutionIndex & 255) * 8;
	g_6acf80 = *(unsigned int*) ((char*) g_6acf68 + off);
	g_6acf84 = *(unsigned int*) (((char*) g_6acf68 + 4) + off);
	g_7766a0 = GetPrivateProfileIntA(INI_SEC_SND, str_ini_master_vol, 0, INI_PATH);
	g_7766a1 = GetPrivateProfileIntA(INI_SEC_SND, str_ini_sfx_vol, 0, INI_PATH);
	g_7766a2 = GetPrivateProfileIntA(INI_SEC_SND, str_ini_msx_vol, 0, INI_PATH);
	g_7766a3 = GetPrivateProfileIntA(INI_SEC_SND, str_ini_speech_vol, 0, INI_PATH);
	g_7766a4 = GetPrivateProfileIntA(INI_SEC_SND, str_ini_msx_freq, 0, INI_PATH);
	g_7766a8 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_speed, 0, INI_PATH);
	g_7766b0 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_mouse_speed, 0, INI_PATH);
	g_7766ac = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_camera_speed, 0, INI_PATH);
	g_7766b4 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_scroll_speed, 0, INI_PATH);
	g_7766b8 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_invert_mouse, 0, INI_PATH);
	g_7766b9 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_nachtwaechter, 1, INI_PATH);
	g_7766ba = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_show_cursor_txt, 1, INI_PATH);
	g_7766bb = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_show_geb_info, 1, INI_PATH);
	g_7766b8 = 0;
	GetPrivateProfileStringA(INI_SEC_GAME, str_ini_stadt, INI_DEF_STR, g_7766bc, 0x40, INI_PATH);
	g_7766fc = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_historie, 0, INI_PATH);
	g_776700 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_mission, 1, INI_PATH);
	g_776704 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_net_mission, 1, INI_PATH);
	g_776708 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_panel_mode, 1, INI_PATH);
	g_776709 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_help_events, 1, INI_PATH);
	g_77670a = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_difficulty, 1, INI_PATH);
	g_77670b = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_hints, 1, INI_PATH);
	g_77670c = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_panel_help, 1, INI_PATH);
	g_7e1fa0 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_opponent_a, 2, INI_PATH);
	g_7e1fa4 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_opponent_b, 2, INI_PATH);
	g_7e1fa8 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_opponent_c, 2, INI_PATH);
	g_7e1fac = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_opponent_d, 2, INI_PATH);
	g_7e1fb0 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_opponent_e, 2, INI_PATH);
	g_7e1fb4 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_opponent_f, 2, INI_PATH);
	g_7e1fb8 = GetPrivateProfileIntA(INI_SEC_GAME, str_ini_opponent_g, 2, INI_PATH);
}
