extern unsigned char main_ResolutionIndex;
#include <stdlib.h>

__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

/* The INI path and value slots of GOLDDETL sit 0xda0 lower than the GOLDTL offsets. */
#if defined(REBREW_GOLDDETL)
#define INI_ARR_ADJ (-0xda0)
#define INI_FLD_ADJ 0
#elif defined(REBREW_GOLD)
#define INI_ARR_ADJ (-0x1a88)
#define INI_FLD_ADJ (-0xce8)
#else
#define INI_ARR_ADJ 0
#define INI_FLD_ADJ 0
#endif
#define INI_ARR(off) ((char*) ((int) &main_ResolutionIndex + (off) + INI_ARR_ADJ))

/* ADDRESS: GOLDTL 0x005e12d0 */
/* ADDRESS: GOLDDETL 0x005c2830 */
/* ADDRESS: GOLD 0x005d4dc0 */
/* ADDRESS: GOLDDE 0x005d4c70 */
void io_SaveIniSettings(void)
{
	char decimal_value_text[32];
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1319), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "texture_scale", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1318) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "details", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131a), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "lod_handling", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131b), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "shadow_detail", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131c) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "floor_mipmapping", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1314) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gfx_set", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131d), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "camera_limits", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131e), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "floor_lod", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x131f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "character_detail", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1320) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "fog_plane", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) &main_ResolutionIndex & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "cur_res", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1324) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_r", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1328) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_g", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x132c) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_b", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1330) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_a", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1334) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_r", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1338) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_g", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x133c) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_b", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1340) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_a", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1344) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_r", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1348) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_g", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x134c) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_b", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((int) (*(float*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1350) * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_a", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1354) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "master_vol", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1355), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "sfx_vol", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1356), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "msx_vol", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1357), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "speech_vol", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1358) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "msx_freq", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x135c), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "speed", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1364), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "mouse_speed", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1368), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "scroll_speed", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1360) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "camera_speed", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136c) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "invert_mouse", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136d), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "nachtwaechter", decimal_value_text, INI_ARR(0x6cf74));
	WritePrivateProfileStringA(
		"Game",
		"stadt",
		(char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x1370),
		INI_ARR(0x6cf74)
	);
	_itoa(*(int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13b0), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "historie", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13b4), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "mission", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13b8), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "net_mission", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136e), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "show_cursor_txt", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x136f), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "show_geb_info", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13bc) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "panel_mode", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13bd), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "help_events", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13be), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "difficulty", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(unsigned char*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13bf), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "hints", decimal_value_text, INI_ARR(0x6cf74));
	_itoa((*(unsigned int*) ((int) &main_ResolutionIndex + INI_FLD_ADJ + 0x13c0) & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "panel_help", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) INI_ARR(0x6cc54), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_a", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) INI_ARR(0x6cc58), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_b", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) INI_ARR(0x6cc5c), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_c", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) INI_ARR(0x6cc60), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_d", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) INI_ARR(0x6cc64), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_e", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) INI_ARR(0x6cc68), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_f", decimal_value_text, INI_ARR(0x6cf74));
	_itoa(*(int*) INI_ARR(0x6cc6c), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_g", decimal_value_text, INI_ARR(0x6cf74));
}
