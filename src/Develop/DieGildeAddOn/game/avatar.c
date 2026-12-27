/* clang-format off */
#include "Develop/DieGildeAddOn/game/gm_preset_character_slot.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include <stdio.h>
/* clang-format on */

unsigned short gm_RandomMod(unsigned short n);
int vfs_fwrite(void* buf, int size, int count, int stream);

/* ADDRESS: GOLDTL 0x0068e020 */
/* ADDRESS: GOLD 0x0060f2f0 */
/* ADDRESS: GOLDDE 0x0060f310 */
/* ADDRESS: GOLDDETL 0x006385a0 */
/* Field layout (0xf4 bytes per slot; see spiel.c preset init):
 *   key:           FourCC identifier stored at entity +0x1f0
 *   name:          given name copied to entity +0x30
 *   family_name:   family name copied to entity +0x40
 *   modifiers[8]:  first 5 bytes copied to entity +0x80 (bytes 5..7 zero)
 *   traits[14][3]: 14 drives copied to entity +0x88 (0xa8 bytes);
 *                  each row is {base, base * 0.001, value}
 *   attributes_d4: copied to entity +0x164, +0x09, +0x0c
 *   appearance:    portrait/model key copied to entity->icon
 *   unknown_f0:    0xffff sentinel
 *   state:         0 unused, 1 allocated, 0xff missing in savegame
 *   padf3:         struct padding byte
 */
