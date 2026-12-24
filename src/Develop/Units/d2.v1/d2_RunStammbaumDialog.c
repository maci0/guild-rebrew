#if defined(REBREW_GOLD)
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
 * Native order: the record tables hold (entity_id_tmp, -1, text, x, y, 0) entries. The
 * child walk fills gen_mitte by slot_i 0/1 then 4/5, gen_eltern holds the two parents and
 * gen_kinder the records whose +2 byte is below 0xa. The last three passes print
 * the labels and the visibility bit comes from the baum_anzeige_flags ehe_flag bits.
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
#include "Develop/Units/d2.v1/d2_gui_control.h"
int d2_AddElementToWindow(D2_COORD, D2_COORD, int, int);
void d2_DrawLine(int, int, int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void d2_ShowCenteredText(char*, int, int, int, int);
void d2_SetFormVisibility(int, int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

typedef struct TreeRec {
	short entity_id_tmp; /* +0 */
	short f2;            /* +2 */
	int text;            /* +4 */
	short x;             /* +8 */
	short y;             /* +10 */
	int f12;             /* +12 */
} TreeRec;

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define TREE_CONTROL(entity_id_tmp) ((char*) &d2_Controls[(entity_id_tmp)])
#define TREE_FLAGS_OFFSET 0x1c0
#define TREE_OBJECT_OFFSET 0x2e8
#define TREE_ENABLED_OFFSET 0x4c
#define TREE_WINDOW_ROWS (d2_Windows[d2_CurrentWindowId].width)
#else
#define TREE_CONTROL(entity_id_tmp) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(entity_id_tmp)])
#define TREE_FLAGS_OFFSET 0x1d0
#define TREE_OBJECT_OFFSET 0x2f0
#define TREE_ENABLED_OFFSET 0x5c
#define TREE_WINDOW_ROWS (*(int*) ((char*) d2_WindowMetricsView + d2_CurrentWindowId * 0x3cc))
#endif

/* TL0x5d0660 / DE0x5b1ec0 native operand views; no storage is allocated. */
#if defined(REBREW_GOLDDETL)
#define d2_WindowMetricsView ((s_1015f4c*) ((char*) d2_Windows + 0xc))
#define TREE_ADDRESS(tl, de, gold) (de)
#elif defined(REBREW_GOLD)
#define TREE_ADDRESS(tl, de, gold) (gold)
#else
#define TREE_ADDRESS(tl, de, gold) (tl)
#endif

void d2_RunStammbaumDialog(int wurzel_entity_id, int baum_anzeige_flags, int titel_text_token, int frame_loop_flags)
{
	char text_buf[768];
	TreeRec gen_kinder[5];
	TreeRec gen_mitte[6];
	int pos_kinder[5];
	int pos_mitte[4];
	TreeRec gen_eltern[2];
	int fenster_breite;
	int pos_y[2];
	int fenster_id;
	int baum_neu;
	int pos_x[2];
	int ehe_flag;
	int halbe_fenster_breite;
	int kinder_zahl;
	int bild_breite;
	ENTITY_SLOT* wurzel;
	int bild_hoehe;
	int kinder_zahl_cap;
	int mitte_zahl;
	int eintrag_i;
	int zeitstempel;

	if (!d2_TutorialAllowsFlag(1)) {
		return;
	}
	d2_DispatchTutorialInput(6, 0, 0, 0);
	wurzel = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel_entity_id);
	if (!wurzel) {
		return;
	}
	fenster_id = (int) d2_LoadForm(0, 0, "Special\\Stammbaum");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(fenster_id);
	d2_SetForm(fenster_id, 2);
	if (titel_text_token) {
		io_AppendText((char*) (titel_text_token));
	}
	else {
		io_AppendText((char*) (0x9f));
	}
	d2_SetForm(fenster_id, 1);
	baum_neu = 1;
	d2_DialogButtonAction = -1;
	fenster_breite = TREE_WINDOW_ROWS;
	for (;;) {
		if (baum_neu) {
			halbe_fenster_breite = fenster_breite / 2;
			bild_breite = *(short*) ((char*) d2_FileObjTable + 0x1ec2c);
			bild_hoehe = *(short*) ((char*) d2_FileObjTable + 0x1ec2e);
			memset(gen_eltern, 0xff, sizeof gen_eltern);
			kinder_zahl = 0;
			memset(gen_mitte, 0xff, sizeof gen_mitte);
			ehe_flag = 0;
			memset(gen_kinder, 0xff, sizeof gen_kinder);
			mitte_zahl = 0;
			baum_neu = 0;
			{
				ENTITY_SLOT* aktuell;
				ENTITY_SLOT* verwandter;
				int slot_i;
				int entity_id_tmp;
				int kind_i;
				char* zeiger;

				slot_i = 0;
				aktuell = wurzel;
				gen_mitte[2].entity_id_tmp = aktuell->entity_index.s16;
				verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(aktuell->spouse_entity_id);
				if (verwandter) {
					if (!(aktuell->f_1c8.s32 & 0x40000) && !(verwandter->f_1c8.s32 & 0x40000)) {
						ehe_flag = 1;
						gen_mitte[3].entity_id_tmp = verwandter->entity_index.s16;
					}
				}
				verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(aktuell->f_64);
				if (verwandter) {
					gen_eltern[1].entity_id_tmp = verwandter->entity_index.s16;
				}
				verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(aktuell->f_60);
				if (verwandter) {
					gen_eltern[0].entity_id_tmp = verwandter->entity_index.s16;
					eintrag_i = 3;
					zeiger = ((char*) verwandter) + 0x68;
					for (;;) {
						if (slot_i >= 6) {
							break;
						}
						entity_id_tmp = *(int*) zeiger;
						if (entity_id_tmp != -1) {
							if (entity_id_tmp != aktuell->entity_id.s32) {
								verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(entity_id_tmp);
								if (verwandter) {
									gen_mitte[slot_i].entity_id_tmp = verwandter->entity_index.s16;
									slot_i++;
									mitte_zahl++;
									if (slot_i == 2) {
										slot_i = 4;
									}
								}
							}
						}
						zeiger += 4;
						eintrag_i++;
						if (eintrag_i >= 8) {
							break;
						}
					}
				}
				zeiger = (char*) gen_kinder;
				for (kind_i = 3; kind_i < 8; kind_i++) {
					if (kinder_zahl >= 5) {
						break;
					}
					entity_id_tmp = *(int*) (((char*) aktuell) + 0x68 + (kind_i - 3) * 4);
					if (entity_id_tmp != -1) {
						verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(entity_id_tmp);
						if (verwandter) {
							if (verwandter->entity_state.u8 < 0xa) {
								*(short*) zeiger = verwandter->entity_index.s16;
								kinder_zahl++;
								zeiger += 0x10;
							}
						}
					}
				}

				d2_SetForm(fenster_id, 1);
				d2_ClearPaintbox();
				d2_ClearWindowChildren(d2_CurrentWindowId, 1);
				pos_y[0] = halbe_fenster_breite - bild_breite;
				gen_eltern[0].text = d2_AddElementToWindow(pos_y[0] - 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
				kinder_zahl_cap = bild_breite / 2;
				zeitstempel = pos_y[0] + kinder_zahl_cap;
				gen_eltern[0].x = (zeitstempel - 0x5a);
				gen_eltern[0].y = 0xa;
				eintrag_i = pos_y[0] - 0x58;
				if (gen_eltern[0].entity_id_tmp != -1) {
					entity_id_tmp = gen_eltern[0].entity_id_tmp & 0xffff;
					d2_AddElementToWindow(
						eintrag_i,
						0xc,
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
						d2_CurrentWindowId
					);

					*(int*) (TREE_CONTROL(gen_eltern[0].text) + TREE_FLAGS_OFFSET) = 3;
					*(int*) (TREE_CONTROL(gen_eltern[0].text) + TREE_OBJECT_OFFSET) =
						(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
				}
				else {
					d2_AddElementToWindow(eintrag_i, 0xc, 0x4fb, d2_CurrentWindowId);
					gen_eltern[0].text = -1;
				}
				gen_eltern[1].text = d2_AddElementToWindow(halbe_fenster_breite + 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
				gen_eltern[1].x = (kinder_zahl_cap + halbe_fenster_breite + 0x5a);
				gen_eltern[1].y = 0xa;
				eintrag_i = halbe_fenster_breite + 0x5c;
				if (gen_eltern[1].entity_id_tmp != -1) {
					entity_id_tmp = gen_eltern[1].entity_id_tmp & 0xffff;
					d2_AddElementToWindow(
						eintrag_i,
						0xc,
						*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
						d2_CurrentWindowId
					);

					*(int*) (TREE_CONTROL(gen_eltern[1].text) + TREE_FLAGS_OFFSET) = 3;
					*(int*) (TREE_CONTROL(gen_eltern[1].text) + TREE_OBJECT_OFFSET) =
						(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
				}
				else {
					d2_AddElementToWindow(eintrag_i, 0xc, 0x4fb, d2_CurrentWindowId);
					gen_eltern[1].text = -1;
				}

				if (ehe_flag) {
					gen_mitte[2].text = d2_AddElementToWindow(pos_y[0] - 0x10, 0x96, 0x5db, d2_CurrentWindowId);
					gen_mitte[2].x = (zeitstempel - 0x10);
					gen_mitte[2].y = 0x96;
					eintrag_i = pos_y[0] - 0xe;
					if (gen_mitte[2].entity_id_tmp != -1) {
						entity_id_tmp = gen_mitte[2].entity_id_tmp & 0xffff;
						d2_AddElementToWindow(
							eintrag_i,
							0x98,
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
							d2_CurrentWindowId
						);
						*(int*) (TREE_CONTROL(gen_mitte[2].text) + TREE_FLAGS_OFFSET) = 3;
						*(int*) (TREE_CONTROL(gen_mitte[2].text) + TREE_OBJECT_OFFSET) =
							(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
					}
					else {
						d2_AddElementToWindow(eintrag_i, 0x98, 0x4fb, d2_CurrentWindowId);
						gen_mitte[2].text = -1;
					}
					gen_mitte[3].text =
						d2_AddElementToWindow(halbe_fenster_breite + 0x10, 0x96, 0x5db, d2_CurrentWindowId);
					gen_mitte[3].x = (kinder_zahl_cap + halbe_fenster_breite + 0x10);
					gen_mitte[3].y = 0x96;
					eintrag_i = halbe_fenster_breite + 0x12;
					if (gen_mitte[3].entity_id_tmp != -1) {
						entity_id_tmp = gen_mitte[3].entity_id_tmp & 0xffff;
						d2_AddElementToWindow(
							eintrag_i,
							0x98,
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
							d2_CurrentWindowId
						);
						*(int*) (TREE_CONTROL(gen_mitte[3].text) + TREE_FLAGS_OFFSET) = 3;
						*(int*) (TREE_CONTROL(gen_mitte[3].text) + TREE_OBJECT_OFFSET) =
							(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
					}
					else {
						d2_AddElementToWindow(eintrag_i, 0x98, 0x4fb, d2_CurrentWindowId);
						gen_mitte[3].text = -1;
					}
				}
				else {
					eintrag_i = halbe_fenster_breite - kinder_zahl_cap;
					gen_mitte[2].text = d2_AddElementToWindow(eintrag_i, 0x96, 0x5db, d2_CurrentWindowId);
					gen_mitte[2].x = halbe_fenster_breite;
					gen_mitte[2].y = 0x96;
					eintrag_i += 2;
					if (gen_mitte[2].entity_id_tmp != -1) {
						entity_id_tmp = gen_mitte[2].entity_id_tmp & 0xffff;
						d2_AddElementToWindow(
							eintrag_i,
							0x98,
							*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
							d2_CurrentWindowId
						);
						*(int*) (TREE_CONTROL(gen_mitte[2].text) + TREE_FLAGS_OFFSET) = 3;
						*(int*) (TREE_CONTROL(gen_mitte[2].text) + TREE_OBJECT_OFFSET) =
							(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
					}
					else {
						d2_AddElementToWindow(eintrag_i, 0x98, 0x4fb, d2_CurrentWindowId);
						gen_mitte[2].text = -1;
					}
				}

				if (mitte_zahl) {
					mitte_zahl = fenster_breite / 5;
					pos_x[0] = mitte_zahl + 0x10;
					zeitstempel = (fenster_breite * 4) / 5;
					pos_x[1] = zeitstempel - bild_breite - 0x10;
					{
						char* zeiger;
						int kind_i;
						int* px;

						eintrag_i = 2;
						zeiger = (char*) gen_mitte;
						for (kind_i = 0; kind_i < 2; kind_i++) {
							if (*(unsigned short*) zeiger == 0xffff) {
								break;
							}
							*(int*) (zeiger + 4) =
								d2_AddElementToWindow(pos_x[kind_i], 0x96, 0x5db, d2_CurrentWindowId);
							*(short*) (zeiger + 0xa) = 0x96;
							*(short*) (zeiger + 8) = (pos_x[kind_i] + kinder_zahl_cap);
							entity_id_tmp = *(short*) zeiger & 0xffff;
							d2_AddElementToWindow(
								pos_x[kind_i] + 2,
								0x98,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
							zeiger += 0x10;
						}
						pos_x[0] = mitte_zahl - bild_breite - 0x10;
						pos_x[1] = zeitstempel + 0x10;
						kind_i = 4;
						px = pos_x;
						zeiger = (char*) &gen_mitte[4];
						for (; kind_i < 6; kind_i++) {
							if (*(unsigned short*) zeiger == 0xffff) {
								break;
							}
							*(int*) (zeiger + 4) = d2_AddElementToWindow(*px, 0x96, 0x5db, d2_CurrentWindowId);
							*(short*) (zeiger + 0xa) = 0x96;
							*(short*) (zeiger + 8) = (*px + kinder_zahl_cap);
							entity_id_tmp = *(short*) zeiger & 0xffff;
							d2_AddElementToWindow(
								*px + 2,
								0x98,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
							px++;
							zeiger += 0x10;
						}
					}
				}

				zeitstempel = (*((int*) (&gen_mitte[2].y))) & 0xffff;
				pos_y[1] = (((int) zeitstempel - bild_hoehe - 0xa) / 2) + bild_hoehe + 0xa;
				{
					char* zeiger;
					int kind_i;

					zeiger = (char*) &gen_eltern[0].x;
					for (kind_i = 0; kind_i < 2; kind_i++) {
						d2_DrawLine(
							*(unsigned short*) zeiger,
							*(unsigned short*) (zeiger + 2) + bild_hoehe + 5,
							*(unsigned short*) zeiger,
							pos_y[1],
							0x10,
							0x10,
							0x10
						);
						zeiger += 0x10;
					}
				}
				mitte_zahl = *(int*) (&gen_eltern[0].x) & 0xffff;
				eintrag_i = *(int*) (&gen_eltern[1].x) & 0xffff;
				{
					char* zeiger;
					int kind_i;

					zeiger = (char*) gen_mitte;
					for (kind_i = 0; kind_i < 6; kind_i++) {
						if (*(unsigned short*) zeiger != 0xffff && kind_i != 3) {
							d2_DrawLine(
								*(unsigned short*) (zeiger + 8),
								*(unsigned short*) (zeiger + 0xa),
								*(unsigned short*) (zeiger + 8),
								pos_y[1],
								0x10,
								0x10,
								0x10
							);
							if (*(unsigned short*) (zeiger + 8) < mitte_zahl) {
								mitte_zahl = *(unsigned short*) (zeiger + 8);
							}
							if (*(unsigned short*) (zeiger + 8) > eintrag_i) {
								eintrag_i = *(unsigned short*) (zeiger + 8);
							}
						}
						zeiger += 0x10;
					}
				}
				if (mitte_zahl != eintrag_i) {
					eintrag_i++;
				}
				d2_DrawLine(mitte_zahl, pos_y[1], eintrag_i, pos_y[1], 0x10, 0x10, 0x10);
				gen_kinder[0].y = 0x122;
				if (kinder_zahl) {
					char* zeiger;
					int kind_i;

					if (kinder_zahl & 1) {
						pos_kinder[0] = halbe_fenster_breite - kinder_zahl_cap;
						pos_kinder[2] = pos_kinder[0] + bild_breite + 0x28;
						pos_kinder[1] = pos_kinder[0] - bild_breite - 0x28;
						pos_kinder[3] = pos_kinder[1] - bild_breite - 0x28;
						pos_kinder[4] = pos_kinder[2] + bild_breite + 0x28;
						zeiger = (char*) gen_kinder;
						for (kind_i = 0; kind_i < 5; kind_i++) {
							if (*(unsigned short*) zeiger == 0xffff) {
								break;
							}
							*(int*) (zeiger + 4) =
								d2_AddElementToWindow(pos_kinder[kind_i], 0x122, 0x5db, d2_CurrentWindowId);
							*(short*) (zeiger + 0xa) = 0x122;
							*(short*) (zeiger + 8) = (pos_kinder[kind_i] + kinder_zahl_cap);
							entity_id_tmp = *(short*) zeiger & 0xffff;
							d2_AddElementToWindow(
								pos_kinder[kind_i] + 2,
								0x124,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
							zeiger += 0x10;
						}
					}
					else {
						pos_mitte[0] = pos_y[0] - 0x14;
						pos_mitte[1] = halbe_fenster_breite + 0x14;
						pos_mitte[2] = pos_mitte[0] - bild_breite - 0x28;
						pos_mitte[3] = pos_mitte[1] + bild_breite + 0x28;
						zeiger = (char*) gen_kinder;
						for (kind_i = 0; kind_i < 4; kind_i++) {
							if (*(short*) zeiger == -1) {
								break;
							}
							*(int*) (zeiger + 4) =
								d2_AddElementToWindow(pos_mitte[kind_i], 0x122, 0x5db, d2_CurrentWindowId);
							*(short*) (zeiger + 0xa) = 0x122;
							*(short*) (zeiger + 8) = (pos_mitte[kind_i] + kinder_zahl_cap);
							entity_id_tmp = *(short*) zeiger & 0xffff;
							d2_AddElementToWindow(
								pos_mitte[kind_i] + 2,
								0x124,
								*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]) + 0x18c),
								d2_CurrentWindowId
							);
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_FLAGS_OFFSET) = 3;
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_OBJECT_OFFSET) =
								(int) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entity_id_tmp]));
							zeiger += 0x10;
						}
					}
				}
				{
					char* zeiger;
					int kind_i;

					mitte_zahl = *(&gen_mitte[2].x) & 0xffff;
					eintrag_i = mitte_zahl;
					pos_y[0] = eintrag_i;
					if (ehe_flag) {
						eintrag_i = *(&gen_mitte[3].x) & 0xffff;
						zeiger = (char*) &gen_mitte[2].x;
						for (kind_i = 0; kind_i < 2; kind_i++) {
							d2_DrawLine(
								*(unsigned short*) zeiger,
								*(unsigned short*) (zeiger + 2) + bild_hoehe + 5,
								*(unsigned short*) zeiger,
								(((*(&gen_kinder[0].y) & 0xffff) - zeitstempel - bild_hoehe) / 2) + zeitstempel +
									bild_hoehe,
								0x10,
								0x10,
								0x10
							);
							zeiger += 0x10;
						}
						d2_DrawLine(
							mitte_zahl,
							(((*(&gen_kinder[0].y) & 0xffff) - zeitstempel - bild_hoehe) / 2) + zeitstempel +
								bild_hoehe,
							eintrag_i + 1,
							(((*(&gen_kinder[0].y) & 0xffff) - zeitstempel - bild_hoehe) / 2) + zeitstempel +
								bild_hoehe,
							0x10,
							0x10,
							0x10
						);
					}
					zeiger = (char*) &gen_kinder[0].x;
					for (kind_i = 0; kind_i < 5; kind_i++, zeiger += 0x10) {
						if (*(unsigned short*) (zeiger - 8) == 0xffff) {
							continue;
						}
						d2_DrawLine(
							*(unsigned short*) zeiger,
							*(unsigned short*) (zeiger + 2),
							*(unsigned short*) zeiger,
							(((*(&gen_kinder[0].y) & 0xffff) - zeitstempel - bild_hoehe) / 2) + zeitstempel +
								bild_hoehe,
							0x10,
							0x10,
							0x10
						);
						if (*(unsigned short*) zeiger < mitte_zahl) {
							mitte_zahl = *(unsigned short*) zeiger;
						}
						if (*(unsigned short*) zeiger > eintrag_i) {
							eintrag_i = *(unsigned short*) zeiger;
						}
					}
					if (kinder_zahl) {
						d2_DrawLine(
							mitte_zahl,
							(((*(&gen_kinder[0].y) & 0xffff) - zeitstempel - bild_hoehe) / 2) + zeitstempel +
								bild_hoehe,
							eintrag_i + 1,
							(((*(&gen_kinder[0].y) & 0xffff) - zeitstempel - bild_hoehe) / 2) + zeitstempel +
								bild_hoehe,
							0x10,
							0x10,
							0x10
						);
						if (!ehe_flag) {
							d2_DrawLine(
								pos_y[0],
								zeitstempel + bild_hoehe + 5,
								pos_y[0],
								(((*(&gen_kinder[0].y) & 0xffff) - zeitstempel - bild_hoehe) / 2) + zeitstempel +
									bild_hoehe,
								0x10,
								0x10,
								0x10
							);
						}
					}
				}

				{
					char* zeiger;
					int kind_i;

					zeiger = (char*) gen_mitte;
					for (kind_i = 6; kind_i; kind_i--, zeiger += 0x10) {
						if (*(short*) zeiger == -1) {
							continue;
						}
						*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_ENABLED_OFFSET) =
							(((unsigned char) baum_anzeige_flags & 1) && !((unsigned char) baum_anzeige_flags & 0xc)) ||
									((unsigned char) baum_anzeige_flags & 0x10)
								? 1
								: 0;
						io_FormatTextBuffer(text_buf + 0x100, ((int) "%1N7"), *(unsigned short*) zeiger);
						mitte_zahl = *(unsigned short*) (zeiger + 8);
						zeitstempel = *(unsigned short*) (zeiger + 0xa);
						d2_ShowCenteredText(text_buf + 0x100, mitte_zahl, zeitstempel + bild_hoehe + 3, 0x50, 0x56);
						if (*(short*) zeiger == wurzel->entity_index.s16) {
							d2_AddElementToWindow(
								mitte_zahl - kinder_zahl_cap - 0xa,
								zeitstempel - 0xa,
								wurzel->f_54,
								d2_CurrentWindowId
							);
						}
					}
					zeiger = (char*) gen_eltern;
					for (kind_i = 2; kind_i; kind_i--, zeiger += 0x10) {
						char text_buf[768];
						if (*(short*) zeiger == -1) {
							continue;
						}
						if ((unsigned char) baum_anzeige_flags & 0xc) {
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_ENABLED_OFFSET) = 0;
						}
						else {
							*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_ENABLED_OFFSET) = 1;
						}
						io_FormatTextBuffer(text_buf, ((int) "%1N7"), *(unsigned short*) zeiger);
						mitte_zahl = *(unsigned short*) (zeiger + 8);
						zeitstempel = *(unsigned short*) (zeiger + 0xa);
						d2_ShowCenteredText(text_buf, mitte_zahl, zeitstempel + bild_hoehe + 3, 0x50, 0x56);
						if (*(short*) zeiger == wurzel->entity_index.s16) {
							d2_AddElementToWindow(
								mitte_zahl - kinder_zahl_cap - 0xa,
								zeitstempel - 0xa,
								wurzel->f_54,
								d2_CurrentWindowId
							);
						}
					}
					zeiger = (char*) gen_kinder;
					for (kind_i = 5; kind_i; kind_i--, zeiger += 0x10) {
						char text_buf[768];
						if (*(short*) zeiger == -1) {
							continue;
						}
						*(int*) (TREE_CONTROL(*(int*) (zeiger + 4)) + TREE_ENABLED_OFFSET) =
							(((unsigned char) baum_anzeige_flags & 1) && !((unsigned char) baum_anzeige_flags & 0xc)) ||
									((unsigned char) baum_anzeige_flags & 2) &&
										((unsigned char) baum_anzeige_flags & 8) &&
										*(unsigned short*) (((char*) &(
																(ENTITY_RECORD*) gm_EntitySlotTable
															)[(*(short*) zeiger & 0xffff)]) +
															0xa) > 0xa
								? 1
								: 0;
						io_FormatTextBuffer(text_buf + 0x200, ((int) "%1N7"), *(unsigned short*) zeiger);
						mitte_zahl = *(unsigned short*) (zeiger + 8);
						zeitstempel = *(unsigned short*) (zeiger + 0xa);
						d2_ShowCenteredText(text_buf + 0x200, mitte_zahl, zeitstempel + bild_hoehe + 3, 0x50, 0x56);
						if (*(short*) zeiger == wurzel->entity_index.s16) {
							d2_AddElementToWindow(
								mitte_zahl - kinder_zahl_cap - 0xa,
								zeitstempel - 0xa,
								wurzel->f_54,
								d2_CurrentWindowId
							);
						}
					}
				}
			}
		}
		if (io_RightButtonReleased != 0 && !((unsigned char) baum_anzeige_flags & 8)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			int verwandter;
			int hid;
			char* q;
			int kind_i;

			verwandter = 0;
			hid = -1;
			kind_i = 0;
			q = (char*) &gen_mitte[0].text;
			for (; kind_i < 6; kind_i++, q += 0x10) {
				if (d2_CurrentElementId == *(int*) q) {
					hid = kind_i;
					verwandter = gm_LookupEntityRecordById(*(int*) (((char*) &(
																		(ENTITY_RECORD*) gm_EntitySlotTable
																	)[(gen_mitte[kind_i].entity_id_tmp & 0xffff)]) +
																	4));
					break;
				}
			}
			kind_i = 0;
			q = (char*) &gen_eltern[0].text;
			for (; kind_i < 2 && hid == -1; kind_i++, q += 0x10) {
				if (d2_CurrentElementId == *(int*) q) {
					hid = kind_i;
					verwandter = gm_LookupEntityRecordById(*(int*) (((char*) &(
																		(ENTITY_RECORD*) gm_EntitySlotTable
																	)[(gen_eltern[kind_i].entity_id_tmp & 0xffff)]) +
																	4));
					break;
				}
			}
			kind_i = 0;
			q = (char*) &gen_kinder[0].text;
			for (; kind_i < 5 && hid == -1; kind_i++, q += 0x10) {
				if (d2_CurrentElementId == *(int*) q) {
					verwandter = gm_LookupEntityRecordById(*(int*) (((char*) &(
																		(ENTITY_RECORD*) gm_EntitySlotTable
																	)[(gen_kinder[kind_i].entity_id_tmp & 0xffff)]) +
																	4));
					break;
				}
			}
			if (verwandter) {
				d2_SetFormVisibility(fenster_id, 0);
				if ((unsigned char) baum_anzeige_flags & 0x10) {
					d2_ShowSpielerInfoDialog((void*) verwandter, 0);
				}
				else if ((unsigned char) baum_anzeige_flags & 8) {
					if (wurzel != verwandter) {
						d2_ShowSpielerInfoDialog((void*) verwandter, 1);
					}
					else {
						d2_ShowSpielerInfoDialog((void*) verwandter, 0);
					}
				}
				d2_SetFormVisibility(fenster_id, 1);
			}
			else {
				baum_neu = 1;
			}
		}
		if (!main_RunFrameLoop((void*) d2_RunStammbaumDialog, frame_loop_flags)) {
			break;
		}
	}
	d2_DestroyForm(fenster_id);
	d2_DispatchTutorialInput(6, 0, 1, 0);
}

