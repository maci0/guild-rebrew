/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
extern int d2_DependencyDiagramFormId;
/* clang-format off */
#include "Develop/Units/d2.v1/d2_dependency_node.h" /* NOLINT(readability-duplicate-include): no second copy in this file; the check misreports the first include after declarations. */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x4c];
	int value_05c;
	int value_060;
	int value_064;
	char pad58[0x1e4 - 0x58];
	int value_1f4;
	char pad1e8[0x2ec - 0x1e8];
} D2_CONTROL_TL;
extern unsigned char* lpObjektePROT;
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): no second copy in this file; the check misreports the first include after declarations. */
/* clang-format on */

OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
#if defined(REBREW_GOLD)
int d2_CreateChildWindow(short, short, short, short, int, int);
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_AddElementToWindow(int, int, int, int);
#endif
int d2_CloseWindow(int);
int io_AppendText(char*, ...);
int gm_GetElapsedMinutes(void*, void*);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4f9bc0: addresses read from its body (D18) */
#define ADDR_1038150 0xfdd5b0
#define ITEM_STRIDE 0x2bc
#elif defined(REBREW_GOLD)
#define ADDR_1038150 0xfb1030
#define ITEM_STRIDE 0x2ac
#else
#define ADDR_1038150 0x1038150
#define ITEM_STRIDE 0x2bc
#endif
#if defined(REBREW_GOLD)
#define INIT_DEP_WIN(wid)                                                                                              \
	*(short*) ((char*) d2_Windows + (wid) * 0x3c4 + 0x27c) = 0x54;                                                     \
	*(short*) ((char*) d2_Windows + (wid) * 0x3c4 + 0x14) = 1;                                                         \
	*(short*) ((char*) d2_Windows + (wid) * 0x3c4 + 0x16) = 1
#else
#define INIT_DEP_WIN(wid)                                                                                              \
	*(int*) ((char*) d2_Windows + (wid) * 0x3cc + 0x28c) = 0x54;                                                       \
	*(int*) ((char*) d2_Windows + (wid) * 0x3cc + 0x20) = 1;                                                           \
	*(int*) ((char*) d2_Windows + (wid) * 0x3cc + 0x24) = 1
