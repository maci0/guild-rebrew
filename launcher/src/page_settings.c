#include "view.h"

void page_settings(Gfx* g)
{
	const Game* game = ui_game();
	float x;

	heading(g, 136, S_SOUND);
	slider(g, ID_SLIDER, 162, S_MASTER, ui.set[SET_MASTER]);
	slider(g, ID_SLIDER + 1, 192, S_MUSIC, ui.set[SET_MUSIC]);
	slider(g, ID_SLIDER + 2, 222, S_EFFECTS, ui.set[SET_EFFECTS]);
	slider(g, ID_SLIDER + 3, 252, S_SPEECH, ui.set[SET_SPEECH]);

	heading(g, 296, S_HABITS);
	check(g, ID_INTRO, TEXT_LEFT, 322, tr(S_INTRO), ui.set[SET_INTRO]);
	check(g, ID_TOOLTIPS, TEXT_LEFT, 350, tr(S_TOOLTIPS), ui.set[SET_TOOLTIPS]);
	check(g, ID_INVERT, TEXT_LEFT, 378, tr(S_INVERT), ui.set[SET_INVERT]);

	heading(g, 422, S_NETWORK);
	text_draw(g, FACE_BODY, 17, TEXT_LEFT, 450, ALIGN_LEFT, CHARTER_INK, tr(S_NAME));
	field(g, FIELD_NAME, CONTROL_X - 28, 450, 130, 1);
	text_draw(g, FACE_BODY, 17, CONTROL_X + 118, 450, ALIGN_LEFT, CHARTER_INK, tr(S_FAMILY));
	x = CONTROL_X + 118 + text_width(g, FACE_BODY, 17, tr(S_FAMILY)) + 12;
	field(g, FIELD_FAMILY, x, 450, TEXT_RIGHT - 8 - x, 1);
	check(g, ID_JOIN, TEXT_LEFT, 484, tr(S_JOIN), ui.join);
	text_draw(g, FACE_BODY, 17, TEXT_LEFT + 25, 514, ALIGN_LEFT, ui.join ? CHARTER_INK : FADED, tr(S_ADDRESS));
	x = TEXT_LEFT + 25 + text_width(g, FACE_BODY, 17, tr(S_ADDRESS)) + 10;
	field(g, FIELD_ADDRESS, x, 514, 150, ui.join);
	x += 170;
	text_draw(g, FACE_BODY, 17, x, 514, ALIGN_LEFT, ui.join ? CHARTER_INK : FADED, tr(S_PORT));
	field(g, FIELD_PORT, x + text_width(g, FACE_BODY, 17, tr(S_PORT)) + 10, 514, 52, ui.join);

	heading(g, 558, S_LAUNCHER);
	check(g, ID_MOTION, TEXT_LEFT, 584, tr(S_MOTION), ui.motion);
	check(g, ID_SOUND, CONTROL_X + 118, 584, tr(S_SOUNDS), ui.sound);
	if (!game) {
		text_block(g, FACE_ITALIC, 15.5f, TEXT_LEFT, 608, 370, 18, RUBRIC, tr(S_NEEDS_GAME), 1);
	}
}
