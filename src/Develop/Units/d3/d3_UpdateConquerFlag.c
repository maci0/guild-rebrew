#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d3_CombatFlagObjects[];
extern char str_empty[];

char* __cdecl d3_FindSceneObject(char*, int, char*, char*);
char* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
void __cdecl io_FormatTextBuffer(char*, int, int);
void __cdecl d2_ShowStatusBanner(char*);
void __cdecl d3_DestroyObject(int);
void __cdecl d3_TransformPoint(char*, float*, float*);
char* __cdecl d3_CreateSceneModelObject(int, float*, float*, char*);
void __cdecl d3_ApplyObjectAnimation(char*, char*, int);
char __cdecl SelectTextureSet(void*, void*, unsigned char, char);
int __cdecl sprintf(char*, char*, ...);

#if defined(REBREW_GOLD)
#define FLAG_OWNER_OFF 0x200
#define FLAG_OBJ_OFF 0x204
#define FLAG_BITS_OFF 0x212
#define FLAG_BITS_MASK 0xf7
#define FLAG_BITS_OR 0x44
#else
#define FLAG_OWNER_OFF 0x204
#define FLAG_OBJ_OFF 0x208
#define FLAG_BITS_OFF 0x216
#define FLAG_BITS_MASK 0xfd
#define FLAG_BITS_OR 0x11
#endif

/* ADDRESS: GOLDTL 0x004d87f0 */
/* ADDRESS: GOLDDE 0x004c54e0 */
void __cdecl d3_UpdateConquerFlag(int* orderRecord)
{
	char buf[0x100];
	float rotation[3];
	float position[4];
	char* info;
	ENTITY_SLOT* ent;
	char* obj;
	BUILDING_RECORD* mode;
	unsigned char lod;

	ent = 0;
	if (orderRecord[1] == 0) {
		return;
	}
	info = d3_FindSceneObject(0, 0x40, 0, (char*) orderRecord + 0x10);
	if (orderRecord[0] != -1) {
		ent = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(orderRecord[0]);
		*(unsigned char*) (ent->f_184.s32 + 0x8d) |= 4;
		io_FormatTextBuffer(buf, 0x11b8, ent->entity_index.u16);
		d2_ShowStatusBanner(buf);
	}
	if (*(char**) (info + FLAG_OWNER_OFF) != ((char *) ent)) {
		if (*(int*) (info + FLAG_OBJ_OFF) != 0) {
			d3_DestroyObject(*(int*) (info + FLAG_OBJ_OFF));
			*(int*) (info + FLAG_OBJ_OFF) = 0;
		}
		if (ent != 0) {
			rotation[0] = 0.0f;
			rotation[1] = 0.0f;
			rotation[2] = 0.0f;
			d3_TransformPoint(info, (float*) (info + 0x4c), position);
			obj = d3_CreateSceneModelObject(0, position, rotation, "ub_FLUCHTFLAGGE");
			d3_CombatFlagObjects[cut_CombatUnitCount] = d3_CreateSceneModelObject(0, position, rotation, str_empty);
			d3_ApplyObjectAnimation(obj, "sonstiges/anim_FLUCHTFLAGGE.baf", 1);
			mode = (BUILDING_RECORD*) ent->home_building.ip;
			if (mode != 0 && *(int*) ((char*) mode + 0x54) != 0) {
				if (*((char*) mode + 2) == 5 || *((char*) mode + 2) == 6 ||
				    *((char*) mode + 2) == 7) {
					lod = mode->f_54 + 0x67;
					if (lod != 0) {
						SelectTextureSet(obj, *(void**) (obj + 0x1cc), lod, 1);
					}
				}
			}
			sprintf(obj, "CONQUER_FLAG");
			*(int*) (obj + FLAG_OWNER_OFF) = 0;
			*(int*) (obj + 0x220) = 4;
			*(int*) (obj + 0x224) = 1;
			*(unsigned char*) (obj + FLAG_BITS_OFF) =
				(*(unsigned char*) (obj + FLAG_BITS_OFF) & FLAG_BITS_MASK) | FLAG_BITS_OR;
			*(int*) (info + FLAG_OBJ_OFF) = (int) obj;
			*(int*) (info + FLAG_OWNER_OFF) = (int) ent;
			return;
		}
		*(int*) (info + FLAG_OBJ_OFF) = 0;
	}
	*(int*) (info + FLAG_OWNER_OFF) = (int) ent;
}
