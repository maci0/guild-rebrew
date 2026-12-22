#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
#include "Develop/rebrew_globals.h"
#include "Develop/rebrew_types.h"

#include <stdio.h>
#include <string.h>
extern char* txt_TextEntries[];
extern unsigned char g_slot_table[];
extern char str_empty[];

BUILDING_RECORD* gm_SearchStruct(void);
char* gm_SetupEntityQuery(char*);
char* gm_NextEntityQueryMatch(void);
int gm_CheckEntityType(char*);
void gm_SetBuildingWorkerLimits(char*);
int gm_GetBuildingTypeCategory(int);
void gm_InitBuildingStartingGoods(char*);
char* gv_AllocGraveyardField(char*);
void gm_AssignBuildingResidents(char*, int);
char* gm_QueryEntities(int, int, int, int);
void hp_AddProdSetting(char*);
char* m_alloc(int, char*);
int gm_RandomMod(unsigned short);

#pragma pack(push, 1)
typedef struct {
	unsigned char unknown00[0x23];
	unsigned short components[0x40];
	unsigned char unknowna3[0x1aa];
} BuildingProto5043d0;

/* Building name table row: default name, then twelve instance names. */
typedef struct {
	char* name;
	char* unknown04;
	char* alias[12];
} BUILDING_NAME_ROW;
/* SIZE 0x38 */

/* Plot record allocated for type 0x1e. */
typedef struct {
	unsigned char unknown00[0xd];
	unsigned char owner;
	unsigned char unknown0e[6];
	int value;
} PlotRecord5043d0;
/* SIZE 0x18 */
#pragma pack(pop)

/* View of the native Gold building-name table, not new storage. */
#define BUILDING_NAMES ((BUILDING_NAME_ROW*) ((char*) txt_TextEntries + 0x1238))

