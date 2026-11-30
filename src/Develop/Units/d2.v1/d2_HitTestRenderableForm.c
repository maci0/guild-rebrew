#include <string.h>
#include "Develop/Units/d3/d3_object.h"
extern int g_102d028, g_102d02c, g_67d388, d2_CurrentElementId; extern char* d2_Controls;
char* __cdecl d3_FindTextureByName(char*); 
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLDDE)
#define HIT_TEXTURE_NAME 0xfbb180
#define HIT_FORM_BEGIN 0xfdd738
#define HIT_FORM_END 0xfe5a78
#define HIT_WINDOW_BASE 0xfbb3a0
#else
#define HIT_TEXTURE_NAME 0x1015d00
#define HIT_FORM_BEGIN 0x10382d8
#define HIT_FORM_END 0x1040618
#define HIT_WINDOW_BASE 0x1015f40
#endif

/* ADDRESS: GOLDTL 0x0046acf0 */
/* ADDRESS: GOLDDE 0x0045e4e0 */
int __cdecl d2_HitTestRenderableForm(int screenX, int screenY, int unused2, int unused3, int unused4)
{
	char* q;
	char* name;
	char* p;
	char* obj;
	char* e;
	char* t;


	int* list;
	int i;
	int j;
	int cnt;
	int px;
	float f1;
	float f2;

	g_102d028 = 0;
	g_102d02c = 0;
	*(char*) HIT_TEXTURE_NAME = 0;
	for (q = (char*) HIT_FORM_BEGIN; (int) q < HIT_FORM_END; q += 0x2bc) {
		if (!*(int*) (q - 8)) {
			continue;
		}
		if (!*(int*) q) {
			continue;
		}
		if (!*(int*) (q + 4)) {
			continue;
		}
		for (i = 0; i < 2; i++) {
			if (i == 0) {
				name = q + 0x1c;
			}
			else if (i == 1) {
				name = q + 0x5c;
			}
			else {
				continue;
			}
			if (!*name) {
				continue;
			}
			obj = d3_FindTextureByName(name);
			if (!obj) {
				continue;
			}
			if (!d3_PickObjectSurfaceUV((float) screenX, (float) screenY, 0, obj, &f1, &f2)) {
				continue;
			}
			goto found;
		}
	}
	return -1;
found:
	px = (int) (*(unsigned int*) (obj + 0x64) * f1);
	screenY = (int) (*(unsigned int*) (obj + 0x64) * f2);
	if (i == 1) {
		screenY += 0x100;
	}
	g_102d028 = px;
	g_102d02c = screenY;
	strcpy((char*) HIT_TEXTURE_NAME, obj);



	screenX = *(int*) (q - 0x14) - 1;
	if (screenX >= 0) {
		p = q - 0x194 + screenX * 4;
		do {
			t = (char*) HIT_WINDOW_BASE + *(int*) p * 0x3cc;
			cnt = *(int*) (t + 0x2c);
			j = 0;
			if (cnt > 0) {
				list = *(int**) (t + 0x28);
				do {
					obj = (char*) &((D2_CONTROL_TL*) d2_Controls)[*list];
					if (px < *(int*) (obj + 0x10)) {
						goto next_j;
					}
					if (px > *(int*) (obj + 0x10) + *(int*) (obj + 0x18)) {
						goto next_j;
					}
					if (screenY < *(int*) (obj + 0x14)) {
						goto next_j;
					}
					if (screenY > *(int*) (obj + 0x14) + *(int*) (obj + 0x1c)) {
						goto next_j;
					}
					if (*(int*) (obj + 0x20) == 0x40) {
						g_67d388 = *(int*) (obj + 0x88);
						goto next_j;
					}
					d2_CurrentElementId = (*(int**) (t + 0x28))[j];
					if (*(int*) (obj + 0x40)) {
						g_67d388 = **(int**) (obj + 0x40);
					}
					return *(int*) (obj + 8);
next_j:
					j++;
					list++;
				} while (j < cnt);
			}
			screenX--;
			p -= 4;
		} while (screenX >= 0);
	}
	d2_CurrentElementId = -1;
	return -1;
}
