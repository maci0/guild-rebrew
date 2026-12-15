extern int d2_AddElementToWindow(int x, int y, int id, int ctx);
extern int io_FormatTextBuffer(char* dst, const char* fmt, ...);
extern int d2_ShowCenteredText(char* text, int x, int y, int color, int flags);
extern int d2_AddWindowValueGauge(int x, int y, int w, int a, int b, int c, int d, int ctx);
extern float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
#include "d2_gui.h"
extern int d2_SetElementEnabled(int element, int a);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_s_1N7[8];
extern char str_1N5[5];
extern char str_1N7[5];
/* Draw the trade-good detail window: create the frame and the four value
 * labels, format the two lines of text into the message buffer, draw the
 * unit icon plus its 0xca-wide gauges, then create the element and kick off
 * its animation. */
/* ADDRESS: GOLDTL 0x005ca740 */
/* ADDRESS: GOLDDE 0x005ac1d0 */
int d2_DrawPersonCard(int x, int y, int a2, int textFlags, int* cardRow, int a5)
{
	int card_top_y;
	int card_center_x;
	int portrait_resource_id;
	int favor_gauge_id;
	int second_line_text_flags;
	unsigned char kind;
	char buf[0x100];

	(void) a2;
	card_center_x = ((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].breite / 2 + x;
	card_top_y = y + 0x1c;
	cardRow[1] = d2_AddElementToWindow(x, card_top_y, 0x5da, d2_CurrentWindowId);
	cardRow[2] = -1;
	if (cardRow[0] != 0) {
		portrait_resource_id = *(int*) (cardRow[0] + 0x18c);
		cardRow[6] = d2_AddElementToWindow(
			card_center_x - ((D2_BILD_GROESSE*) d2_FileObjTable)[portrait_resource_id].breite / 2 - 3,
			y + 0x1d,
			portrait_resource_id,
			d2_CurrentWindowId
		);
		d2_AddElementToWindow(x + 3, y + 0x1f, cardRow[7], d2_CurrentWindowId);
		if (cardRow[8]) {
			d2_AddElementToWindow(
				x + 3,
				((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].hoehe + 9 + y,
				cardRow[8],
				d2_CurrentWindowId
			);
		}
		if (cardRow[9]) {
			d2_AddElementToWindow(
				((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].breite - 0x10 + x,
				y + 0x1f,
				cardRow[9],
				d2_CurrentWindowId
			);
		}
		d2_AddElementToWindow(
			((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].breite - 0x10 + x,
			((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].hoehe + 9 + y,
			cardRow[10],
			d2_CurrentWindowId
		);
		if (a5 && *(unsigned char*) (cardRow[0] + 0xd)) {
			io_FormatTextBuffer(
				buf,
				str_s_1N7,
				((*(unsigned char*) (cardRow[0] + 9) != 0) ? 10 : 0) + 0x114 + *(unsigned char*) (cardRow[0] + 0xd),
				*(unsigned short*) cardRow[0]
			);
		}
		else {
			io_FormatTextBuffer(buf, (const char*) str_1N7, *(unsigned short*) cardRow[0]);
		}
		second_line_text_flags = textFlags;
		d2_ShowCenteredText(buf, card_center_x, cardRow[5], 0xca, textFlags);
		io_FormatTextBuffer(buf, (const char*) str_1N5, *(unsigned short*) cardRow[0]);
		d2_ShowCenteredText(buf, card_center_x, cardRow[5] + 0xe, 0xca, second_line_text_flags);
		if (*(unsigned char*) (cardRow[0] + 2) != 6) {
			favor_gauge_id = d2_AddWindowValueGauge(
				card_center_x - 0x23,
				((D2_BILD_GROESSE*) d2_FileObjTable)[0x5da].hoehe + 0x1e + y,
				0x40,
				0,
				100,
				0x75,
				0x442,
				d2_CurrentWindowId
			);
			cardRow[2] = favor_gauge_id;
			if (*(unsigned char*) (cardRow[0] + 2) == 7) {
				d2_SetElementValue(favor_gauge_id, 0, 100, 0, 1);
			}
			else {
				d2_SetElementValue(
					cardRow[2],
					0,
					100,
					(int) gm_CalcEntityFavor(*&gm_LocalPlayerSlot, *(unsigned short*) cardRow[0], 1)
				);
			}
			d2_SetElementEnabled(cardRow[2], 0);
		}
		if (cardRow[0xc]) {
			*(int*) ((int) ((char*) &((D2_CONTROL_TL*) d2_Controls)[cardRow[1]].associated_object)) = cardRow[0];
			*(int*) ((int) ((char*) &((D2_CONTROL_TL*) d2_Controls)[cardRow[1]].flags_1d0)) = 3;
			*(int*) ((int) ((char*) &((D2_CONTROL_TL*) d2_Controls)[cardRow[1]].value_05c)) = 1;
		}
		kind = *(unsigned char*) (cardRow[0] + 2);
		if (kind != 5 && kind != 6 && kind != 7) {
			return 0;
		}
		d2_AddElementToWindow(x - 0x20, card_top_y, *(int*) (cardRow[0] + 0x54), d2_CurrentWindowId);
	}
	else {
		d2_AddElementToWindow(
			card_center_x - ((D2_BILD_GROESSE*) d2_FileObjTable)[0x4fb].breite / 2 - 3,
			y + 0x1d,
			0x4fb,
			d2_CurrentWindowId
		);
	}
	return 0;
}
