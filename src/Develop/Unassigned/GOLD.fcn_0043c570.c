#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_gold.h"
extern char s_5fb698[];
extern char s_5fb67c[];

char* __cdecl m_alloc(int size, char* tag);
void __cdecl fcn_0043ce60(char* o);
void __cdecl strncpy(char* dst, char* src, int n);

/* ADDRESS: GOLD 0x0043c570 */
char* __cdecl fcn_0043c570(int kind, char* name)
{
	char* o;

	o = m_alloc(0x228, s_5fb698);
	if (kind >= 5) {
		((D3_OBJECT_VIEW_GOLD*) o)->f_1e8.p = m_alloc(0x1ac, s_5fb67c);
	}
	fcn_0043ce60(o);
	if (kind >= 5) {
		switch (name[0]) {
		case 'p':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 7;
			break;
		case 'r':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 6;
			break;
		case 's':
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 8;
			break;
		default:
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 5;
			break;
		}
		if (d3_EditorModeEnabled != 0 && ((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 == 6) {
			((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = 5;
		}
	} else {
		((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32 = kind;
	}
	switch (((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32) {
	case 6:
		*(int*) (((D3_OBJECT_VIEW_GOLD*) o)->f_1e8.p + 0x194) = 0;
		break;
	case 8:
		o[0x211] |= 4;
		break;
	}
	((D3_OBJECT_VIEW_GOLD*) o)->f_21c = ((D3_OBJECT_VIEW_GOLD*) o)->f_218.s32;
	strncpy(o, name, 0x40);
	*(int*) (o + 0x208) = (int) d3_ActiveScene;
	return o;
}
