/*
 * Family tree window builder.
 *
 * Opens the tree view window and prepares the root entity: the window handle,
 * the tree mode, the title string and the graphics state are set up before the
 * walk over the family records starts. The body then draws the collected
 * records and pumps the modal window until the caller's callback returns 0.
 *
 * Native body 0x5d0660..0x5d1785 (0x1125 bytes). The frame is one 0x438
 * allocation, the four callee-saved registers are saved after the two
 * early exits, and the record tables are 16-byte entries cleared to -1.
 *
 * Native order: the record tables hold (id, -1, text, x, y, 0) entries. The
 * child walk fills tabB by slot 0/1 then 4/5, tabA holds the two parents and
 * tabC the records whose +2 byte is below 0xa. The last three passes print
 * the labels and the visibility bit comes from the treeDisplayFlags flag bits.
 */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
#ifndef REBREW_GOLD
#endif
extern int io_RightButtonReleased; /* 0x014ce8e0 */

void d2_DispatchTutorialInput(int, int, int, int);
int gm_LookupEntityRecordById(unsigned int);
void* d2_LoadForm(short, short, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int d2_ClearWindowChildren(int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_DrawLine(int, int, int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowCenteredText(char*, int, int, int, int);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

typedef struct TreeRec {
	short id; /* +0 */
	short f2; /* +2 */
	int text; /* +4 */
	short x;  /* +8 */
	short y;  /* +10 */
	int f12;  /* +12 */
} TreeRec;

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define TREE_CONTROL(id) ((char*) &d2_Controls[(id)])
#define TREE_FLAGS_OFFSET 0x1c0
#define TREE_OBJECT_OFFSET 0x2e8
#define TREE_ENABLED_OFFSET 0x4c
#define TREE_WINDOW_ROWS (d2_Windows[d2_CurrentWindowId].width)
#else
#define TREE_CONTROL(id) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)])
#define TREE_FLAGS_OFFSET 0x1d0
#define TREE_OBJECT_OFFSET 0x2f0
#define TREE_ENABLED_OFFSET 0x5c
#define TREE_WINDOW_ROWS (*(int*) ((char*) d2_WindowMetricsView + d2_CurrentWindowId * 0x3cc))
#endif

/* TL0x5d0660 / DE0x5b1ec0 native operand views; no storage is allocated. */
extern char str_Special_Stammbaum[18];
#if defined(REBREW_GOLDDETL)
#define d2_WindowMetricsView ((s_1015f4c*) 0xfbb3ac)
#define TREE_ADDRESS(tl, de, gold) (de)
#elif defined(REBREW_GOLD)
#define TREE_ADDRESS(tl, de, gold) (gold)
#else
#define TREE_ADDRESS(tl, de, gold) (tl)
#endif

/* ADDRESS: GOLDTL 0x005d0660 */
/* ADDRESS: GOLDDETL 0x005b1ec0 */
void d2_RunStammbaumDialog(int rootEntityId, int treeDisplayFlags, int titleTextToken, int frameLoopFlags)
{
	char buf[768];
	TreeRec tabC[5];
	TreeRec tabB[6];
	int posC[5];
	int posB[4];
	TreeRec tabA[2];
	int windowWidth;
	int posY[2];
	int windowId;
	int rebuildTree;
	int posX[2];
	int flag;
	int halfWindowWidth;
	int nc;
	int w;
	ENTITY_SLOT* rootEntity;
	int h;
	int n3;
	int nb;
	int idx;
	int t0;

	if (!d2_TutorialAllowsFlag(1)) {
		return;
	}
	d2_DispatchTutorialInput(6, 0, 0, 0);
	rootEntity = (ENTITY_SLOT*) gm_LookupEntityRecordById(rootEntityId);
	if (!rootEntity) {
		return;
	}
	windowId = (int) d2_LoadForm(0, 0, str_Special_Stammbaum);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(windowId);
	d2_SetForm(windowId, 2);
	if (titleTextToken) {
		io_AppendText((char*) (titleTextToken));
	}
	else {
		io_AppendText((char*) (0x9f));
	}
	d2_SetForm(windowId, 1);
	rebuildTree = 1;
	d2_DialogButtonAction = -1;
	windowWidth = TREE_WINDOW_ROWS;
	for (;;) {
		if (rebuildTree) {
			halfWindowWidth = windowWidth / 2;
			w = *(short*) ((char*) d2_FileObjTable + 0x1ec2c);
			h = *(short*) ((char*) d2_FileObjTable + 0x1ec2e);
			memset(tabA, 0xff, sizeof tabA);
			nc = 0;
			memset(tabB, 0xff, sizeof tabB);
			nb = 0;
			memset(tabC, 0xff, sizeof tabC);
			flag = 0;
			rebuildTree = 0;
			{
				ENTITY_SLOT* er;
				ENTITY_SLOT* rec;
				int slot;
				int id;
				int k;
				char* p;

				slot = 0;
				er = rootEntity;
				tabB[2].id = er->entity_index.s16;
				rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(er->spouse_entity_id);
				if (rec) {
					if (!(er->f_1c8.s32 & 0x40000) && !(rec->f_1c8.s32 & 0x40000)) {
						flag = 1;
						tabB[3].id = rec->entity_index.s16;
					}
				}
				rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(er->f_64);
				if (rec) {
					tabA[1].id = rec->entity_index.s16;
				}
				rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(er->f_60);
				if (rec) {
					tabA[0].id = rec->entity_index.s16;
					p = ((char*) rec) + 0x68;
					idx = 3;
					for (;;) {
						if (slot >= 6) {
							break;
						}
						id = *(int*) p;
						if (id != -1) {
							if (id != er->entity_id.s32) {
								rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
								if (rec) {
									tabB[slot].id = rec->entity_index.s16;
									nb++;
									slot++;
									if (slot == 2) {
										slot = 4;
									}
								}
							}
						}
						p += 4;
						idx++;
						if (idx >= 8) {
							break;
						}
					}
				}
				p = (char*) tabC;
				for (k = 3; k < 8; k++) {
					if (nc >= 5) {
						break;
					}
					id = *(int*) (((char*) er) + 0x68 + (k - 3) * 4);
					if (id != -1) {
						rec = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
						if (rec) {
							if (rec->entity_state.u8 < 0xa) {
								*(short*) p = rec->entity_index.s16;
								nc++;
								p += 0x10;
							}
						}
					}
				}

				d2_SetForm(windowId, 1);
				d2_ClearPaintbox();
				d2_ClearWindowChildren(d2_CurrentWindowId, 1);
				posY[0] = halfWindowWidth - w;
				tabA[0].text = d2_AddElementToWindow(posY[0] - 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
				n3 = w / 2;
				t0 = posY[0] + n3;
				tabA[0].x = (t0 - 0x5a);
				tabA[0].y = 0xa;
				idx = posY[0] - 0x58;
				if (tabA[0].id != -1) {
					id = tabA[0].id & 0xffff;
					d2_AddElementToWindow(
						idx,
						0xc,
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
						d2_CurrentWindowId
					);

					*(int*) (TREE_CONTROL(tabA[0].text) + TREE_FLAGS_OFFSET) = 3;
					*(int*) (TREE_CONTROL(tabA[0].text) + TREE_OBJECT_OFFSET) =
						(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
				}
				else {
					d2_AddElementToWindow(idx, 0xc, 0x4fb, d2_CurrentWindowId);
					tabA[0].text = -1;
				}
				tabA[1].text = d2_AddElementToWindow(halfWindowWidth + 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
				tabA[1].x = (n3 + halfWindowWidth + 0x5a);
				tabA[1].y = 0xa;
				idx = halfWindowWidth + 0x5c;
				if (tabA[1].id != -1) {
					id = tabA[1].id & 0xffff;
					d2_AddElementToWindow(
						idx,
						0xc,
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
						d2_CurrentWindowId
					);

					*(int*) (TREE_CONTROL(tabA[1].text) + TREE_FLAGS_OFFSET) = 3;
					*(int*) (TREE_CONTROL(tabA[1].text) + TREE_OBJECT_OFFSET) =
						(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
				}
				else {
					d2_AddElementToWindow(idx, 0xc, 0x4fb, d2_CurrentWindowId);
					tabA[1].text = -1;
				}

				if (flag) {
					tabB[2].text = d2_AddElementToWindow(posY[0] - 0x10, 0x96, 0x5db, d2_CurrentWindowId);
					tabB[2].x = (t0 - 0x10);
					tabB[2].y = 0x96;
					idx = posY[0] - 0xe;
					if (tabB[2].id != -1) {
						id = tabB[2].id & 0xffff;
						d2_AddElementToWindow(
							idx,
							0x98,
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
							d2_CurrentWindowId
						);
						*(int*) (TREE_CONTROL(tabB[2].text) + TREE_FLAGS_OFFSET) = 3;
						*(int*) (TREE_CONTROL(tabB[2].text) + TREE_OBJECT_OFFSET) =
							(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
					}
					else {
						d2_AddElementToWindow(idx, 0x98, 0x4fb, d2_CurrentWindowId);
						tabB[2].text = -1;
					}
					tabB[3].text = d2_AddElementToWindow(halfWindowWidth + 0x10, 0x96, 0x5db, d2_CurrentWindowId);
					tabB[3].x = (n3 + halfWindowWidth + 0x10);
					tabB[3].y = 0x96;
					idx = halfWindowWidth + 0x12;
					if (tabB[3].id != -1) {
						id = tabB[3].id & 0xffff;
						d2_AddElementToWindow(
							idx,
							0x98,
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
							d2_CurrentWindowId
						);
						*(int*) (TREE_CONTROL(tabB[3].text) + TREE_FLAGS_OFFSET) = 3;
						*(int*) (TREE_CONTROL(tabB[3].text) + TREE_OBJECT_OFFSET) =
							(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
					}
					else {
						d2_AddElementToWindow(idx, 0x98, 0x4fb, d2_CurrentWindowId);
						tabB[3].text = -1;
					}
				}
				else {
					idx = halfWindowWidth - n3;
					tabB[2].text = d2_AddElementToWindow(idx, 0x96, 0x5db, d2_CurrentWindowId);
					tabB[2].x = halfWindowWidth;
					tabB[2].y = 0x96;
					idx += 2;
					if (tabB[2].id != -1) {
						id = tabB[2].id & 0xffff;
						d2_AddElementToWindow(
							idx,
							0x98,
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
							d2_CurrentWindowId
						);
						*(int*) (TREE_CONTROL(tabB[2].text) + TREE_FLAGS_OFFSET) = 3;
						*(int*) (TREE_CONTROL(tabB[2].text) + TREE_OBJECT_OFFSET) =
							(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
					}
					else {
						d2_AddElementToWindow(idx, 0x98, 0x4fb, d2_CurrentWindowId);
						tabB[2].text = -1;
					}
				}

				if (nb) {
					nb = windowWidth / 5;
					posX[0] = nb + 0x10;
					t0 = (windowWidth * 4) / 5;
					posX[1] = t0 - w - 0x10;
					{
						char* p;
						int k;
						int* px;

						idx = 2;
						p = (char*) tabB;
						for (k = 0; k < 2; k++) {
							if (*(short*) p == -1) {
								break;
							}
							*(int*) (p + 4) = d2_AddElementToWindow(posX[k], 0x96, 0x5db, d2_CurrentWindowId);
							*(short*) (p + 0xa) = 0x96;
							*(short*) (p + 8) = (posX[k] + n3);
							id = *(short*) p & 0xffff;
							d2_AddElementToWindow(
								posX[k] + 2,
								0x98,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
							p += 0x10;
						}
						posX[0] = nb - w - 0x10;
						posX[1] = t0 + 0x10;
						px = posX;
						p = (char*) &tabB[4];
						for (k = 4; k < 6; k++) {
							if (*(short*) p == -1) {
								break;
							}
							*(int*) (p + 4) = d2_AddElementToWindow(*px, 0x96, 0x5db, d2_CurrentWindowId);
							*(short*) (p + 0xa) = 0x96;
							*(short*) (p + 8) = (*px + n3);
							id = *(short*) p & 0xffff;
							d2_AddElementToWindow(
								*px + 2,
								0x98,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
							px++;
							p += 0x10;
						}
					}
				}

				t0 = (*((int*) (&tabB[2].y))) & 0xffff;
				posY[1] = (((int) t0 - h - 0xa) / 2) + h + 0xa;
				{
					char* p;
					int k;

					p = (char*) &tabA[0].x;
					for (k = 0; k < 2; k++) {
						d2_DrawLine(
							*(unsigned short*) p,
							*(unsigned short*) (p + 2) + h + 5,
							*(unsigned short*) p,
							posY[1],
							0x10,
							0x10,
							0x10
						);
						p += 0x10;
					}
				}
				idx = *(int*) (&tabA[1].x) & 0xffff;
				nb = *(int*) (&tabA[0].x) & 0xffff;
				{
					char* p;
					int k;

					p = (char*) tabB;
					for (k = 0; k < 6; k++) {
						if (*(short*) p != -1 && k != 3) {
							d2_DrawLine(
								*(unsigned short*) (p + 8),
								*(unsigned short*) (p + 0xa) + h + 5,
								*(unsigned short*) (p + 8),
								posY[1],
								0x10,
								0x10,
								0x10
							);
							if (*(unsigned short*) (p + 8) < nb) {
								nb = *(unsigned short*) (p + 8);
							}
							if (*(unsigned short*) (p + 8) > idx) {
								idx = *(unsigned short*) (p + 8);
							}
						}
						p += 0x10;
					}
				}
				if (nb != idx) {
					idx++;
				}
				d2_DrawLine(nb, posY[1], idx, posY[1], 0x10, 0x10, 0x10);
				tabC[0].y = 0x122;
				if (nc) {
					char* p;
					int k;

					if (nc & 1) {
						posC[0] = halfWindowWidth - n3;
						posC[1] = posC[0] - w - 0x28;
						posC[2] = posC[0] + w + 0x28;
						posC[3] = posC[1] - w - 0x28;
						posC[4] = posC[2] + w + 0x28;
						p = (char*) tabC;
						for (k = 0; k < 5; k++) {
							if (*(short*) p == -1) {
								break;
							}
							*(int*) (p + 4) = d2_AddElementToWindow(posC[k], 0x122, 0x5db, d2_CurrentWindowId);
							*(short*) (p + 0xa) = 0x122;
							*(short*) (p + 8) = (posC[k] + n3);
							id = *(short*) p & 0xffff;
							d2_AddElementToWindow(
								posC[k] + 2,
								0x124,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
							p += 0x10;
						}
					}
					else {
						posB[0] = posY[0] - 0x14;
						posB[1] = halfWindowWidth + 0x14;
						posB[2] = posB[0] - w - 0x28;
						posB[3] = posB[1] + w + 0x28;
						p = (char*) tabC;
						for (k = 0; k < 4; k++) {
							if (*(short*) p == -1) {
								break;
							}
							*(int*) (p + 4) = d2_AddElementToWindow(posB[k], 0x122, 0x5db, d2_CurrentWindowId);
							*(short*) (p + 0xa) = 0x122;
							*(short*) (p + 8) = (posB[k] + n3);
							id = *(short*) p & 0xffff;
							d2_AddElementToWindow(
								posB[k] + 2,
								0x124,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[id]));
							p += 0x10;
						}
					}
				}
				{
					char* p;
					int k;

					nb = *(&tabB[2].x) & 0xffff;
					idx = nb;
					posY[0] = idx;
					if (flag) {
						idx = *(&tabB[3].x) & 0xffff;
						p = (char*) &tabB[2].x;
						for (k = 0; k < 2; k++) {
							d2_DrawLine(
								*(short*) p,
								*(short*) (p + 2) + h + 5,
								*(short*) p,
								(((*(&tabC[0].y) & 0xffff) - t0 - h) / 2) + t0 + h,
								0x10,
								0x10,
								0x10
							);
							p += 0x10;
						}
						d2_DrawLine(
							nb,
							(((*(&tabC[0].y) & 0xffff) - t0 - h) / 2) + t0 + h,
							idx + 1,
							(((*(&tabC[0].y) & 0xffff) - t0 - h) / 2) + t0 + h,
							0x10,
							0x10,
							0x10
						);
					}
					p = (char*) &tabC[0].x;
					for (k = 0; k < 5; k++, p += 0x10) {
						if (*(short*) (p - 8) == -1) {
							continue;
						}
						d2_DrawLine(
							*(short*) p,
							*(short*) (p + 2) + h + 5,
							*(short*) p,
							(((*(&tabC[0].y) & 0xffff) - t0 - h) / 2) + t0 + h,
							0x10,
							0x10,
							0x10
						);
						if (*(unsigned short*) p < nb) {
							nb = *(unsigned short*) p;
						}
						if (*(unsigned short*) p > idx) {
							idx = *(unsigned short*) p;
						}
					}
					if (nc) {
						d2_DrawLine(
							nb,
							(((*(&tabC[0].y) & 0xffff) - t0 - h) / 2) + t0 + h,
							nb + 1,
							(((*(&tabC[0].y) & 0xffff) - t0 - h) / 2) + t0 + h,
							0x10,
							0x10,
							0x10
						);
						if (!flag) {
							d2_DrawLine(
								posY[0],
								t0 + h + 5,
								posY[0],
								(((*(&tabC[0].y) & 0xffff) - t0 - h) / 2) + t0 + h,
								0x10,
								0x10,
								0x10
							);
						}
					}
				}

				{
					char* p;
					int k;

					p = (char*) tabB;
					for (k = 6; k; k--, p += 0x10) {
						if (*(short*) p == -1) {
							continue;
						}
						*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_ENABLED_OFFSET) =
							(((unsigned char) treeDisplayFlags & 1) && !((unsigned char) treeDisplayFlags & 0xc)) ||
									((unsigned char) treeDisplayFlags & 0x10)
								? 1
								: 0;
						io_FormatTextBuffer(
							buf + 0x100,
							TREE_ADDRESS(0x6ac96c, 0x6564b4, 0x62d1fc),
							*(unsigned short*) p
						);
						nb = *(unsigned short*) (p + 8);
						t0 = *(unsigned short*) (p + 0xa);
						d2_ShowCenteredText(buf + 0x100, nb, t0 + halfWindowWidth + 3, 0x50, 0x56);
						if (*(short*) p == rootEntity->entity_index.s16) {
							d2_AddElementToWindow(nb - n3 - 0xa, t0 - 0xa, rootEntity->f_54, d2_CurrentWindowId);
						}
					}
					p = (char*) tabA;
					for (k = 2; k; k--, p += 0x10) {
						if (*(short*) p == -1) {
							continue;
						}
						if ((unsigned char) treeDisplayFlags & 0xc) {
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_ENABLED_OFFSET) = 0;
						}
						else {
							*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_ENABLED_OFFSET) = 1;
						}
						io_FormatTextBuffer(buf, TREE_ADDRESS(0x6ac96c, 0x6564b4, 0x62d1fc), *(unsigned short*) p);
						nb = *(unsigned short*) (p + 8);
						t0 = *(unsigned short*) (p + 0xa);
						d2_ShowCenteredText(buf, nb, t0 + halfWindowWidth + 3, 0x50, 0x56);
						if (*(short*) p == rootEntity->entity_index.s16) {
							d2_AddElementToWindow(nb - n3 - 0xa, t0 - 0xa, rootEntity->f_54, d2_CurrentWindowId);
						}
					}
					p = (char*) tabC;
					for (k = 5; k; k--, p += 0x10) {
						if (*(short*) p == -1) {
							continue;
						}
						*(int*) (TREE_CONTROL(*(int*) (p + 4)) + TREE_ENABLED_OFFSET) =
							(((unsigned char) treeDisplayFlags & 1) && !((unsigned char) treeDisplayFlags & 0xc)) ||
									((unsigned char) treeDisplayFlags & 2) && ((unsigned char) treeDisplayFlags & 8) &&
										*(unsigned short*) (((char*) &(
																(ENTITY_RECORD*) gm_EntitySlotTable
															)[(*(short*) p & 0xffff)]) +
															0xa) > 0xa
								? 1
								: 0;
						io_FormatTextBuffer(
							buf + 0x200,
							TREE_ADDRESS(0x6ac96c, 0x6564b4, 0x62d1fc),
							*(unsigned short*) p
						);
						nb = *(unsigned short*) (p + 8);
						t0 = *(unsigned short*) (p + 0xa);
						d2_ShowCenteredText(buf + 0x200, nb, t0 + halfWindowWidth + 3, 0x50, 0x56);
						if (*(short*) p == rootEntity->entity_index.s16) {
							d2_AddElementToWindow(nb - n3 - 0xa, t0 - 0xa, rootEntity->f_54, d2_CurrentWindowId);
						}
					}
				}
			}
		}
		if (io_RightButtonReleased != 0 && !((unsigned char) treeDisplayFlags & 8)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			int rec;
			int hid;
			char* q;
			int k;

			rec = 0;
			hid = -1;
			q = (char*) &tabB[0].text;
			for (k = 0; k < 6; k++, q += 0x10) {
				if (d2_CurrentElementId == *(int*) q) {
					hid = k;
					rec = gm_LookupEntityRecordById(
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(tabB[k].id & 0xffff)]) + 4)
					);
					break;
				}
			}
			q = (char*) &tabA[0].text;
			for (k = 0; k < 2 && hid == -1; k++, q += 0x10) {
				if (d2_CurrentElementId == *(int*) q) {
					hid = k;
					rec = gm_LookupEntityRecordById(
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(tabA[k].id & 0xffff)]) + 4)
					);
					break;
				}
			}
			q = (char*) &tabC[0].text;
			for (k = 0; k < 5 && hid == -1; k++, q += 0x10) {
				if (d2_CurrentElementId == *(int*) q) {
					rec = gm_LookupEntityRecordById(
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(tabC[k].id & 0xffff)]) + 4)
					);
					break;
				}
			}
			if (rec) {
				d2_SetFormVisibility(windowId, 0);
				if ((unsigned char) treeDisplayFlags & 0x10) {
					d2_ShowSpielerInfoDialog((void*) rec, 0);
				}
				else if ((unsigned char) treeDisplayFlags & 8) {
					if (rootEntity != rec) {
						d2_ShowSpielerInfoDialog((void*) rec, 1);
					}
					else {
						d2_ShowSpielerInfoDialog((void*) rec, 0);
					}
				}
				d2_SetFormVisibility(windowId, 1);
			}
			else {
				rebuildTree = 1;
			}
		}
		if (!main_RunFrameLoop((void*) d2_RunStammbaumDialog, frameLoopFlags)) {
			break;
		}
	}
	d2_DestroyForm(windowId);
	d2_DispatchTutorialInput(6, 0, 1, 0);
}

#undef TREE_ADDRESS
#if defined(REBREW_GOLDDETL)
#undef d2_Controls
#undef io_RightButtonReleased
#undef d2_CurrentElementId
#undef d2_WindowMetricsView
#endif