#undef TREE_ADDRESS
#if defined(REBREW_GOLDDETL)
#undef d2_Controls
#undef io_RightButtonReleased
#undef d2_CurrentElementId
#undef d2_WindowMetricsView
#endif
#else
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
 * Native order: the record tables hold (entity_id_tmp, -1, text, x, y, 0) entries. The
 * child walk fills gen_mitte by slot_i 0/1 then 4/5, gen_eltern holds the two parents and
 * gen_kinder the records whose +2 byte is below 0xa. The last three passes print
 * the labels and the visibility bit comes from the baum_anzeige_flags ehe_flag bits.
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
int d2_LoadForm(int, int, char*);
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
	unsigned short entity_id_tmp; /* +0 */
	unsigned short f2;            /* +2 */
	int text;                     /* +4 */
	unsigned short x;             /* +8 */
	unsigned short y;             /* +10 */
	int f12;                      /* +12 */
} TreeRec;

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define TREE_CONTROL(entity_id_tmp) ((char*) &d2_Controls[(entity_id_tmp)])
#define TREE_FLAGS_OFFSET 0x1c0
#define TREE_OBJECT_OFFSET 0x2e8
#define TREE_ENABLED_OFFSET 0x4c
#define TREE_WINDOW_ROWS (d2_Windows[d2_CurrentWindowId].width)
#else
#define TREE_CONTROL(entity_id_tmp) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(entity_id_tmp)])
#define TREE_FLAGS_OFFSET 0x1d0
#define TREE_OBJECT_OFFSET 0x2f0
#define TREE_ENABLED_OFFSET 0x5c
#define TREE_WINDOW_ROWS (*(int*) ((char*) d2_WindowMetricsView + d2_CurrentWindowId * 0x3cc))
#endif