extern int gm_CurrentYear;
/* Inferred name; native Gold building allocation and initialization. */
/* ADDRESS: GOLD 0x00501580 */
/* ADDRESS: GOLDDE 0x00501580 */
char* gm_CreateBuildingEntity(unsigned char geb_type, unsigned short owner)
{
	char tmp[0x100];
	char names[12][0x40];
	char buf[0x100];
	char msg[0x200];
	volatile unsigned int type;
	BuildingProto5043d0* rec;
	BuildingProto5043d0* prototypes;
	BUILDING_RECORD* geb;
	unsigned short comp;
	char* obj;
	OBJECT_PROTOTYPE* proto;
	unsigned char comp_type;
	char* q;
	int i;
	int n;
	int room_mode;
	char** alias;

	prototypes = (BuildingProto5043d0*) g_entity_type_table;
	if (prototypes == 0) {
		return 0;
	}
	geb = gm_SearchStruct();
	if (geb == 0) {
		return 0;
	}
	type = geb_type;
	geb->type.c = geb_type;
	rec = &prototypes[type];
	{
		sprintf(buf, "----->GebID= %i GebProt= %i", gm_NextEntityId, (int) type);
		geb->entity_id.s32 = gm_NextEntityId;
		gm_NextEntityId = gm_NextEntityId + 1;
		geb->owner_slot_index.u16 = owner;
		geb->slot_index.u16 = owner;
		geb->interior_object_id = 0;
		geb->f_2b = 0;
		geb->f_2f = 0;
		geb->object_list_head.s32 = 0;
		geb->scene_object.s32 = 0;
		geb->f_30 = 0;
		geb->ai_budget_allowance = 0x7d00;
		geb->wage_percent = 0x64;
		geb->work_intensity_level = 2;
		geb->goods_price_percent = 0x64;
		geb->trade_price_multiplier.s32 = 0x3f800000;
		geb->condition_percent.c = 0x64;
		geb->smoke_script_id = -1;
		if (owner != 0xffff) {
			if (((ENTITY_RECORD*) g_slot_table)[owner].entity_state == 6) {
				hp_AddProdSetting((char*) geb);
			}
		}
		memset(((char*) geb) + 0x99, 0, 0x10);
		geb->f_99 |= 1;
		geb->f_a5 = -1;
		{
			int n2;
			char* dst;
			n2 = 0x30;
			dst = (char*) (((char*) geb) + 0x65);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) dst;
				int fill_len_ = (int) n2;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
			 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
			 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
			 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov ebx, n2          ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short L1         ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			L1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		n = 0;
		alias = BUILDING_NAMES[type].alias;
		i = 0;
		if (**alias != 0) {
			strcpy(((char*) geb) + 5, BUILDING_NAMES[type].name);
		}
		else {
			geb->name_first_byte.c = str_empty[0];
		}
		for (; i < 12; i++, alias++) {
			int j;

			if (**alias == 0) {
				continue;
			}
			strcpy(tmp, BUILDING_NAMES[type].alias[i]);
			for (j = 0; j < 0x100; j++) {
				if (((char*) g_entity_ptr)[j * 0xa9] != 0 && strcmp(((char*) g_entity_ptr) + j * 0xa9 + 5, tmp) == 0) {
					break;
				}
			}
			if (j < 0x100) {
				continue;
			}
			if (strlen(tmp) < 0x20) {
				strcpy(names[n++], tmp);
			}
			else {
				sprintf(msg, "Building name too long: %s", tmp);
			}
		}
	}
	if (n != 0) {
		strcpy(((char*) geb) + 5, names[gm_RandomMod(n) & 0xffff]);
	}
	room_mode = 0;
	for (i = 0; i < 0x40; i++) {
		comp = rec->components[i];
		if (comp == 0) {
			break;
		}
		if (comp == 0xffff) {
			continue;
		}
		proto = &((OBJECT_PROTOTYPE*) g_item_def_table)[comp & 0x7fff];
		comp_type = proto->kind;
		if (comp_type == 2 || comp_type == 6) {
			room_mode = 1;
		}
		if ((comp & 0x8000) != 0) {
			if (comp_type == 2 || comp_type == 6) {
				room_mode = 1;
				gm_AllocRaum((char*) geb, comp & 0x7fff);
			}
			else if (room_mode == 0) {
				gm_AllocObjekt(geb->entity_id.s32, comp & 0x7fff, 1);
			}
		}
	}
	q = gm_QueryEntities(geb->object_list_head.s32, 1, 4, 2);
	if (q != 0) {
		while (1) {
			if (*(unsigned short*) q != 0xfd) {
				geb->interior_object_id = *(unsigned short*) q;
				break;
			}
			q = gm_NextEntityQueryMatch();
			if (q == 0) {
				break;
			}
		}
	}
	q = gm_SetupEntityQuery((char*) geb);
	if (q != 0) {
		geb->interior_object_id = *(unsigned short*) q;
	}
	if (gm_CheckEntityType((char*) geb) != 0) {
		geb->f_30 = 0x1388;
	}
	switch (type) {
	case 4:
	case 5:
	case 6:
	case 7:
		*(pos14_7f4c00*) (((char*) geb) + 0x69) = ((*(pos14_7f4c00*) &gm_CurrentYear));
		if (owner != 0xffff) {
			geb->f_65.s32 = ((ENTITY_RECORD*) g_slot_table)[owner].entity_id;
		}
		else {
			geb->f_65.s32 = -1;
		}
		break;
	case 0x14:
	case 0x15:
	case 0x16:
		obj = gm_AllocObjekt(geb->entity_id.s32, 0x1b5, 1);
		if (obj != 0) {
			obj[0x1c] = -1;
			obj[0x22] = 0;
			obj[0x1d] = -1;
			*(int*) (obj + 0x1e) = -1;
		}
		break;
	case 0x47:
		geb->f_30 = 0x13880;
		break;
	case 0x1e:
		geb->plant_map.s32 = (int) m_alloc(0x600, "f3_gm:PlantMap");
		for (i = 0; i < 0x40; i++) {
			(*(PlotRecord5043d0**) (((char*) geb) + 0x71))[i].owner = 0xff;
			(*(PlotRecord5043d0**) (((char*) geb) + 0x71))[i].value = 0;
		}
	case 0x1f:
	case 0x20:
		geb->f_30 = 0x64;
		geb->trade_price_multiplier.s32 = 0x3f4ccccd;
		break;
	case 0x35:
	case 0x36:
	case 0x37:
		geb->f_65.s32 = 0;
		geb->f_69.u16 = 0;
		*(unsigned short*) (((char*) geb) + 0x6b) = 0;
		geb->f_6d = 0;
		break;
	case 0xb:
	case 0xc:
	case 0xd:
		geb->f_65.s32 = -1;
		break;
	case 0xe:
	case 0xf:
	case 0x10:
		geb->f_65.s32 = 0xa;
		geb->f_69.s32 = 3;
		geb->f_6d = 5;
		break;
	case 0x48:
	case 0x49:
	case 0x4a:
		geb->f_65.s32 = (int) gv_AllocGraveyardField((char*) geb);
		gm_AssignBuildingResidents((char*) geb, 3);
		break;
	case 0x4b:
	case 0x4c:
	case 0x4d:
		obj = m_alloc(0x3c, "AHM_INFO");
		geb->f_65.s32 = (int) obj;
		*(int*) obj = -1;
		break;
	default:
		break;
	}
	if (geb->type.c == 0x26) {
		geb->interior_object_id = 0x10e;
	}
	gm_SetBuildingWorkerLimits((char*) geb);
	gm_GetBuildingTypeCategory(geb->type.c);
	gm_InitBuildingStartingGoods((char*) geb);
	return (char*) geb;
}
