#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern int d3_CurrentContextIndex;
extern char str_empty[];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int d3_GetContextIndex(int);
void d3_SelectSceneContext(int, int);
char* d3_CreateSceneModelObject(int, float*, float*, char*);

void d3_UpdateObjectLighting(char*);

/* ADDRESS: GOLD 0x004cb4a0 */

/* ADDRESS: GOLDDE 0x004cb4a0 */
int cm_ExReplaceCharacterModel(char* cmd, char* result)
{
	ENTITY_SLOT* o;
	char* n;
	char* p;
	char* q;
	int saved;
	int keep;

	o = gm_LookupEntityRecordById(*(int*) (cmd + 0x10));
	if (o == 0 || o->character_instance.p == 0) {
		return 1;
	}
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(d3_GetContextIndex(*(int*) (o->character_instance.p + 0x88)), 1);
	{
		float pos[4];
		float rot[3];

		pos[0] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x4c);
		pos[1] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x50);
		pos[2] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x54);
		rot[0] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x84);
		rot[1] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x88);
		rot[2] = *(float*) (*(char**) (o->character_instance.p + 0x34) + 0x8c);
		keep = *(int*) (*(char**) (o->character_instance.p + 0x34) + 0x200);
		n = d3_CreateSceneModelObject(0, pos, rot, cmd + 0x14);
	}
	if (n != 0) {
		strcpy(n, *(char**) (o->character_instance.p + 0x34));
		strcpy(o->character_instance.p + 8, cmd + 0x14);
		d3_DestroyObject((D3_OBJECT*) (*(char**) (o->character_instance.p + 0x34)));
		*(char**) (o->character_instance.p + 0x34) = n;
		*(int*) (*(char**) (o->character_instance.p + 0x34) + 0x200) = keep;
		*(int*) (*(char**) (o->character_instance.p + 0x34) + 0x48) = 0x3000000;
		d3_UpdateObjectLighting(*(char**) (o->character_instance.p + 0x34));
		*(unsigned char*) (*(char**) (o->character_instance.p + 0x34) + 0x212) =
			*(unsigned char*) (*(char**) (o->character_instance.p + 0x34) + 0x212) & 0xf7 | 4;
		((D3_OBJECT*) *(char**) (o->character_instance.p + 0x34))->scene_kind = 2;
		{
			char buf[0x100];

			strcpy(buf, cmd + 0x14);
			p = strrchr(buf, '_');
			if (p != 0) {
				p++;
				q = strrchr(p, '_');
				if (q != 0) {
					*q = 0;
				}
				strcpy(o->character_instance.p + 0x130, p);
				p[-1] = 0;
				strcpy(o->character_instance.p + 0x170, buf);
			}
			else {
				*(o->character_instance.p + 0x130) = str_empty[0];
			}
		}
		d3_SelectSceneContext(saved, 1);
		if (result != 0) {
			result[0] = 2;
			result[1] = 1;
			*(char**) (result + 6) = (char*) o;
		}
		return 0;
	}
	d3_SelectSceneContext(saved, 1);
	return 1;
}
