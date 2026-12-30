#include "arms.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static const u32 colors[TINCTURES] =
	{HEX(0xe3ad2b), HEX(0xefe9da), HEX(0xa8261c), HEX(0x1f4e86), HEX(0x2f6b3c), HEX(0x2a2420), HEX(0x6d2c62)};

u32 tincture_color(int tincture)
{
	return colors[tincture];
}

/* The salt gives the recommended rules a handsome shield. */
#ifndef SALT
#define SALT 0xf495u
#endif

static u32 pick(u32* hash, u32 n)
{
	u32 h = *hash;

	h ^= h >> 15;
	h *= 0x85ebca6bu;
	h ^= h >> 13;
	h *= 0xc2b2ae35u;
	h ^= h >> 16;
	*hash = h + 0x9e3779b9u;
	return (h >> 8) % n;
}

void arms_make(Arms* arms, u32 rules)
{
	u32 hash = SALT;
	int metal_field;

	hash = rules * 0x01000193u ^ hash * 0x9e3779b1u;
	metal_field = pick(&hash, 3) == 0;
	arms->field = (int) pick(&hash, FIELDS);
	if (metal_field) {
		/* Two metals side by side hardly differ, so such a field has one. */
		arms->tincture[0] = (int) pick(&hash, 2);
		arms->field = FIELD_PLAIN;
		arms->charge_tincture = GULES + (int) pick(&hash, 5);
	}
	else {
		arms->tincture[0] = GULES + (int) pick(&hash, 5);
		arms->charge_tincture = (int) pick(&hash, 2);
	}
	arms->tincture[1] = arms->tincture[0];
	if (arms->field != FIELD_PLAIN) {
		arms->tincture[1] = GULES + (arms->tincture[0] - GULES + 1 + (int) pick(&hash, 4)) % 5;
	}
	arms->charge = (int) pick(&hash, CHARGES);
	arms->count = pick(&hash, 4) == 0 ? 3 : 1;
	arms->extra = (int) pick(&hash, EXTRAS);
	arms->extra_tincture = metal_field ? arms->charge_tincture : arms->charge_tincture == OR ? ARGENT : OR;
}

void arms_code(u32 rules, char* out)
{
	static const char digits[] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";
	int i;

	for (i = 4; i >= 0; i--) {
		out[i] = digits[rules & 31];
		rules >>= 5;
	}
	out[5] = 0;
}

/* ---- Blazon ---- */

static const char* const english_tincture[TINCTURES] = {"or", "argent", "gules", "azure", "vert", "sable", "purpure"};
static const char* const german_tincture[TINCTURES] =
	{"Gold", "Silber", "Rot", "Blau", "Gr\xc3\xbcn", "Schwarz", "Purpur"};
static const char* const german_adjective[TINCTURES] =
	{"golden", "silbern", "rot", "blau", "gr\xc3\xbcn", "schwarz", "purpurn"};
static const char* const english_field[FIELDS] =
	{"", "Per pale %1 and %2", "Per fess %1 and %2", "Per bend %1 and %2", "Quarterly %1 and %2"};
static const char* const german_field[FIELDS] = {
	"",
	"Gespalten von %1 und %2",
	"Geteilt von %1 und %2",
	"Schr\xc3\xa4g geteilt von %1 und %2",
	"Geviert von %1 und %2"
};
static const char* const english_charge[CHARGES][2] = {
	{"a key", "keys"},
	{"a hammer", "hammers"},
	{"an anvil", "anvils"},
	{"a pair of shears", "pairs of shears"},
	{"a goblet", "goblets"},
	{"a flask", "flasks"},
	{"a tower", "towers"},
	{"a rose", "roses"},
	{"a star", "stars"},
	{"a fleur-de-lis", "fleurs-de-lis"},
	{"a crown", "crowns"},
	{"a pair of scales", "pairs of scales"}
};
/* Gender ending, singular, plural. */
static const char* const german_charge[CHARGES][3] = {
	{"er", "Schl\xc3\xbcssel", "Schl\xc3\xbcssel"},
	{"er", "Hammer", "H\xc3\xa4mmer"},
	{"er", "Amboss", "Ambosse"},
	{"e", "Schere", "Scheren"},
	{"er", "Kelch", "Kelche"},
	{"e", "Phiole", "Phiolen"},
	{"er", "Turm", "T\xc3\xbcrme"},
	{"e", "Rose", "Rosen"},
	{"er", "Stern", "Sterne"},
	{"e", "Lilie", "Lilien"},
	{"e", "Krone", "Kronen"},
	{"e", "Waage", "Waagen"}
};

static void add_field(char* out, const char* pattern, const char* first, const char* second)
{
	size_t n = strlen(out);

	while (*pattern) {
		if (*pattern == '%') {
			const char* s = pattern[1] == '1' ? first : second;

			strcpy(out + n, s);
			n += strlen(s);
			pattern += 2;
		}
		else {
			out[n++] = *pattern++;
			out[n] = 0;
		}
	}
}

void arms_blazon(const Arms* arms, int german, char* out)
{
	int many = arms->count > 1;

	out[0] = 0;
	if (german) {
		if (arms->field == FIELD_PLAIN) {
			strcat(out, "In ");
			strcat(out, german_tincture[arms->tincture[0]]);
			strcat(out, " ");
		}
		else {
			add_field(
				out,
				german_field[arms->field],
				german_tincture[arms->tincture[0]],
				german_tincture[arms->tincture[1]]
			);
			strcat(out, ", darin ");
		}
		strcat(out, many ? "drei " : german_charge[arms->charge][0][1] ? "ein " : "eine ");
		strcat(out, german_adjective[arms->charge_tincture]);
		strcat(out, many ? "e" : german_charge[arms->charge][0]);
		strcat(out, " ");
		strcat(out, german_charge[arms->charge][many ? 2 : 1]);
		if (arms->extra != EXTRA_NONE) {
			strcat(out, arms->extra == EXTRA_CHIEF ? " unter " : " in ");
			strcat(out, german_adjective[arms->extra_tincture]);
			strcat(out, arms->extra == EXTRA_CHIEF ? "em Schildhaupt" : "em Bord");
		}
		return;
	}
	if (arms->field == FIELD_PLAIN) {
		strcat(out, english_tincture[arms->tincture[0]]);
		out[0] = (char) (out[0] - 'a' + 'A');
	}
	else {
		add_field(
			out,
			english_field[arms->field],
			english_tincture[arms->tincture[0]],
			english_tincture[arms->tincture[1]]
		);
	}
	strcat(out, many ? ", three " : ", ");
	strcat(out, english_charge[arms->charge][many]);
	strcat(out, " ");
	strcat(out, english_tincture[arms->charge_tincture]);
	if (arms->extra == EXTRA_CHIEF) {
		strcat(out, ", a chief ");
	}
	else if (arms->extra == EXTRA_BORDURE) {
		strcat(out, " within a bordure ");
	}
	if (arms->extra != EXTRA_NONE) {
		strcat(out, english_tincture[arms->extra_tincture]);
	}
}