GM_PRESET_CHARACTER_SLOT gm_PresetCharacterSlots[32] = {
	{
		/* Slot 0: mVen */
		0x6d56656e,
		"Maven",
		"of Reading",
		{0x40, 0x20, 0x60, 0x60, 0x40, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.6f, 0.0026f, 920.0f},                         /* aps */
		 {2.4f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.1f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0025f, 903.0f},                         /* geld */
		 {2.65f, 0.0026500002f, 910.0f},                  /* beruf */
		 {2.7f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.65f, 0.0026500002f, 890.0f},                  /* ansehen */
		 {2.8f, 0.0028f, 915.0f},                         /* amt */
		 {2.75f, 0.00275f, 905.0f},                       /* bildung */
		 {2.35f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.75f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.55f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.75f, 0.00275f, 920.0f},                       /* fortpflanzung */
		 {20.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x03, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 1: nRAG */
		0x6e524147,
		"Rangaroek",
		"Lhutien",
		{0x54, 0x0a, 0x60, 0x40, 0x54, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.7f, 0.0027f, 920.0f},                         /* aps */
		 {2.4f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.1f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0025f, 903.0f},                         /* geld */
		 {2.65f, 0.0026500002f, 910.0f},                  /* beruf */
		 {2.7f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.35f, 0.00235f, 890.0f},                       /* ansehen */
		 {2.8f, 0.0028f, 915.0f},                         /* amt */
		 {2.75f, 0.00275f, 905.0f},                       /* bildung */
		 {2.4f, 0.0024f, 880.0f},                         /* rechtschaffenheit */
		 {2.7f, 0.0027f, 912.0f},                         /* gemeinheit */
		 {2.6f, 0.0026f, 900.0f},                         /* sicherheit */
		 {2.6f, 0.0026f, 920.0f},                         /* fortpflanzung */
		 {20.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x29, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"zigeuner_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 2: sWNe */
		0x73574e65,
		"Swine",
		"von Severing",
		{0x40, 0x80, 0x40, 0x20, 0x40, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.6f, 0.0026f, 920.0f},                         /* aps */
		 {2.4f, 0.0026f, 890.0f},                         /* unversehrtheit */
		 {2.1f, 0.0026f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0026f, 903.0f},                         /* geld */
		 {2.65f, 0.0026f, 910.0f},                        /* beruf */
		 {2.7f, 0.0026f, 920.0f},                         /* vergnuegen */
		 {2.65f, 0.0026f, 890.0f},                        /* ansehen */
		 {2.8f, 0.0026f, 915.0f},                         /* amt */
		 {2.75f, 0.0026f, 905.0f},                        /* bildung */
		 {2.35f, 0.0026f, 880.0f},                        /* rechtschaffenheit */
		 {2.75f, 0.0026f, 912.0f},                        /* gemeinheit */
		 {2.55f, 0.0026f, 900.0f},                        /* sicherheit */
		 {2.75f, 0.0026f, 920.0f},                        /* fortpflanzung */
		 {20.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x3a, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 3: DEX_ */
		0x4445585f,
		"Dex",
		"Loomer",
		{0x80, 0x19, 0x40, 0x30, 0x28, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.6f, 0.0026f, 920.0f},                         /* aps */
		 {2.4f, 0.0026f, 890.0f},                         /* unversehrtheit */
		 {2.1f, 0.0026f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0026f, 903.0f},                         /* geld */
		 {2.65f, 0.0026f, 910.0f},                        /* beruf */
		 {2.7f, 0.0026f, 920.0f},                         /* vergnuegen */
		 {2.65f, 0.0026f, 890.0f},                        /* ansehen */
		 {2.8f, 0.0026f, 915.0f},                         /* amt */
		 {2.75f, 0.0026f, 905.0f},                        /* bildung */
		 {2.35f, 0.0026f, 880.0f},                        /* rechtschaffenheit */
		 {2.75f, 0.0026f, 912.0f},                        /* gemeinheit */
		 {2.55f, 0.0026f, 900.0f},                        /* sicherheit */
		 {2.75f, 0.0026f, 920.0f},                        /* fortpflanzung */
		 {20.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x07, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 4: _MAT */
		0x5f4d4154,
		"Matti",
		"der Heilige",
		{0x20, 0x00, 0x40, 0x20, 0x80, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.6f, 0.0026f, 920.0f},                         /* aps */
		 {2.4f, 0.0026f, 890.0f},                         /* unversehrtheit */
		 {2.1f, 0.0026f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0026f, 903.0f},                         /* geld */
		 {2.65f, 0.0026f, 910.0f},                        /* beruf */
		 {2.7f, 0.0026f, 920.0f},                         /* vergnuegen */
		 {2.65f, 0.0026f, 890.0f},                        /* ansehen */
		 {2.8f, 0.0026f, 915.0f},                         /* amt */
		 {2.75f, 0.0026f, 905.0f},                        /* bildung */
		 {2.35f, 0.0026f, 880.0f},                        /* rechtschaffenheit */
		 {2.75f, 0.0026f, 912.0f},                        /* gemeinheit */
		 {2.55f, 0.0026f, 900.0f},                        /* sicherheit */
		 {2.75f, 0.0026f, 920.0f},                        /* fortpflanzung */
		 {20.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x0e, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 5: *VIC */
		0x2a564943,
		"Vic",
		"Frag",
		{0x40, 0x40, 0x80, 0x20, 0x40, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.6f, 0.0026f, 920.0f},                         /* aps */
		 {2.4f, 0.0026f, 890.0f},                         /* unversehrtheit */
		 {2.1f, 0.0026f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0026f, 903.0f},                         /* geld */
		 {2.65f, 0.0026f, 910.0f},                        /* beruf */
		 {2.7f, 0.0026f, 920.0f},                         /* vergnuegen */
		 {2.65f, 0.0026f, 890.0f},                        /* ansehen */
		 {2.8f, 0.0026f, 915.0f},                         /* amt */
		 {2.75f, 0.0026f, 905.0f},                        /* bildung */
		 {2.35f, 0.0026f, 880.0f},                        /* rechtschaffenheit */
		 {2.75f, 0.0026f, 912.0f},                        /* gemeinheit */
		 {2.55f, 0.0026f, 900.0f},                        /* sicherheit */
		 {2.75f, 0.0026f, 920.0f},                        /* fortpflanzung */
		 {20.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x16, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 6: sTgM */
		0x7354674d,
		"Francois de",
		"Saint-Germain",
		{0x15, 0x00, 0x54, 0x15, 0x7e, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.75f, 0.00275f, 920.0f},                       /* aps */
		 {2.1f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.3f, 0.0025f, 903.0f},                         /* geld */
		 {2.1f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.5f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {3.0f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {3.0f, 0.0028f, 915.0f},                         /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.2f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.6f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.8f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.1f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x03, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 7: mLMq */
		0x6d4c4d71,
		"Don Alfonso",
		"de Melmaque",
		{0x2a, 0x00, 0x3f, 0x54, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.35f, 0.00275f, 920.0f},                       /* aps */
		 {2.3f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {3.0f, 0.0025f, 903.0f},                         /* geld */
		 {2.3f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.4f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.6f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {3.0f, 0.0028f, 915.0f},                         /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.0f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.8f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.4f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.4f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {20.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x03, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 8: vFRB */
		0x76465242,
		"Walther",
		"von F\374rstenberg",
		{0x2a, 0x00, 0x15, 0x54, 0x69, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.6f, 0.00275f, 920.0f},                        /* aps */
		 {2.1f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0025f, 903.0f},                         /* geld */
		 {2.1f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.65f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.8f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.9f, 0.0028f, 915.0f},                         /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.2f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.7f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.6f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.6f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.8f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x03, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 9: reRC */
		0x72655243,
		"Rowenna",
		"Eriksson",
		{0x3f, 0x54, 0x15, 0x2a, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.8f, 0.00275f, 920.0f},                        /* aps */
		 {2.7f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.5f, 0.0025f, 903.0f},                         /* geld */
		 {2.7f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.85f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.7f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.4f, 0.0028f, 915.0f},                         /* amt */
		 {2.6f, 0.00275f, 905.0f},                        /* bildung */
		 {2.3f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.5f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.5f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.4f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {20.2f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x24, 0x01, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Zigeunerin_FRAU",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 10: gldB */
		0x676c6442,
		"Stefan",
		"Goldberg",
		{0x54, 0x54, 0x00, 0x2a, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.45f, 0.00275f, 920.0f},                       /* aps */
		 {2.5f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.7f, 0.0025f, 903.0f},                         /* geld */
		 {2.5f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.45f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.55f, 0.0026500002f, 890.0f},                  /* ansehen */
		 {2.6f, 0.0028f, 915.0f},                         /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.55f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.35f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.4f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.15f, 0.00275f, 920.0f},                       /* fortpflanzung */
		 {20.0f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x3d, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Handwerker2_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 11: AgpC */
		0x41677043,
		"Boktorus",
		"Apagack",
		{0x00, 0x00, 0x7e, 0x00, 0x7e, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.85f, 0.00275f, 920.0f},                       /* aps */
		 {2.3f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {3.0f, 0.0025f, 903.0f},                         /* geld */
		 {2.3f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.95f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {3.0f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {3.0f, 0.0028f, 915.0f},                         /* amt */
		 {2.1f, 0.00275f, 905.0f},                        /* bildung */
		 {2.0f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.9f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.4f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.3f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {22.0f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x2a, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"raeubermeister_SOLDAT",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 12: wdLf */
		0x77644c66,
		"Cathringin",
		"Widolf",
		{0x69, 0x3f, 0x00, 0x2a, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.35f, 0.00275f, 920.0f},                       /* aps */
		 {2.8f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.8f, 0.0025f, 903.0f},                         /* geld */
		 {2.8f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.35f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.6f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.1f, 0.0028f, 915.0f},                         /* amt */
		 {2.3f, 0.00275f, 905.0f},                        /* bildung */
		 {2.3f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.4f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.4f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.5f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.6f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x43, 0x01, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Handwerkerin3_FRAU",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 13: sNHB */
		0x734e4842,
		"Eginhard",
		"Eisenheber",
		{0x54, 0x3f, 0x00, 0x15, 0x54, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.55f, 0.00275f, 920.0f},                       /* aps */
		 {2.25f, 0.0024f, 890.0f},                        /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.6f, 0.0025f, 903.0f},                         /* geld */
		 {2.25f, 0.0026500002f, 910.0f},                  /* beruf */
		 {2.75f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.7f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.65f, 0.0028f, 915.0f},                        /* amt */
		 {2.45f, 0.00275f, 905.0f},                       /* bildung */
		 {2.75f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.25f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.55f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.3f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {20.6f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x43, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"wirt3_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 14: glDg */
		0x676c4467,
		"Getrud",
		"Goldgier",
		{0x54, 0x54, 0x3f, 0x00, 0x15, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.25f, 0.00275f, 920.0f},                       /* aps */
		 {2.7f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.8f, 0.0025f, 903.0f},                         /* geld */
		 {2.7f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.15f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.55f, 0.0026500002f, 890.0f},                  /* ansehen */
		 {2.3f, 0.0028f, 915.0f},                         /* amt */
		 {2.25f, 0.00275f, 905.0f},                       /* bildung */
		 {2.25f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.65f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.6f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.4f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {19.8f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x48, 0x01, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Buergerin3_FRAU",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 15: hlVT */
		0x686c5654,
		"Marcus",
		"Helveticus",
		{0x54, 0x54, 0x15, 0x2a, 0x15, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.85f, 0.00275f, 920.0f},                       /* aps */
		 {2.7f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.8f, 0.0025f, 903.0f},                         /* geld */
		 {2.7f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.65f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.45f, 0.0026500002f, 890.0f},                  /* ansehen */
		 {2.2f, 0.0028f, 915.0f},                         /* amt */
		 {2.65f, 0.00275f, 905.0f},                       /* bildung */
		 {2.15f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.85f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.3f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.6f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {19.8f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x14, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"buerger2_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 16: Sfls */
		0x53666c73,
		"Darion",
		"Sturmfels",
		{0x00, 0x15, 0x2a, 0x54, 0x69, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.25f, 0.00275f, 920.0f},                       /* aps */
		 {2.2f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.4f, 0.0025f, 903.0f},                         /* geld */
		 {2.2f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.45f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.9f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {3.0f, 0.0028f, 915.0f},                         /* amt */
		 {2.65f, 0.00275f, 905.0f},                       /* bildung */
		 {2.7f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.3f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.3f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.2f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {20.25f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x30, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"buerger_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 17: rchL */
		0x7263684c,
		"Armand Jean",
		"de Richelieu",
		{0x2a, 0x00, 0x54, 0x15, 0x69, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.55f, 0.00275f, 920.0f},                       /* aps */
		 {2.8f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.7f, 0.0025f, 903.0f},                         /* geld */
		 {2.8f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.45f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.7f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.95f, 0.0028f, 915.0f},                        /* amt */
		 {2.95f, 0.00275f, 905.0f},                       /* bildung */
		 {2.25f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.75f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.25f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.1f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.45f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x0d, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"abt_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 18: SPGl */
		0x5350476c,
		"Sascha",
		"Spiegel",
		{0x54, 0x00, 0x2a, 0x2a, 0x54, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.25f, 0.00275f, 920.0f},                       /* aps */
		 {2.2f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.7f, 0.0025f, 903.0f},                         /* geld */
		 {2.2f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.6f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.6f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.8f, 0.0028f, 915.0f},                         /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.6f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.3f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.4f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.3f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.85f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x1b, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"dieb_MANN2",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 19: wltS */
		0x776c7453,
		"Sarif",
		"Weltenstein",
		{0x2a, 0x69, 0x2a, 0x00, 0x3f, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.55f, 0.00275f, 920.0f},                       /* aps */
		 {2.95f, 0.0024f, 890.0f},                        /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.8f, 0.0025f, 903.0f},                         /* geld */
		 {2.95f, 0.0026500002f, 910.0f},                  /* beruf */
		 {2.2f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.9f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.6f, 0.0028f, 915.0f},                         /* amt */
		 {2.45f, 0.00275f, 905.0f},                       /* bildung */
		 {2.2f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.65f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.1f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.25f, 0.00275f, 920.0f},                       /* fortpflanzung */
		 {21.35f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x23, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Patrizier_MANN2",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 20: LbLs */
		0x4c624c73,
		"Tirzah",
		"Liebenfels",
		{0x54, 0x69, 0x2a, 0x00, 0x15, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.85f, 0.00275f, 920.0f},                       /* aps */
		 {2.8f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.55f, 0.0025f, 903.0f},                        /* geld */
		 {2.8f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.8f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.55f, 0.0026500002f, 890.0f},                  /* ansehen */
		 {2.25f, 0.0028f, 915.0f},                        /* amt */
		 {2.65f, 0.00275f, 905.0f},                       /* bildung */
		 {2.25f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.55f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.65f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.3f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.95f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x47, 0x01, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Patrizierin_FRAU",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 21: lQuE */
		0x6c517545,
		"Kagaine G. J.",
		"Laque",
		{0x54, 0x00, 0x2a, 0x54, 0x3f, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.65f, 0.00275f, 920.0f},                       /* aps */
		 {2.4f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.6f, 0.0025f, 903.0f},                         /* geld */
		 {2.4f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.9f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.6f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.4f, 0.0028f, 915.0f},                         /* amt */
		 {2.85f, 0.00275f, 905.0f},                       /* bildung */
		 {2.3f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.8f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.6f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.4f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.25f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x1a, 0x01, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Buergerin_FRAU",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 22: MvLS */
		0x4d764c53,
		"Dorahn",
		"Mavelius",
		{0x54, 0x69, 0x00, 0x15, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.15f, 0.00275f, 920.0f},                       /* aps */
		 {2.6f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.4f, 0.0025f, 903.0f},                         /* geld */
		 {2.6f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.3f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.4f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.45f, 0.0028f, 915.0f},                        /* amt */
		 {2.35f, 0.00275f, 905.0f},                       /* bildung */
		 {2.3f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.4f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.3f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.75f, 0.00275f, 920.0f},                       /* fortpflanzung */
		 {21.25f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x40, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Handwerker_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 23: eStB */
		0x65537442,
		"Ferrando",
		"Esteban",
		{0x2a, 0x15, 0x69, 0x00, 0x54, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.55f, 0.00275f, 920.0f},                       /* aps */
		 {2.2f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.75f, 0.0025f, 903.0f},                        /* geld */
		 {2.2f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.9f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.25f, 0.0026500002f, 890.0f},                  /* ansehen */
		 {2.95f, 0.0028f, 915.0f},                        /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.5f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.5f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.85f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.1f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {20.85f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x01, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"dieb4_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 24: bRNl */
		0x62524e6c,
		"Friedrich",
		"Bernoulli",
		{0x69, 0x15, 0x15, 0x00, 0x7e, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.85f, 0.00275f, 920.0f},                       /* aps */
		 {2.1f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.4f, 0.0025f, 903.0f},                         /* geld */
		 {2.1f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.3f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.8f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {3.0f, 0.0028f, 915.0f},                         /* amt */
		 {2.9f, 0.00275f, 905.0f},                        /* bildung */
		 {2.5f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.3f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.6f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.2f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.65f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x3a, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Priester_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 25: BrbR */
		0x42726252,
		"Bernhart",
		"Bierbrauer",
		{0x3f, 0x2a, 0x2a, 0x15, 0x54, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.35f, 0.00275f, 920.0f},                       /* aps */
		 {2.3f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.8f, 0.0025f, 903.0f},                         /* geld */
		 {2.3f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.4f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.7f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.8f, 0.0028f, 915.0f},                         /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.1f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.8f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.2f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.4f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.35f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x08, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Ratsherr2_KUTTE",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 26: GMLi */
		0x474d4c69,
		"Gimli",
		"Zwergenh\366h",
		{0x2a, 0x15, 0xa9, 0x54, 0x15, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.45f, 0.00275f, 920.0f},                       /* aps */
		 {2.3f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.7f, 0.0025f, 903.0f},                         /* geld */
		 {2.3f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.7f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.2f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.8f, 0.0028f, 915.0f},                         /* amt */
		 {2.1f, 0.00275f, 905.0f},                        /* bildung */
		 {2.2f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.5f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.8f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.4f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {20.55f, 0.0205f, 910.0f}},                      /* traegheit */
		{0x31, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"Handwerker2_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 27: grMN */
		0x67724d4e,
		"Germanicus",
		"von Mailand",
		{0x15, 0x54, 0x15, 0x54, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.55f, 0.00275f, 920.0f},                       /* aps */
		 {2.25f, 0.0024f, 890.0f},                        /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.45f, 0.0025f, 903.0f},                        /* geld */
		 {2.25f, 0.0026500002f, 910.0f},                  /* beruf */
		 {2.3f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.4f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.8f, 0.0028f, 915.0f},                         /* amt */
		 {2.5f, 0.00275f, 905.0f},                        /* bildung */
		 {2.7f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.4f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.6f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.5f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {22.0f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x13, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"buerger_MANN",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 28: snHt */
		0x736e4874,
		"Alchatron",
		"Eisenhart",
		{0x2a, 0x54, 0x00, 0x7e, 0x00, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.2f, 0.00275f, 920.0f},                        /* aps */
		 {2.5f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.4f, 0.0025f, 903.0f},                         /* geld */
		 {2.5f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.5f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.2f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.3f, 0.0028f, 915.0f},                         /* amt */
		 {2.2f, 0.00275f, 905.0f},                        /* bildung */
		 {2.8f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.4f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {3.0f, 0.0025499999f, 900.0f},                   /* sicherheit */
		 {2.2f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.5f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x35, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"ratsherr_SOLDAT",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 29: RmsR */
		0x526d7352,
		"Gerhard",
		"Riemeister",
		{0x69, 0x54, 0x00, 0x15, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.33f, 0.00275f, 920.0f},                       /* aps */
		 {2.55f, 0.0024f, 890.0f},                        /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.7f, 0.0025f, 903.0f},                         /* geld */
		 {2.55f, 0.0026500002f, 910.0f},                  /* beruf */
		 {2.77f, 0.0027f, 920.0f},                        /* vergnuegen */
		 {2.5f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.45f, 0.0028f, 915.0f},                        /* amt */
		 {2.44f, 0.00275f, 905.0f},                       /* bildung */
		 {2.65f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.33f, 0.00275f, 912.0f},                       /* gemeinheit */
		 {2.35f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.35f, 0.00275f, 920.0f},                       /* fortpflanzung */
		 {21.8f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x19, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"buerger3_DICKER",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 30: rDhM */
		0x7244684d,
		"Johannes I.",
		"von R\374desheim",
		{0x54, 0x54, 0x15, 0x15, 0x2a, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.77f, 0.00275f, 920.0f},                       /* aps */
		 {2.6f, 0.0024f, 890.0f},                         /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.8f, 0.0025f, 903.0f},                         /* geld */
		 {2.6f, 0.0026500002f, 910.0f},                   /* beruf */
		 {2.0f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.45f, 0.0026500002f, 890.0f},                  /* ansehen */
		 {2.65f, 0.0028f, 915.0f},                        /* amt */
		 {2.33f, 0.00275f, 905.0f},                       /* bildung */
		 {2.35f, 0.00235f, 880.0f},                       /* rechtschaffenheit */
		 {2.6f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.35f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.5f, 0.00275f, 920.0f},                        /* fortpflanzung */
		 {21.6f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x23, 0x00, 0x01},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"bauer_MANN2",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
	{
		/* Slot 31: mTAn */
		0x6d54416e,
		"Wotan",
		"von Meucheltann",
		{0x3f, 0x15, 0x3f, 0x15, 0x54, 0x00, 0x00, 0x00}, /* modifiers[0..4] + 3 zero bytes */
		{{2.45f, 0.00245f, 920.0f},                       /* aps */
		 {2.55f, 0.0024f, 890.0f},                        /* unversehrtheit */
		 {2.0f, 0.0021f, 880.0f},                         /* wohnung */
		 {2.55f, 0.0025f, 903.0f},                        /* geld */
		 {2.75f, 0.0026500002f, 910.0f},                  /* beruf */
		 {2.6f, 0.0027f, 920.0f},                         /* vergnuegen */
		 {2.5f, 0.0026500002f, 890.0f},                   /* ansehen */
		 {2.7f, 0.0028f, 915.0f},                         /* amt */
		 {2.64f, 0.00275f, 905.0f},                       /* bildung */
		 {2.1f, 0.00235f, 880.0f},                        /* rechtschaffenheit */
		 {2.7f, 0.00275f, 912.0f},                        /* gemeinheit */
		 {2.15f, 0.0025499999f, 900.0f},                  /* sicherheit */
		 {2.75f, 0.00275f, 920.0f},                       /* fortpflanzung */
		 {21.2f, 0.0205f, 910.0f}},                       /* traegheit */
		{0x33, 0x00, 0x00},                               /* attributes_d4 (+0x164, +0x09, +0x0c) */
		"buerger3_DICKER",
		0xffff, /* unknown_f0 */
		0,      /* state */
		0       /* padf3 */
	},
};

/* ADDRESS: GOLDDETL 0x004db340 */
/* ADDRESS: GOLDDE 0x004ed170 */
char* gm_PickUnusedPresetCharacter(void)
{
	unsigned int idx;
	int counter;
	unsigned int off;
	float* cursor;
	int n;

	idx = gm_RandomMod(0x20);
	counter = 0x20;
	while (counter != 0) {
		if (((char*) gm_PresetCharacterSlots)[0xf2 + idx * 244] == 0) {
			goto found;
		}
		counter--;
		idx = (idx + 1) & 0x1f;
	}
	return 0;
found:
	off = idx * 244;
	cursor = (float*) ((char*) gm_PresetCharacterSlots + 0x30 + off);
	n = 0xe;
	do {
		*cursor = (cursor[-1] * 0.001);
		cursor += 3;
		n--;
	} while (n != 0);
	((char*) gm_PresetCharacterSlots)[0xf2 + off] = 1;
	return (char*) gm_PresetCharacterSlots + off;
}

/* ADDRESS: GOLDTL 0x004eefe0 */
int gm_CountUnusedPresetCharacters(void)
{
	int n;
	unsigned int i;

	n = 0;
	for (i = 0; i < 32; i++) {
		if (gm_PresetCharacterSlots[i].state == 0) {
			n++;
		}
	}
	return n;
}

/* ADDRESS: GOLDTL 0x004ef000 */
int* gm_FindSaveFourCCEntry(int id)
{
	unsigned int i;

	for (i = 0; i < 0x20; i++) {
		if (gm_PresetCharacterSlots[i].key == id) {
			return (int*) &gm_PresetCharacterSlots[i];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004db3b0 */
/* ADDRESS: GOLDDE 0x004ed1e0 */
int ls_SaveAvatarStates(int stream)
{
	unsigned int n;
	unsigned int i;

	n = 0x20;
	if (stream == 0) {
		return 0;
	}
	if (!vfs_fwrite(&n, 4, 1, stream)) {
		return 0;
	}
	for (i = 0; i < n; i++) {
		if (!vfs_fwrite((char*) gm_PresetCharacterSlots + i * 244, 4, 1, stream)) {
			return 0;
		}
		if (!vfs_fwrite((char*) gm_PresetCharacterSlots + 0xf2 + i * 244, 1, 1, stream)) {
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x004ed270 */
/* ADDRESS: GOLDTL 0x004ef0d0 */
/* ADDRESS: GOLDDETL 0x004db440 */
/* ADDRESS: GOLDDE 0x004ed270 */
int ls_LoadAvatarStates(void* file)
{
	unsigned char savedState;
	char avatarKeyText[5];
	unsigned int savedAvatarCount;
	int avatarKey;
	char diagnosticMessage[256];
	unsigned int avatarRecordIndex;
	unsigned int presetSlotIndex;

	if (file == 0) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&savedAvatarCount, 4, 1, file)) {
		return 0;
	}
	if (savedAvatarCount != 32) {
		sprintf(diagnosticMessage, "Inconsisten Avatar count: <Expected: %i> <Found: %i>", 32, savedAvatarCount);
	}
	for (presetSlotIndex = 0; presetSlotIndex < 32; presetSlotIndex++) {
		gm_PresetCharacterSlots[presetSlotIndex].state = 0xff;
	}
	for (avatarRecordIndex = 0; avatarRecordIndex < savedAvatarCount; avatarRecordIndex++) {
		if (!ls_ReadVfsDataChecked(&avatarKey, 4, 1, file)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&savedState, 1, 1, file)) {
			return 0;
		}
		for (presetSlotIndex = 0; presetSlotIndex < 32; presetSlotIndex++) {
			if (gm_PresetCharacterSlots[presetSlotIndex].key == avatarKey) {
				gm_PresetCharacterSlots[presetSlotIndex].state = savedState;
				goto next;
			}
		}
		*(int*) &avatarKeyText[1] = 0;
		avatarKeyText[3] = avatarKey;
		avatarKeyText[2] = ((unsigned int) avatarKey >> 8);
		avatarKeyText[4] = 0;
		avatarKeyText[1] = ((unsigned int) avatarKey >> 16);
		avatarKeyText[0] = ((unsigned int) avatarKey >> 24);
		sprintf(diagnosticMessage, "Avatar >%s< not found in savegame, initializing to >unused<", avatarKeyText);
	next:;
	}
	for (presetSlotIndex = 0; presetSlotIndex < 32; presetSlotIndex++) {
		if (gm_PresetCharacterSlots[presetSlotIndex].state == 0xff) {
			sprintf(
				diagnosticMessage,
				"Avatar >%s< not found in savegame, initializing to >unused<",
				gm_PresetCharacterSlots[presetSlotIndex].name
			);
			gm_PresetCharacterSlots[presetSlotIndex].state = 0;
		}
	}
	return 1;
}
