#include "Develop/Units/d3/d3_object_view_tl.h"
extern char s_67a3a0[];
extern char s_67a384[];
extern char g_6b8004;
extern int d3_ActiveScene;

char* __cdecl m_alloc(int size, char* tag);
void __cdecl d3_InitSceneObject(char* o);
void __cdecl strncpy(char* dst, char* src, int n);

/* ADDRESS: GOLDTL 0x00439750 */
/* ADDRESS: GOLDDE 0x00432660 */
char* __cdecl d3_SpawnObject(int kind, char* name)
{
	D3_OBJECT_VIEW_TL* o;

	o = (D3_OBJECT_VIEW_TL*) m_alloc(0x228, s_67a3a0);
	if (kind >= 5) {
		o->f_1e8.p = m_alloc(0x1ac, s_67a384);
		*(float*) (o->f_1e8.p + 0x1a0) = 1.0f;
	}
	d3_InitSceneObject((char *) o);
	if (kind >= 5) {
		switch (name[0]) {
		case 'p':
			o->flags2.s32 = 7;
			break;
		case 'r':
			o->flags2.s32 = 6;
			break;
		case 's':
			o->flags2.s32 = 8;
			break;
		default:
			o->flags2.s32 = 5;
			break;
		}
		if (g_6b8004 != 0 && o->flags2.s32 == 6) {
			o->flags2.s32 = 5;
		}
	} else {
		o->flags2.s32 = kind;
	}
	switch (o->flags2.s32) {
	case 6:
		*(int*) (o->f_1e8.p + 0x194) = 0;
		break;
	case 8:
		o->zusatz_flag.c |= 1;
		break;
	}
	o->art = o->flags2.s32;
	strncpy((char *) o, name, 0x40);
	o->f_20c.s32 = d3_ActiveScene;
	return (char *) o;
}
