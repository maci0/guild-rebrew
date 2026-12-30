/* Coats of arms that stand for a set of rules: equal rules give equal arms on every computer. */
#ifndef LAUNCHER_ARMS_H
#define LAUNCHER_ARMS_H

#include "gfx.h"

enum {
	OR,
	ARGENT,
	GULES,
	AZURE,
	VERT,
	SABLE,
	PURPURE,
	TINCTURES
};
enum {
	FIELD_PLAIN,
	FIELD_PALE,
	FIELD_FESS,
	FIELD_BEND,
	FIELD_QUARTERLY,
	FIELDS
};
enum {
	EXTRA_NONE,
	EXTRA_CHIEF,
	EXTRA_BORDURE,
	EXTRAS
};
enum {
	CHARGE_KEY,
	CHARGE_HAMMER,
	CHARGE_ANVIL,
	CHARGE_SHEARS,
	CHARGE_GOBLET,
	CHARGE_FLASK,
	CHARGE_TOWER,
	CHARGE_ROSE,
	CHARGE_STAR,
	CHARGE_LILY,
	CHARGE_CROWN,
	CHARGE_SCALES,
	CHARGES
};

typedef struct {
	int field;
	int tincture[2]; /* of the field, both the same for FIELD_PLAIN */
	int charge;
	int charge_tincture;
	int count; /* 1 or 3 */
	int extra;
	int extra_tincture;
} Arms;

/* Zero before first use. Each drawing job owns its buffers and borrows
 * the current design for the duration of the draw. */
typedef struct {
	const Arms* design;
	Gfx brush;
	Image face, cloth, flag;
	u8* mask;
	u8* tone;
	Arms flag_design;
	float flag_zoom, flag_w, flag_h;
	u32 flag_light;
} ArmsPaint;

void arms_end(ArmsPaint* paint);
void arms_make(Arms* arms, u32 rules);
/* Five letters and digits that name the rules exactly. `out` holds 6 bytes. */
void arms_code(u32 rules, char* out);
/* The heraldic description. `out` holds at least 160 bytes, in UTF-8. */
void arms_blazon(const Arms* arms, int german, char* out);
u32 tincture_color(int tincture);

/* The shield stands with its top left corner at x, y and is `w` wide and w * SHIELD_TALL high. */
#define SHIELD_TALL 1.2f
/* `light` colors the cloth or the wood they are painted on. */
/* `bulge` is 0 for a wooden shield, else how far the cloth below it swings out, in units. */
void arms_draw(Gfx* g, ArmsPaint* paint, float x, float y, float w, u32 light, float bulge);
void arms_banner(Gfx* g, ArmsPaint* paint, float x, float y, float w, float h, float wave, u32 light);
/* Masks for a relief: `high` stands out, `line` is engraved. The tinctures become their hatchings. */
void arms_relief(Gfx* g, const Arms* arms, float x, float y, float w, u8* high, u8* line, int mw, int mh);
void shield_path(Gfx* g, float x, float y, float w);
void charge_path(Gfx* g, int charge, float cx, float cy, float r);

#endif
