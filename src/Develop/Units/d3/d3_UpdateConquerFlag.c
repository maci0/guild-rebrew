#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern char str_empty[];

char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
char* gm_LookupEntityRecordIn32SlotTable(int);
void io_FormatTextBuffer(char*, int, int);
void d2_ShowStatusBanner(char*);
void d3_TransformPoint(char*, float*, float*);
char* d3_CreateSceneModelObject(int, float*, float*, char*);
void d3_ApplyObjectAnimation(char*, char*, int);
char SelectTextureSet(void*, void*, unsigned char, char);
int sprintf(char*, const char*, ...);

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
/* ADDRESS: GOLDDETL 0x004c54e0 */
/* ADDRESS: GOLDDE 0x004d7190 */
void d3_UpdateConquerFlag(int* orderRecord)
{
	char buf[0x100];
	float rotation[3];
	float position[4];
	char* info;
	ENTITY_SLOT* ent = 0;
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
		*((unsigned char*) ent->character_instance.s32 + 0x8d) |= 4;
		io_FormatTextBuffer(buf, 0x11b8, ent->entity_index.u16);
		d2_ShowStatusBanner(buf);
	}
	if (*(char**) (info + FLAG_OWNER_OFF) != ((char*) ent)) {
		if (*(int*) (info + FLAG_OBJ_OFF) != 0) {
			d3_DestroyObject(*(D3_OBJECT**) (info + FLAG_OBJ_OFF));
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
			if (mode != 0 && *(int*) ((char*) mode + 0x54) != 0 &&
				(*((char*) mode + 2) == 5 || *((char*) mode + 2) == 6 || *((char*) mode + 2) == 7)) {
				lod = mode->f_54 + 0x67;
				if ((unsigned) lod >= 1) {
					mode = (BUILDING_RECORD*) *(void**) (obj + 0x1cc);
					SelectTextureSet(obj, (void*) mode, lod, 1);
				}
			}
			sprintf(obj, "CONQUER_FLAG");
			*(int*) (obj + FLAG_OWNER_OFF) = 0;
			((D3_OBJECT*) obj)->scene_kind = 4;
			((D3_OBJECT*) obj)->pick_mask = 1;
			*(unsigned char*) (obj + FLAG_BITS_OFF) =
				(*(unsigned char*) (obj + FLAG_BITS_OFF) & FLAG_BITS_MASK) | FLAG_BITS_OR;
			*(int*) (info + FLAG_OBJ_OFF) = (int) obj;
		}
		else {
			*(int*) (info + FLAG_OBJ_OFF) = 0;
		}
	}
	*(int*) (info + FLAG_OWNER_OFF) = (int) ent;
}
