/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/shp_shape_header.h"
/* clang-format on */
void d2_ResolveResourceData(int, void**, int*);
int d2_AllocAnimationSlot(int, int, void*, int);
char* d2_GetResourceBankEntry(void*, unsigned short);
extern int d2_ResourceCount;
/* ADDRESS: GOLD 0x0046cb10 */
/* ADDRESS: GOLDDE 0x0046cb20 */
int d2_CreateGuiElement(int x, int y, int type)
{
	void* data;
	GuiEnt* s;
	char* resource;
	char* shape;
	int id;
	int handle;

	handle = type;
	id = d2_ResourceCount;
	data = 0;
	if (handle > id) {
		return -1;
	}
	id = d2_AllocGuiElement();
	s = &d2_Controls[id];
	if (id >= 0x300) {
		return -1;
	}
	d2_ResolveResourceData(handle, &data, &type);
	s->data = data;
	handle = type;
	s->f08 = handle;
	s->kind = *(int*) (d2_FileObjTable + handle * 0x54 + 0x3c);
	s->x = x;
	s->y = y;
	s->f1e = *(short*) &d2_ClipLeft;
	s->f20 = *(short*) &d2_ClipRight;
	s->f22 = *(short*) &d2_ClipTop;
	s->f24 = *(short*) &d2_ClipBottom;
	s->f1c = 2;
	d2_AddRefcount(handle);
	if (s->kind == 8) {
		s->f4c = 1;
	}
	*(int*) ((char*) s + 0x1d4) = -1;
	*(int*) ((char*) s + 0x1d8) = 0;
	*(int*) ((char*) s + 0x1dc) = 0;
	switch (s->kind) {
	case 1:
		resource = d2_Controls[id].data;
		s->w = *(short*) (resource + 0x2c);
		s->f16 = *(short*) (resource + 0x2e);
		return id;
	case 4:
		handle = d2_AllocAnimationSlot(x, y, d2_Controls[id].data, 0);
		d2_Controls[id].bild_offset = handle;
		resource = d2_Controls[id].data;
		d2_Controls[id].w = *(short*) (resource + 0x2c);
		d2_Controls[id].f16 = *(short*) (resource + 0x2e);
		return id;
	case 17:
		resource = d2_Controls[id].data;
		d2_Controls[id].w = *(short*) (resource + 0xc);
		d2_Controls[id].f16 = *(short*) (resource + 0xe);
		d2_Controls[id].bild_offset = 2;
		return id;
	case 5:
	case 8:
		s->bild_offset = d2_ResourceOffset;
		resource = d2_Controls[id].data;
		shape = d2_GetResourceBankEntry(resource, d2_Controls[id].bild_offset);
		s->w = ((SHP_SHAPE_HEADER*) shape)->f_6.s16;
		s->f16 = ((SHP_SHAPE_HEADER*) shape)->f_a.s16;
		*(int*) ((char*) s + 0x1cc) = -1;
		*(int*) ((char*) s + 0x1d0) = -1;
		*(int*) ((char*) s + 0x1c4) = *(unsigned short*) (resource + 0x2c);
		*(int*) ((char*) s + 0x1c8) = *(unsigned short*) (resource + 0x2e);
		*((char*) &d2_Controls[id] + 0x6c) = 8;
		*((char*) &d2_Controls[id] + 0x6d) = 8;
		break;
	}
	return id;
}
