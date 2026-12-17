#if defined(REBREW_GOLD)
/* SIZE 0x3c4 */
typedef struct {
	char pad0[8];
	short width;
	short height;
	char padc[0x3c4 - 0xc];
} Slot;

/* SIZE 0x2ac */
typedef struct {
	int owner;
	char pad4[0x2ac - 4];
} Item;
#else
/* SIZE 0x3cc */
typedef struct {
	char pad0[0xc];
	int width;
	int height;
	char pad14[0x3cc - 0x14];
} Slot;

/* SIZE 0x2bc */
typedef struct {
	int owner;
	char pad4[0x2bc - 4];
} Item;
#endif

/* SIZE 0x34 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_dependency_node.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

extern int d2_DependencyDiagramFormId;
extern volatile int gm_GameTicks;
extern int d2_DepDiagramOpenTick;
extern Item g_1038150[];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
extern char str_s[];

int d2_LoadForm(int a, int b, int c);
void d2_CenterDialogWindows(int h);
void d2_SetForm(int h, int mode);
int io_AppendText(char*, ...);
void d2_DestroyForm(int h);
void d2_UpdateDependencyDiagram(unsigned char* a, unsigned short* b);

/* ADDRESS: GOLDDETL 0x004fa4c0 */
int d2_OpenDependencyDiagram(int arg, unsigned char* a, unsigned short* b)
{
	Slot* s;
	int i;
	int j;

	d2_DependencyDiagramFormId = d2_LoadForm(0, 0, arg);
	d2_CenterDialogWindows(d2_DependencyDiagramFormId);
	d2_DepDiagramOpenTick = gm_GameTicks;
	s = &((Slot*) d2_Windows)[g_1038150[d2_DependencyDiagramFormId].owner];
	d2_SetForm(0, 1);
	if (*b == 0xfd) {
		io_AppendText(str_s, 0x19, *a * 14 + 0x48e);
	}
	else {
		io_AppendText(str_s, 0x19, *b * 2 + 0x9a8);
	}
	d2_SetForm(0, 3);
	if (d2_BuildDependencyDiagram(a, b, s->width, s->height)) {
		d2_DestroyForm(d2_DependencyDiagramFormId);
		return -1;
	}
	d2_UpdateDependencyDiagram(a, b);
	for (i = 0; i < d2_DependencyNodeCount; i++) {
		for (j = 0; j < i; j++) {
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].item_id ==
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a) {
				d2_DrawDependencyLine(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].y + 0x30,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x18
				);
			}
			else if (
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].item_id ==
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b
			) {
				d2_DrawDependencyLine(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[j].y + 0x30,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x + 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x18
				);
			}
		}
	}
	return d2_DependencyDiagramFormId;
}
