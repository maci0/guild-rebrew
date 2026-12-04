#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/cut_entity_slot.h"
extern char* d3_ActiveScene;

CUT_ENTITY_SLOT* __cdecl gm_FindOrCreateEntitySlot(int, char*);
char* __cdecl gm_GetEquippedCombatGear(char*);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
char __cdecl d3sm_3D2SuperMap(int, int, void*, void*, void*);
#include "Develop/Units/d3/d3_object.h"
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl d2_ShowStatusBanner(char*);

/* ADDRESS: GOLDTL 0x004cfe60 */
void __cdecl d2_ShowCombatSlotStatus(int slotId, char* entity)
{
	char buf[0x100];
	CUT_ENTITY_SLOT* rec;
	char* gear;
	ENTITY_SLOT* opponent;
	int top;
	int sceneObj;
	int col;
	int row;
	int height;

	top = *(int*) (d3_ActiveScene + 0xb0);
	rec = gm_FindOrCreateEntitySlot(slotId, entity);
	gear = gm_GetEquippedCombatGear(entity);
	if (rec == 0) {
		return;
	}
	switch (rec->f_4) {
	case 1:
		io_FormatTextBuffer(buf, 0x1174, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	case 2:
		opponent = gm_LookupEntityRecordIn32SlotTable(rec->f_10);
		sceneObj = *(int*) (opponent->f_184.s32 + 0x34);
		if (d3sm_3D2SuperMap(top, sceneObj + 0x4c, &col, &row, &height)) {
			d3_SetObjectColorRgb(sceneObj, 0xff, 0, 0);
		}
		{
			char* oppGear = gm_GetEquippedCombatGear((char *) opponent);
			io_FormatTextBuffer(buf, 0x1177, *(int*) (gear + 0x54), *(unsigned short*) entity,
				*(int*) (oppGear + 0x54), opponent->entity_index.u16);
		}
		d2_ShowStatusBanner(buf);
		return;
	case 3:
		io_FormatTextBuffer(buf, 0x1175, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	case 4:
		io_FormatTextBuffer(buf, 0x117c, *(int*) (gear + 0x54), *(unsigned short*) entity);
		d2_ShowStatusBanner(buf);
		return;
	}
}