#endif
/* ADDRESS: GOLDTL 0x0050ee80 */
/* ADDRESS: GOLDDETL 0x004f9bc0 */
/* ADDRESS: GOLDDE 0x0050b9f0 */
void d2_UpdateDependencyDiagram(unsigned char* a, OBJECT_INSTANCE* b)
{
	DEPENDENCY_DIAGRAM_NODE* p;
	HE_ACTION_RECORD* q;
	int i;
	int st;
	int n;
	int v1;
	int windowId;
	int h;
	int k;
	int ia;

	i = 0;
	v1 = *(int*) (ADDR_1038150 + d2_DependencyDiagramFormId * ITEM_STRIDE);
	for (; i < d2_DependencyNodeCount; i++) {
		st = 0;
		if (((OBJECT_PROTOTYPE*) lpObjektePROT)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id]
				.kind == 6) {
			if (gm_QueryEntities(
					*(int*) (a + 0x5d),
					1,
					0,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
				) != 0) {
				st = 1;
				for (q = he_StartHandlungSearch(2, 0, 0xc, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
					if (q->f_b4.s32 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
						goto set_st3;
					}
				}
			}
			else {
				n = 0;
				if (i > 0) {
					p = (DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes;
					for (k = i; k != 0; p++, k--) {
						if (p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0) &&
							/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
							*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[p->icon_id].value_060)) == 0) {
							n++;
						}
						else if (
							p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0) &&
							*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[p->icon_id].value_060)) == 0
						) {
							n++;
						}
					}
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				if (n == 0 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
					st = 2;
				}
				else if (n == 1 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b == 0) {
					st = 2;
				}
				else if (n == 2) {
					st = 2;
				}
			}
		}
		else {
			if (gm_QueryEntities(
					b->children,
					1,
					0,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
					/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				) != 0) {
				st = 1;
			}
			else if (
				b->type.u16 == 0xfd && gm_QueryEntities(
										   *(int*) (a + 0x5d),
										   1,
										   0,
										   ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
									   ) != 0
			) {
				st = 1;
			}
			else {
				n = 0;
				if (i > 0) {
					p = (DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes;
					for (k = i; k != 0; p++, k--) {
						if (p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 /* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0)) {
							n++;
						}
						else if (
							p->item_id == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b &&
							(gm_QueryEntities(*(int*) (a + 0x5d), 1, 0, p->item_id) != 0 ||
							 gm_QueryEntities(b->children, 1, 0, p->item_id) != 0)
						) {
							n++;
						}
					}
				}
				/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
				if (n == 0 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_a == 0) {
					st = 2;
				}
				else if (n == 1 && ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].parent_b == 0) {
					st = 2;
				}
				else if (n == 2) {
					st = 2;
				}
				if (st == 2) {
					for (q = he_StartHandlungSearch(2, 0, 2, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
						if (q->f_b0 == b->entity_id.s32 &&
							q->f_ac.u16 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
							goto set_st3;
						}
					}
				}
			}
		}
		goto skip_st3;
	set_st3:
		st = 3;
	skip_st3:
		if (st != ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state) {
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id != -1) {
				d2_CloseWindow(((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = -1;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].extra_icon_id = -1;
			}
			if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id != -1) {
				d2_CloseWindow(((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = -1;
			}
			h = d2_CurrentWindowId;
			if (st == 0) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x52b, windowId);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
					3,
					3,
					0x4fb,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
				);
			}
			else if (st == 1) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x529, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_064) = 1;
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_05c) = 1;
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
			}
			else if (st == 2) {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x52a, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_05c) = 1;
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
			}
			else {
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 4,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y - 4,
					0x36,
					0x36,
					0x400,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id = windowId;
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_ctrl_id =
					d2_AddElementToWindow(0, 0, 0x529, windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id + 0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				else {
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id = d2_AddElementToWindow(
						3,
						3,
						0xdf,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
					);
				}
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].extra_icon_id = d2_AddElementToWindow(
					3,
					3,
					0x4fc,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].window_id
				);
				d2_CurrentWindowId = h;
				windowId = d2_CreateChildWindow(
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].x - 0x18,
					((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].y + 0x32,
					0x60,
					0x11,
					0x4510,
					v1
				);
				((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].label_window_id = windowId;
				INIT_DEP_WIN(windowId);
				if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id < 0x2dc) {
					io_AppendText((char*) (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id * 2 +
										   0x9a8));
				}
				*(&((D2_CONTROL_TL*) d2_Controls)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
					   .value_064) = 1;
			}
			d2_CurrentWindowId = h;
			((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state = st;
		}
		if (((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].state == 3) {
			ia = 0;
			if (((OBJECT_PROTOTYPE*) lpObjektePROT)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id]
					.kind == 6) {
				if (gm_QueryEntities(
						*(int*) (a + 0x5d),
						1,
						0,
						((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id
					) != 0) {
					for (q = he_StartHandlungSearch(2, 0, 0xc, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
						if (q->f_b4.s32 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
							ia = 1;
							break;
						}
					}
				}
			}
			else {
				for (q = he_StartHandlungSearch(2, 0, 2, 3, *(int*) (a + 1)); q != 0; q = he_fn_Handlung()) {
					if (q->f_b0 == b->entity_id.s32 &&
						q->f_ac.u16 == ((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].item_id) {
						ia = 1;
						break;
					}
				}
			}
			if (ia == 1) {
				*(float*) (&(
								(D2_CONTROL_TL*) d2_Controls
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
								.value_1f4) = (float) gm_GetElapsedMinutes(((char*) q) + 0x44, &gm_GameTime) /
											  (float) gm_GetElapsedMinutes(((char*) q) + 0x44, ((char*) q) + 0x52);
			}
			else {
				*(int*) (&(
							  (D2_CONTROL_TL*) d2_Controls
				)[((DEPENDENCY_DIAGRAM_NODE*) d2_DependencyDiagramNodes)[i].icon_id]
							  .value_1f4) = 0;
			}
		}
	}
}
unsigned char _dpad_7f3b40[960];
unsigned char _dpad_7f3f00[3328];
