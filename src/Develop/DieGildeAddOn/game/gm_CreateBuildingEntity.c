#include <stdio.h>
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/rebrew_types.h"
#include "Develop/rebrew_globals.h"

extern unsigned char g_slot_table[2];
extern char str_empty[];

char* __cdecl gm_SearchStruct(void);
char* __cdecl gm_AllocObjekt(int, int, int);
char* __cdecl gm_AllocRaum(char*, int);
char* __cdecl gm_SetupEntityQuery(char*);
char* __cdecl gm_NextEntityQueryMatch(void);
int __cdecl gm_CheckEntityType(char*);
void __cdecl gm_SetBuildingWorkerLimits(char*);
int __cdecl gm_GetBuildingTypeCategory(int);
void __cdecl gm_InitBuildingStartingGoods(char*);
char* __cdecl gv_AllocGraveyardField(char*);
void __cdecl gm_AssignBuildingResidents(char*, int);
char* __cdecl gm_QueryEntities(int, int, int, int);
void __cdecl hp_AddProdSetting(char*);
char* __cdecl m_alloc(int, char*);
int __cdecl gm_RandomMod(unsigned short);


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
} BuildingNames5043d0;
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
#define BUILDING_NAMES ((BuildingNames5043d0*)0x143b3f8)

/* Inferred name; native Gold building allocation and initialization. */
/* ADDRESS: GOLD 0x00501580 */
char* __cdecl gm_CreateBuildingEntity(unsigned char geb_type, unsigned short owner)
{
	char tmp[0x100];
	char names[12][0x40];
	unsigned int type;
	BuildingProto5043d0* rec; BuildingProto5043d0* prototypes;
	char* geb;
	unsigned short comp;
	char* obj;
	OBJECT_PROTOTYPE* proto;
	unsigned char comp_type;
	char* q;
	int i;
	int n; int room_mode;
	char** alias;

	prototypes = (BuildingProto5043d0*) g_entity_type_table;
	if (prototypes == 0) {
		return 0;
	}
	room_mode = 0;
	geb = gm_SearchStruct();
	if (geb == 0) {
		return 0;
	}
	type = (unsigned char) geb_type;
	*geb = (char) geb_type;
	rec = &prototypes[type];
	{
	char buf[0x100];
	char msg[0x200];
	sprintf(buf, "----->GebID= %i GebProt= %i", gm_NextEntityId, (int) type);
	*(int*) (geb + 1) = gm_NextEntityId;
	gm_NextEntityId = gm_NextEntityId + 1;
	*(unsigned short*) (geb + 0x25) = owner;
	*(unsigned short*) (geb + 0x27) = owner;
	*(unsigned short*) (geb + 0x29) = 0;
	*(int*) (geb + 0x2b) = 0;
	geb[0x2f] = 0;
	*(int*) (geb + 0x5d) = 0;
	*(int*) (geb + 0x61) = 0;
	*(int*) (geb + 0x30) = 0;
	*(int*) (geb + 0x39) = 0x7d00;
	*(int*) (geb + 0x3d) = 0x64;
	*(int*) (geb + 0x41) = 2;
	*(int*) (geb + 0x45) = 0x64;
	*(int*) (geb + 0x49) = 0x3f800000;
	geb[0x5c] = 0x64;
	*(int*) (geb + 0x95) = -1;
	if (owner != 0xffff) {
		if (((ENTITY_RECORD*) g_slot_table)[owner].entity_state == 6) {
			hp_AddProdSetting(geb);
		}
	}
	memset(geb + 0x99, 0, 0x10);
	*(int*) (geb + 0xa5) = -1;
	*(int*) (geb + 0x99) |= 1;
	memset(geb + 0x65, 0, 0x30);
	n = 0;
	alias = BUILDING_NAMES[type].alias;
	if (**alias != 0) {
		strcpy(geb + 5, BUILDING_NAMES[type].name);
		i = 0;
	} else {
		geb[5] = str_empty[0];
		i = 0;
	}
	for (; i < 12; i++, alias++) {
		int j;

		if (**alias == 0) {
			continue;
		}
		strcpy(tmp, BUILDING_NAMES[type].alias[i]);
		for (j = 0; j < 0x100; j++) {
			if (((char*)g_entity_ptr)[j * 0xa9] != 0 && strcmp(((char*)g_entity_ptr) + j * 0xa9 + 5, tmp) == 0) {
				break;
			}
		}
		if (j < 0x100) {
			continue;
		}
		if (strlen(tmp) < 0x20) {
			strcpy(names[n++], tmp);
		} else {
			sprintf(msg, "Building name too long: %s", tmp);
		}
	}
	}
	if (n != 0) {
		strcpy(geb + 5, names[gm_RandomMod(n) & 0xffff]);
	}
	for (i = 0; i < 0x40; i++) {
		comp = rec->components[i];
		if (comp == 0) {
			break;
		}
		if (comp != 0xffff) {
			proto = &((OBJECT_PROTOTYPE *)g_item_def_table)[comp & 0x7fff];
			comp_type = proto->kind;
			if (comp_type == 2 || comp_type == 6) {
				room_mode = 1;
			}
			if ((comp & 0x8000) != 0) {
				if (comp_type == 2 || comp_type == 6) {
					room_mode = 1;
					gm_AllocRaum(geb, comp & 0x7fff);
				} else if (room_mode == 0) {
					gm_AllocObjekt(*(int*) (geb + 1), comp & 0x7fff, 1);
				}
			}
		}
	}
	q = gm_QueryEntities(*(int*) (geb + 0x5d), 1, 4, 2);
	while (q != 0) {
		if (*(unsigned short*) q != 0xfd) {
			*(unsigned short*) (geb + 0x29) = *(unsigned short*) q;
			break;
		}
		q = gm_NextEntityQueryMatch();
	}
	q = gm_SetupEntityQuery(geb);
	if (q != 0) {
		*(unsigned short*) (geb + 0x29) = *(unsigned short*) q;
	}
	if (gm_CheckEntityType(geb) != 0) {
		*(int*) (geb + 0x30) = 0x1388;
	}
	switch (type) {
	case 4:
	case 5:
	case 6:
	case 7:
		*(pos14_7f4c00*) (geb + 0x69) = (*(pos14_7f4c00*)0x770ae0);
		if (owner != 0xffff) {
			*(int*) (geb + 0x65) = ((ENTITY_RECORD*) g_slot_table)[owner].entity_id;
		} else {
			*(int*) (geb + 0x65) = -1;
		}
		break;
	case 0x14:
	case 0x15:
	case 0x16:
		obj = gm_AllocObjekt(*(int*) (geb + 1), 0x1b5, 1);
		if (obj != 0) {
			obj[0x22] = 0;
			obj[0x1c] = (char) -1;
			obj[0x1d] = (char) -1;
			*(int*) (obj + 0x1e) = -1;
		}
		break;
	case 0x47:
		*(int*) (geb + 0x30) = 0x13880;
		break;
	case 0x1e:
		*(int*) (geb + 0x71) = (int) m_alloc(0x600, "f3_gm:PlantMap");
		for (i = 0; i < 0x40; i++) {
			(*(PlotRecord5043d0**) (geb + 0x71))[i].owner = 0xff;
			(*(PlotRecord5043d0**) (geb + 0x71))[i].value = 0;
		}
	case 0x1f:
	case 0x20:
		*(int*) (geb + 0x30) = 0x64;
		*(int*) (geb + 0x49) = 0x3f4ccccd;
		break;
	case 0x35:
	case 0x36:
	case 0x37:
		*(int*) (geb + 0x65) = 0;
		*(unsigned short*) (geb + 0x69) = 0;
		*(unsigned short*) (geb + 0x6b) = 0;
		*(int*) (geb + 0x6d) = 0;
		break;
	case 0xb:
	case 0xc:
	case 0xd:
		*(int*) (geb + 0x65) = -1;
		break;
	case 0xe:
	case 0xf:
	case 0x10:
		*(int*) (geb + 0x65) = 0xa;
		*(int*) (geb + 0x69) = 3;
		*(int*) (geb + 0x6d) = 5;
		break;
	case 0x48:
	case 0x49:
	case 0x4a:
		*(int*) (geb + 0x65) = (int) gv_AllocGraveyardField(geb);
		gm_AssignBuildingResidents(geb, 3);
		break;
	case 0x4b:
	case 0x4c:
	case 0x4d:
		obj = m_alloc(0x3c, "AHM_INFO");
		*(int*) (geb + 0x65) = (int) obj;
		*(int*) obj = -1;
		break;
	default:
		break;
	}
	if (*geb == 0x26) {
		*(unsigned short*) (geb + 0x29) = 0x10e;
	}
	gm_SetBuildingWorkerLimits(geb);
	gm_GetBuildingTypeCategory((unsigned char) *geb);
	gm_InitBuildingStartingGoods(geb);
	return geb;
}