/* The record of an entity, its portrait resource, and the control fields the tree sets. */
#define TREE_ENTITY(id) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(id)])
#define TREE_PORTRAIT(id) (*(int*) (TREE_ENTITY(id) + 0x18c))
#define TREE_RELATIVE(entity, i) (((int*) ((char*) (entity) + 0x5c))[(i)])
#define TREE_KIND(control) (*(int*) (TREE_CONTROL(control) + TREE_FLAGS_OFFSET))
#define TREE_OBJECT(control) (*(int*) (TREE_CONTROL(control) + TREE_OBJECT_OFFSET))
#define TREE_ENABLED(control) (*(int*) (TREE_CONTROL(control) + TREE_ENABLED_OFFSET))

/* TL0x5d0660 / DE0x5b1ec0 native operand views; no storage is allocated. */
#if defined(REBREW_GOLDDETL)
#define d2_WindowMetricsView ((s_1015f4c*) ((char*) d2_Windows + 0xc))
#define TREE_ADDRESS(tl, de, gold) (de)
#elif defined(REBREW_GOLD)
#define TREE_ADDRESS(tl, de, gold) (gold)
#else
#define TREE_ADDRESS(tl, de, gold) (tl)
#endif

/* ADDRESS: GOLDTL 0x005d0660 */
/* ADDRESS: GOLDDETL 0x005b1ec0 */
/* ADDRESS: GOLDDE 0x005c4150 */
void d2_RunStammbaumDialog(int wurzel_entity_id, int baum_anzeige_flags, int titel_text_token, int frame_loop_flags)
{
	char text_eltern[256];
	char text_kinder[256];
	char text_mitte[256];
	TreeRec gen_kinder[5];
	TreeRec gen_mitte[6];
	int pos_kinder[5];
	int pos_mitte[4];
	TreeRec gen_eltern[2];
	int fenster_breite;
	int linie_y;
	int fenster_id;
	int baum_neu;
	int pos_x[2];
	int ehe_flag;
	int halbe_fenster_breite;
	int kinder_zahl;
	int bild_breite;
	ENTITY_SLOT* wurzel;
	int bild_hoehe;
	int mitte_zahl;

	if (!d2_TutorialAllowsFlag(1)) {
		return;
	}
	d2_DispatchTutorialInput(6, 0, 0, 0);
	wurzel = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel_entity_id);
	if (!wurzel) {
		return;
	}
	fenster_id = d2_LoadForm(0, 0, "Special\\Stammbaum");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(fenster_id);
	d2_SetForm(fenster_id, 2);
	if (titel_text_token) {
		io_AppendText((char*) (titel_text_token));
	}
	else {
		io_AppendText((char*) (0x9f));
	}
	d2_SetForm(fenster_id, 1);
	baum_neu = 1;
	d2_DialogButtonAction = -1;
	fenster_breite = TREE_WINDOW_ROWS;
	for (;;) {
		if (baum_neu) {
			ENTITY_SLOT* verwandter;
			int slot_i;
			int entity_id_tmp;
			int i;
			int x;
			int y;
			int x_min;
			int x_max;
			int x_ehe;
			int y_mitte;

			kinder_zahl = 0;
			mitte_zahl = 0;
			ehe_flag = 0;
			halbe_fenster_breite = fenster_breite / 2;
			bild_breite = *(short*) ((char*) d2_FileObjTable + 0x1ec2c);
			bild_hoehe = *(short*) ((char*) d2_FileObjTable + 0x1ec2e);
			memset(gen_eltern, 0xff, sizeof gen_eltern);
			memset(gen_mitte, 0xff, sizeof gen_mitte);
			memset(gen_kinder, 0xff, sizeof gen_kinder);
			baum_neu = 0;
			slot_i = 0;
			gen_mitte[2].entity_id_tmp = wurzel->entity_index.u16;
			verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel->spouse_entity_id);
			if (verwandter) {
				if (!(wurzel->f_1c8.s32 & 0x40000) && !(verwandter->f_1c8.s32 & 0x40000)) {
					ehe_flag = 1;
					gen_mitte[3].entity_id_tmp = verwandter->entity_index.u16;
				}
			}
			verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel->f_64);
			if (verwandter) {
				gen_eltern[1].entity_id_tmp = verwandter->entity_index.u16;
			}
			verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(wurzel->f_60);
			if (verwandter) {
				ENTITY_SLOT* geschwister;
				int j;

				gen_eltern[0].entity_id_tmp = verwandter->entity_index.u16;
				for (j = 3; j < 8; j++) {
					if (slot_i >= 6) {
						break;
					}
					entity_id_tmp = TREE_RELATIVE(verwandter, j);
					if (entity_id_tmp != -1 && entity_id_tmp != wurzel->entity_id.s32) {
						geschwister = (ENTITY_SLOT*) gm_LookupEntityRecordById(entity_id_tmp);
						if (geschwister) {
							gen_mitte[slot_i++].entity_id_tmp = geschwister->entity_index.u16;
							mitte_zahl++;
							if (slot_i == 2) {
								slot_i = 4;
							}
						}
					}
				}
			}
			for (i = 3; i < 8; i++) {
				if (kinder_zahl >= 5) {
					break;
				}
				entity_id_tmp = TREE_RELATIVE(wurzel, i);
				if (entity_id_tmp != -1) {
					verwandter = (ENTITY_SLOT*) gm_LookupEntityRecordById(entity_id_tmp);
					if (verwandter && verwandter->entity_state.u8 < 0xa) {
						gen_kinder[kinder_zahl].entity_id_tmp = verwandter->entity_index.u16;
						kinder_zahl++;
					}
				}
			}

			d2_SetForm(fenster_id, 1);
			d2_ClearPaintbox();
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			gen_eltern[0].text =
				d2_AddElementToWindow(halbe_fenster_breite - bild_breite - 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
			gen_eltern[0].x = fenster_breite / 2 - bild_breite + bild_breite / 2 - 0x5a;
			gen_eltern[0].y = 0xa;
			if (gen_eltern[0].entity_id_tmp != 0xffff) {
				d2_AddElementToWindow(
					halbe_fenster_breite - bild_breite - 0x58,
					0xc,
					TREE_PORTRAIT(gen_eltern[0].entity_id_tmp),
					d2_CurrentWindowId
				);
				TREE_KIND(gen_eltern[0].text) = 3;
				TREE_OBJECT(gen_eltern[0].text) = (int) TREE_ENTITY(gen_eltern[0].entity_id_tmp);
			}
			else {
				d2_AddElementToWindow(halbe_fenster_breite - bild_breite - 0x58, 0xc, 0x4fb, d2_CurrentWindowId);
				gen_eltern[0].text = -1;
			}
			gen_eltern[1].text = d2_AddElementToWindow(halbe_fenster_breite + 0x5a, 0xa, 0x5db, d2_CurrentWindowId);
			gen_eltern[1].x = halbe_fenster_breite + bild_breite / 2 + 0x5a;
			gen_eltern[1].y = 0xa;
			if (gen_eltern[1].entity_id_tmp != 0xffff) {
				d2_AddElementToWindow(
					halbe_fenster_breite + 0x5c,
					0xc,
					TREE_PORTRAIT(gen_eltern[1].entity_id_tmp),
					d2_CurrentWindowId
				);
				TREE_KIND(gen_eltern[1].text) = 3;
				TREE_OBJECT(gen_eltern[1].text) = (int) TREE_ENTITY(gen_eltern[1].entity_id_tmp);
			}
			else {
				d2_AddElementToWindow(halbe_fenster_breite + 0x5c, 0xc, 0x4fb, d2_CurrentWindowId);
				gen_eltern[1].text = -1;
			}

			if (ehe_flag) {
				gen_mitte[2].text =
					d2_AddElementToWindow(halbe_fenster_breite - bild_breite - 0x10, 0x96, 0x5db, d2_CurrentWindowId);
				gen_mitte[2].x = fenster_breite / 2 - bild_breite + bild_breite / 2 - 0x10;
				gen_mitte[2].y = 0x96;
				if (gen_mitte[2].entity_id_tmp != 0xffff) {
					d2_AddElementToWindow(
						halbe_fenster_breite - bild_breite - 0xe,
						0x98,
						TREE_PORTRAIT(gen_mitte[2].entity_id_tmp),
						d2_CurrentWindowId
					);
					TREE_KIND(gen_mitte[2].text) = 3;
					TREE_OBJECT(gen_mitte[2].text) = (int) TREE_ENTITY(gen_mitte[2].entity_id_tmp);
				}
				else {
					d2_AddElementToWindow(halbe_fenster_breite - bild_breite - 0xe, 0x98, 0x4fb, d2_CurrentWindowId);
					gen_mitte[2].text = -1;
				}
				gen_mitte[3].text = d2_AddElementToWindow(halbe_fenster_breite + 0x10, 0x96, 0x5db, d2_CurrentWindowId);
				gen_mitte[3].x = halbe_fenster_breite + bild_breite / 2 + 0x10;
				gen_mitte[3].y = 0x96;
				if (gen_mitte[3].entity_id_tmp != 0xffff) {
					d2_AddElementToWindow(
						halbe_fenster_breite + 0x12,
						0x98,
						TREE_PORTRAIT(gen_mitte[3].entity_id_tmp),
						d2_CurrentWindowId
					);
					TREE_KIND(gen_mitte[3].text) = 3;
					TREE_OBJECT(gen_mitte[3].text) = (int) TREE_ENTITY(gen_mitte[3].entity_id_tmp);
				}
				else {
					d2_AddElementToWindow(halbe_fenster_breite + 0x12, 0x98, 0x4fb, d2_CurrentWindowId);
					gen_mitte[3].text = -1;
				}
			}
			else {
				gen_mitte[2].text =
					d2_AddElementToWindow(halbe_fenster_breite - bild_breite / 2, 0x96, 0x5db, d2_CurrentWindowId);
				gen_mitte[2].x = halbe_fenster_breite;
				gen_mitte[2].y = 0x96;
				if (gen_mitte[2].entity_id_tmp != 0xffff) {
					d2_AddElementToWindow(
						halbe_fenster_breite - bild_breite / 2 + 2,
						0x98,
						TREE_PORTRAIT(gen_mitte[2].entity_id_tmp),
						d2_CurrentWindowId
					);
					TREE_KIND(gen_mitte[2].text) = 3;
					TREE_OBJECT(gen_mitte[2].text) = (int) TREE_ENTITY(gen_mitte[2].entity_id_tmp);
				}
				else {
					d2_AddElementToWindow(halbe_fenster_breite - bild_breite / 2 + 2, 0x98, 0x4fb, d2_CurrentWindowId);
					gen_mitte[2].text = -1;
				}
			}

			if (mitte_zahl) {
				pos_x[0] = fenster_breite / 5 + 0x10;
				pos_x[1] = fenster_breite * 4 / 5 - bild_breite - 0x10;
				for (i = 0; i < 2; i++) {
					if (gen_mitte[i].entity_id_tmp == 0xffff) {
						break;
					}
					gen_mitte[i].text = d2_AddElementToWindow(pos_x[i], 0x96, 0x5db, d2_CurrentWindowId);
					gen_mitte[i].x = pos_x[i] + bild_breite / 2;
					gen_mitte[i].y = 0x96;
					d2_AddElementToWindow(
						pos_x[i] + 2,
						0x98,
						TREE_PORTRAIT(gen_mitte[i].entity_id_tmp),
						d2_CurrentWindowId
					);
					TREE_KIND(gen_mitte[i].text) = 3;
					TREE_OBJECT(gen_mitte[i].text) = (int) TREE_ENTITY(gen_mitte[i].entity_id_tmp);
				}
				pos_x[0] = fenster_breite / 5 - bild_breite - 0x10;
				pos_x[1] = fenster_breite * 4 / 5 + 0x10;
				for (i = 4; i < 6; i++) {
					if (gen_mitte[i].entity_id_tmp == 0xffff) {
						break;
					}
					gen_mitte[i].text = d2_AddElementToWindow(pos_x[i - 4], 0x96, 0x5db, d2_CurrentWindowId);
					gen_mitte[i].x = pos_x[i - 4] + bild_breite / 2;
					gen_mitte[i].y = 0x96;
					d2_AddElementToWindow(
						pos_x[i - 4] + 2,
						0x98,
						TREE_PORTRAIT(gen_mitte[i].entity_id_tmp),
						d2_CurrentWindowId
					);
					TREE_KIND(gen_mitte[i].text) = 3;
					TREE_OBJECT(gen_mitte[i].text) = (int) TREE_ENTITY(gen_mitte[i].entity_id_tmp);
				}
			}

			y_mitte = gen_mitte[2].y;
			linie_y = (y_mitte - bild_hoehe - 0xa) / 2 + bild_hoehe + 0xa;
			for (i = 0; i < 2; i++) {
				d2_DrawLine(
					gen_eltern[i].x,
					gen_eltern[i].y + bild_hoehe + 5,
					gen_eltern[i].x,
					linie_y,
					0x10,
					0x10,
					0x10
				);
			}
			x_min = gen_eltern[0].x;
			x_max = gen_eltern[1].x;
			for (i = 0; i < 6; i++) {
				if (gen_mitte[i].entity_id_tmp != 0xffff && i != 3) {
					d2_DrawLine(gen_mitte[i].x, gen_mitte[i].y, gen_mitte[i].x, linie_y, 0x10, 0x10, 0x10);
					if (gen_mitte[i].x < x_min) {
						x_min = gen_mitte[i].x;
					}
					if (gen_mitte[i].x > x_max) {
						x_max = gen_mitte[i].x;
					}
				}
			}
			d2_DrawLine(x_min, linie_y, x_min != x_max ? x_max + 1 : x_max, linie_y, 0x10, 0x10, 0x10);
			gen_kinder[0].y = 0x122;
			if (kinder_zahl) {
				if (kinder_zahl & 1) {
					pos_kinder[0] = halbe_fenster_breite - bild_breite / 2;
					pos_kinder[1] = pos_kinder[0] - bild_breite - 0x28;
					pos_kinder[2] = pos_kinder[0] + bild_breite + 0x28;
					pos_kinder[3] = pos_kinder[1] - bild_breite - 0x28;
					pos_kinder[4] = pos_kinder[2] + bild_breite + 0x28;
					for (i = 0; i < 5; i++) {
						if (gen_kinder[i].entity_id_tmp == 0xffff) {
							break;
						}
						gen_kinder[i].text = d2_AddElementToWindow(pos_kinder[i], 0x122, 0x5db, d2_CurrentWindowId);
						gen_kinder[i].x = pos_kinder[i] + bild_breite / 2;
						gen_kinder[i].y = 0x122;
						d2_AddElementToWindow(
							pos_kinder[i] + 2,
							0x124,
							TREE_PORTRAIT(gen_kinder[i].entity_id_tmp),
							d2_CurrentWindowId
						);
						TREE_KIND(gen_kinder[i].text) = 3;
						TREE_OBJECT(gen_kinder[i].text) = (int) TREE_ENTITY(gen_kinder[i].entity_id_tmp);
					}
				}
				else {
					pos_mitte[0] = halbe_fenster_breite - bild_breite - 0x14;
					pos_mitte[1] = halbe_fenster_breite + 0x14;
					pos_mitte[2] = pos_mitte[0] - bild_breite - 0x28;
					pos_mitte[3] = pos_mitte[1] + bild_breite + 0x28;
					for (i = 0; i < 4; i++) {
						if (gen_kinder[i].entity_id_tmp == 0xffff) {
							break;
						}
						gen_kinder[i].text = d2_AddElementToWindow(pos_mitte[i], 0x122, 0x5db, d2_CurrentWindowId);
						gen_kinder[i].x = pos_mitte[i] + bild_breite / 2;
						gen_kinder[i].y = 0x122;
						d2_AddElementToWindow(
							pos_mitte[i] + 2,
							0x124,
							TREE_PORTRAIT(gen_kinder[i].entity_id_tmp),
							d2_CurrentWindowId
						);
						TREE_KIND(gen_kinder[i].text) = 3;
						TREE_OBJECT(gen_kinder[i].text) = (int) TREE_ENTITY(gen_kinder[i].entity_id_tmp);
					}
				}
			}

			x_ehe = gen_mitte[2].x;
			x_min = gen_mitte[2].x;
			x_max = gen_mitte[2].x;
			if (ehe_flag) {
				x_max = gen_mitte[3].x;
				for (i = 2; i < 4; i++) {
					d2_DrawLine(
						gen_mitte[i].x,
						gen_mitte[i].y + bild_hoehe + 5,
						gen_mitte[i].x,
						(gen_kinder[0].y - y_mitte - bild_hoehe) / 2 + y_mitte + bild_hoehe,
						0x10,
						0x10,
						0x10
					);
				}
				d2_DrawLine(
					x_min,
					(gen_kinder[0].y - y_mitte - bild_hoehe) / 2 + y_mitte + bild_hoehe,
					x_max + 1,
					(gen_kinder[0].y - y_mitte - bild_hoehe) / 2 + y_mitte + bild_hoehe,
					0x10,
					0x10,
					0x10
				);
			}
			for (i = 0; i < 5; i++) {
				if (gen_kinder[i].entity_id_tmp != 0xffff) {
					d2_DrawLine(
						gen_kinder[i].x,
						gen_kinder[i].y,
						gen_kinder[i].x,
						(gen_kinder[0].y - y_mitte - bild_hoehe) / 2 + y_mitte + bild_hoehe,
						0x10,
						0x10,
						0x10
					);
					if (gen_kinder[i].x < x_min) {
						x_min = gen_kinder[i].x;
					}
					if (gen_kinder[i].x > x_max) {
						x_max = gen_kinder[i].x;
					}
				}
			}
			if (kinder_zahl) {
				d2_DrawLine(
					x_min,
					(gen_kinder[0].y - y_mitte - bild_hoehe) / 2 + y_mitte + bild_hoehe,
					x_max + 1,
					(gen_kinder[0].y - y_mitte - bild_hoehe) / 2 + y_mitte + bild_hoehe,
					0x10,
					0x10,
					0x10
				);
				if (!ehe_flag) {
					d2_DrawLine(
						x_ehe,
						y_mitte + bild_hoehe + 5,
						x_ehe,
						(gen_kinder[0].y - y_mitte - bild_hoehe) / 2 + y_mitte + bild_hoehe,
						0x10,
						0x10,
						0x10
					);
				}
			}

			for (i = 0; i < 6; i++) {
				if (gen_mitte[i].entity_id_tmp != 0xffff) {
					TREE_ENABLED(gen_mitte[i].text) =
						((baum_anzeige_flags & 1) && !(baum_anzeige_flags & 0xc)) || (baum_anzeige_flags & 0x10);
					io_FormatTextBuffer(
						text_mitte,
						TREE_ADDRESS(0x6ac96c, 0x6564b4, 0x62d1fc),
						gen_mitte[i].entity_id_tmp
					);
					x = gen_mitte[i].x;
					y = gen_mitte[i].y;
					d2_ShowCenteredText(text_mitte, x, y + bild_hoehe + 3, 0x50, 0x56);
					if (gen_mitte[i].entity_id_tmp == wurzel->entity_index.u16) {
						d2_AddElementToWindow(x - bild_breite / 2 - 0xa, y - 0xa, wurzel->f_54, d2_CurrentWindowId);
					}
				}
			}
			for (i = 0; i < 2; i++) {
				if (gen_eltern[i].entity_id_tmp != 0xffff) {
					TREE_ENABLED(gen_eltern[i].text) = !(baum_anzeige_flags & 4) && !(baum_anzeige_flags & 8);
					io_FormatTextBuffer(
						text_eltern,
						TREE_ADDRESS(0x6ac96c, 0x6564b4, 0x62d1fc),
						gen_eltern[i].entity_id_tmp
					);
					x = gen_eltern[i].x;
					y = gen_eltern[i].y;
					d2_ShowCenteredText(text_eltern, x, y + bild_hoehe + 3, 0x50, 0x56);
					if (gen_eltern[i].entity_id_tmp == wurzel->entity_index.u16) {
						d2_AddElementToWindow(x - bild_breite / 2 - 0xa, y - 0xa, wurzel->f_54, d2_CurrentWindowId);
					}
				}
			}
			for (i = 0; i < 5; i++) {
				if (gen_kinder[i].entity_id_tmp != 0xffff) {
					TREE_ENABLED(gen_kinder[i].text) =
						((baum_anzeige_flags & 1) && !(baum_anzeige_flags & 0xc)) ||
						((baum_anzeige_flags & 2) && (baum_anzeige_flags & 8) &&
						 *(unsigned short*) (TREE_ENTITY(gen_kinder[i].entity_id_tmp) + 0xa) > 0xa);
					io_FormatTextBuffer(
						text_kinder,
						TREE_ADDRESS(0x6ac96c, 0x6564b4, 0x62d1fc),
						gen_kinder[i].entity_id_tmp
					);
					x = gen_kinder[i].x;
					y = gen_kinder[i].y;
					d2_ShowCenteredText(text_kinder, x, y + bild_hoehe + 3, 0x50, 0x56);
					if (gen_kinder[i].entity_id_tmp == wurzel->entity_index.u16) {
						d2_AddElementToWindow(x - bild_breite / 2 - 0xa, y - 0xa, wurzel->f_54, d2_CurrentWindowId);
					}
				}
			}
		}
		if (io_RightButtonReleased != 0 && !(baum_anzeige_flags & 8)) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			ENTITY_SLOT* auswahl;
			int treffer;
			int i;

			treffer = -1;
			auswahl = 0;
			for (i = 0; i < 6; i++) {
				if (d2_CurrentElementId == gen_mitte[i].text) {
					treffer = i;
					auswahl =
						(ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (TREE_ENTITY(gen_mitte[i].entity_id_tmp) + 4));
					break;
				}
			}
			for (i = 0; i < 2; i++) {
				if (treffer != -1) {
					break;
				}
				if (d2_CurrentElementId == gen_eltern[i].text) {
					treffer = i;
					auswahl = (ENTITY_SLOT*) gm_LookupEntityRecordById(
						*(int*) (TREE_ENTITY(gen_eltern[i].entity_id_tmp) + 4)
					);
					break;
				}
			}
			for (i = 0; i < 5; i++) {
				if (treffer != -1) {
					break;
				}
				if (d2_CurrentElementId == gen_kinder[i].text) {
					auswahl = (ENTITY_SLOT*) gm_LookupEntityRecordById(
						*(int*) (TREE_ENTITY(gen_kinder[i].entity_id_tmp) + 4)
					);
					break;
				}
			}
			if (auswahl) {
				d2_SetFormVisibility(fenster_id, 0);
				if (baum_anzeige_flags & 0x10) {
					d2_ShowSpielerInfoDialog((void*) auswahl, 0);
				}
				else if (baum_anzeige_flags & 8) {
					if (wurzel != auswahl) {
						d2_ShowSpielerInfoDialog((void*) auswahl, 1);
					}
					else {
						d2_ShowSpielerInfoDialog((void*) auswahl, 0);
					}
				}
				d2_SetFormVisibility(fenster_id, 1);
			}
			else {
				baum_neu = 1;
			}
		}
		if (!main_RunFrameLoop((void*) d2_RunStammbaumDialog, frame_loop_flags)) {
			break;
		}
	}
	d2_DestroyForm(fenster_id);
	d2_DispatchTutorialInput(6, 0, 1, 0);
}

#undef TREE_ADDRESS
#if defined(REBREW_GOLDDETL)
#undef d2_Controls
#undef io_RightButtonReleased
#undef d2_CurrentElementId
#undef d2_WindowMetricsView
#endif
#endif
