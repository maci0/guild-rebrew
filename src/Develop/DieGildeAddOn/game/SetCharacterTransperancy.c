#include "Develop/DieGildeAddOn/game/ch_script.h"

#include <string.h>

/* SIZE 0x4 */
typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

extern char* evt_CurrentScript;
void d3_ChangeObjectTransparency(int a, int b, Bytes4 c);
void evt_LogScriptError(char* g, int h, const char* msg);

/* ADDRESS: GOLDDETL 0x0040ce80 */
/* ADDRESS: GOLDDE 0x0040d150 */
int SetCharacterTransperancy(char** character, unsigned char* transparency)
{
	Bytes4 color;
	int scene_object;

	if (*character == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) (evt_CurrentScript + 0x118),
			"PlayCharacterAni(): invalid character or dummy"
		);
		return 1;
	}
	scene_object = *(int*) (*character + 0x34);
	memset(&color, 0, sizeof(color));
	color.c &= 0xfe;
	color.a = *transparency;
	d3_ChangeObjectTransparency(scene_object, *(int*) (scene_object + 0x1cc), color);
	if (*(int*) (*character + 0x124) != 0) {
		scene_object = **(int**) (*character + 0x124);
		d3_ChangeObjectTransparency(scene_object, *(int*) (scene_object + 0x1cc), color);
	}
	return 0;
}
