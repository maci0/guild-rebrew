#include "Develop/Units/d3/d3_object.h"
void gm_SameEntityId();
extern char gm_EntitySlotTable[];
extern char gm_LocalPlayerSlot[];
#include "Develop/Units/vfs/txt_text_ids.h"
extern const char he_GraveSlotTextIds[];
typedef struct View {
	int x0;
	char pad4[0x18];
	int x1c;
	int x20;
	unsigned char x24;
	char pad25[0x67];
} View;

typedef struct Elem {
	int kind;
	char pad[0x10];
} Elem;

void* gv_FindSlotEntryFiltered(int a, unsigned char* rec, void* prev, void* filter, int mask);
int gm_GetEntitySlotIndex(char* a, Elem* e);
int gv_FindEntityGraveSlot(int a, unsigned char** out1, void** out2);
void io_FormatTextBuffer(void* dest, int id, ...);
int d2_CreateRentAGraveDialog(View* view, char* text);
void d2_RunRentAGraveMenu(unsigned char* input, View* view);
void d2_DestroyForm(int a);
void d2_OpenRentAGraveDialog(unsigned char* dialog_context);
int d2_ShowModalMessageBox(int a, int b);

/* ADDRESS: GOLD 0x005874a0 */
/* ADDRESS: GOLDTL 0x0058fa40 */
/* ADDRESS: GOLDDETL 0x00575700 */
/* ADDRESS: GOLDDE 0x005871e0 */
void d2_RunGraveyardDialog(unsigned char* input)
{
	unsigned char text[0x100];
	View view;
	unsigned char* rec;
	void* obj;

	obj = gv_FindSlotEntryFiltered(
		((int) &gm_EntitySlotTable + (*(unsigned short*) &gm_LocalPlayerSlot) * 0x21c),
		input,
		0,
		(void*) gm_SameEntityId,
		0xff
	);
	if (obj != 0) {
		view.x20 = *(int*) obj;
		view.x1c = (int) obj;
		view.x24 = gm_GetEntitySlotIndex((char*) *(int*) (input + 0x65), obj);
		io_FormatTextBuffer(text, 0x4107, ((char**) &he_GraveSlotTextIds)[*(int*) obj]);
		if (d2_CreateRentAGraveDialog(&view, (char*) text) != 0) {
			d2_RunRentAGraveMenu(input, &view);
			d2_DestroyForm(view.x0);
			d3_EndCameraAndUiMode();
			return;
		}
		return;
	}
	if (gv_FindEntityGraveSlot(
			((int) &gm_EntitySlotTable + (*(unsigned short*) &gm_LocalPlayerSlot) * 0x21c),
			&rec,
			&obj
		) == 0) {
		d2_OpenRentAGraveDialog(input);
		d3_EndCameraAndUiMode();
		return;
	}
	d2_ShowModalMessageBox((int) txt_TextEntries[17144], 0);
}
