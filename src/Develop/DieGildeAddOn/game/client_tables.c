#include "client_game_tables.h"
#include "Develop/Units/Msx/id_group.h"
#include "client_table_names.h"
#include "gm_preset_character_slot.h"
#include "gm_mission_spec.h"
#include "head_set.h"
#include "character_stat_record.h"

/* ADDRESS: GOLDTL 0x0068e020 */
/* ADDRESS: GOLD 0x0060f2f0 */
/* ADDRESS: GOLDDE 0x006385a0 */
GM_PRESET_CHARACTER_SLOT gm_PresetCharacterSlots[32] = {
	{ /* mVen */
		0x6d56656e, "Maven", "of Reading", {0x40, 0x20, 0x60, 0x60, 0x40, 0x00, 0x00, 0x00},
		{
			{2.6f, 0.0026f, 920.0f}, {2.4f, 0.0024f, 890.0f},
			{2.1f, 0.0021f, 880.0f}, {2.5f, 0.0025f, 903.0f},
			{2.65f, 0.0026500002f, 910.0f}, {2.7f, 0.0027f, 920.0f},
			{2.65f, 0.0026500002f, 890.0f}, {2.8f, 0.0028f, 915.0f},
			{2.75f, 0.00275f, 905.0f}, {2.35f, 0.00235f, 880.0f},
			{2.75f, 0.00275f, 912.0f}, {2.55f, 0.0025499999f, 900.0f},
			{2.75f, 0.00275f, 920.0f}, {20.5f, 0.0205f, 910.0f}
		},
		{0x03, 0x00, 0x01}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* nRAG */
		0x6e524147, "Rangaroek", "Lhutien", {0x54, 0x0a, 0x60, 0x40, 0x54, 0x00, 0x00, 0x00},
		{
			{2.7f, 0.0027f, 920.0f}, {2.4f, 0.0024f, 890.0f},
			{2.1f, 0.0021f, 880.0f}, {2.5f, 0.0025f, 903.0f},
			{2.65f, 0.0026500002f, 910.0f}, {2.7f, 0.0027f, 920.0f},
			{2.35f, 0.00235f, 890.0f}, {2.8f, 0.0028f, 915.0f},
			{2.75f, 0.00275f, 905.0f}, {2.4f, 0.0024f, 880.0f},
			{2.7f, 0.0027f, 912.0f}, {2.6f, 0.0026f, 900.0f},
			{2.6f, 0.0026f, 920.0f}, {20.5f, 0.0205f, 910.0f}
		},
		{0x29, 0x00, 0x01}, "zigeuner_MANN", 0xffff, 0, 0
	},
	{ /* sWNe */
		0x73574e65, "Swine", "von Severing", {0x40, 0x80, 0x40, 0x20, 0x40, 0x00, 0x00, 0x00},
		{
			{2.6f, 0.0026f, 920.0f}, {2.4f, 0.0026f, 890.0f},
			{2.1f, 0.0026f, 880.0f}, {2.5f, 0.0026f, 903.0f},
			{2.65f, 0.0026f, 910.0f}, {2.7f, 0.0026f, 920.0f},
			{2.65f, 0.0026f, 890.0f}, {2.8f, 0.0026f, 915.0f},
			{2.75f, 0.0026f, 905.0f}, {2.35f, 0.0026f, 880.0f},
			{2.75f, 0.0026f, 912.0f}, {2.55f, 0.0026f, 900.0f},
			{2.75f, 0.0026f, 920.0f}, {20.5f, 0.0205f, 910.0f}
		},
		{0x3a, 0x00, 0x01}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* DEX_ */
		0x4445585f, "Dex", "Loomer", {0x80, 0x19, 0x40, 0x30, 0x28, 0x00, 0x00, 0x00},
		{
			{2.6f, 0.0026f, 920.0f}, {2.4f, 0.0026f, 890.0f},
			{2.1f, 0.0026f, 880.0f}, {2.5f, 0.0026f, 903.0f},
			{2.65f, 0.0026f, 910.0f}, {2.7f, 0.0026f, 920.0f},
			{2.65f, 0.0026f, 890.0f}, {2.8f, 0.0026f, 915.0f},
			{2.75f, 0.0026f, 905.0f}, {2.35f, 0.0026f, 880.0f},
			{2.75f, 0.0026f, 912.0f}, {2.55f, 0.0026f, 900.0f},
			{2.75f, 0.0026f, 920.0f}, {20.5f, 0.0205f, 910.0f}
		},
		{0x07, 0x00, 0x01}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* _MAT */
		0x5f4d4154, "Matti", "der Heilige", {0x20, 0x00, 0x40, 0x20, 0x80, 0x00, 0x00, 0x00},
		{
			{2.6f, 0.0026f, 920.0f}, {2.4f, 0.0026f, 890.0f},
			{2.1f, 0.0026f, 880.0f}, {2.5f, 0.0026f, 903.0f},
			{2.65f, 0.0026f, 910.0f}, {2.7f, 0.0026f, 920.0f},
			{2.65f, 0.0026f, 890.0f}, {2.8f, 0.0026f, 915.0f},
			{2.75f, 0.0026f, 905.0f}, {2.35f, 0.0026f, 880.0f},
			{2.75f, 0.0026f, 912.0f}, {2.55f, 0.0026f, 900.0f},
			{2.75f, 0.0026f, 920.0f}, {20.5f, 0.0205f, 910.0f}
		},
		{0x0e, 0x00, 0x01}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* *VIC */
		0x2a564943, "Vic", "Frag", {0x40, 0x40, 0x80, 0x20, 0x40, 0x00, 0x00, 0x00},
		{
			{2.6f, 0.0026f, 920.0f}, {2.4f, 0.0026f, 890.0f},
			{2.1f, 0.0026f, 880.0f}, {2.5f, 0.0026f, 903.0f},
			{2.65f, 0.0026f, 910.0f}, {2.7f, 0.0026f, 920.0f},
			{2.65f, 0.0026f, 890.0f}, {2.8f, 0.0026f, 915.0f},
			{2.75f, 0.0026f, 905.0f}, {2.35f, 0.0026f, 880.0f},
			{2.75f, 0.0026f, 912.0f}, {2.55f, 0.0026f, 900.0f},
			{2.75f, 0.0026f, 920.0f}, {20.5f, 0.0205f, 910.0f}
		},
		{0x16, 0x00, 0x01}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* sTgM */
		0x7354674d, "Francois de", "Saint-Germain", {0x15, 0x00, 0x54, 0x15, 0x7e, 0x00, 0x00, 0x00},
		{
			{2.75f, 0.00275f, 920.0f}, {2.1f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.3f, 0.0025f, 903.0f},
			{2.1f, 0.0026500002f, 910.0f}, {2.5f, 0.0027f, 920.0f},
			{3.0f, 0.0026500002f, 890.0f}, {3.0f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.2f, 0.00235f, 880.0f},
			{2.6f, 0.00275f, 912.0f}, {2.8f, 0.0025499999f, 900.0f},
			{2.1f, 0.00275f, 920.0f}, {21.5f, 0.0205f, 910.0f}
		},
		{0x03, 0x00, 0x00}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* mLMq */
		0x6d4c4d71, "Don Alfonso", "de Melmaque", {0x2a, 0x00, 0x3f, 0x54, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.35f, 0.00275f, 920.0f}, {2.3f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {3.0f, 0.0025f, 903.0f},
			{2.3f, 0.0026500002f, 910.0f}, {2.4f, 0.0027f, 920.0f},
			{2.6f, 0.0026500002f, 890.0f}, {3.0f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.0f, 0.00235f, 880.0f},
			{2.8f, 0.00275f, 912.0f}, {2.4f, 0.0025499999f, 900.0f},
			{2.4f, 0.00275f, 920.0f}, {20.5f, 0.0205f, 910.0f}
		},
		{0x03, 0x00, 0x00}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* vFRB */
		0x76465242, "Walther", "von F\374rstenberg", {0x2a, 0x00, 0x15, 0x54, 0x69, 0x00, 0x00, 0x00},
		{
			{2.6f, 0.00275f, 920.0f}, {2.1f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.5f, 0.0025f, 903.0f},
			{2.1f, 0.0026500002f, 910.0f}, {2.65f, 0.0027f, 920.0f},
			{2.8f, 0.0026500002f, 890.0f}, {2.9f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.2f, 0.00235f, 880.0f},
			{2.7f, 0.00275f, 912.0f}, {2.6f, 0.0025499999f, 900.0f},
			{2.6f, 0.00275f, 920.0f}, {21.8f, 0.0205f, 910.0f}
		},
		{0x03, 0x00, 0x00}, "Dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* reRC */
		0x72655243, "Rowenna", "Eriksson", {0x3f, 0x54, 0x15, 0x2a, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.8f, 0.00275f, 920.0f}, {2.7f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.5f, 0.0025f, 903.0f},
			{2.7f, 0.0026500002f, 910.0f}, {2.85f, 0.0027f, 920.0f},
			{2.7f, 0.0026500002f, 890.0f}, {2.4f, 0.0028f, 915.0f},
			{2.6f, 0.00275f, 905.0f}, {2.3f, 0.00235f, 880.0f},
			{2.5f, 0.00275f, 912.0f}, {2.5f, 0.0025499999f, 900.0f},
			{2.4f, 0.00275f, 920.0f}, {20.2f, 0.0205f, 910.0f}
		},
		{0x24, 0x01, 0x00}, "Zigeunerin_FRAU", 0xffff, 0, 0
	},
	{ /* gldB */
		0x676c6442, "Stefan", "Goldberg", {0x54, 0x54, 0x00, 0x2a, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.45f, 0.00275f, 920.0f}, {2.5f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.7f, 0.0025f, 903.0f},
			{2.5f, 0.0026500002f, 910.0f}, {2.45f, 0.0027f, 920.0f},
			{2.55f, 0.0026500002f, 890.0f}, {2.6f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.55f, 0.00235f, 880.0f},
			{2.35f, 0.00275f, 912.0f}, {2.4f, 0.0025499999f, 900.0f},
			{2.15f, 0.00275f, 920.0f}, {20.0f, 0.0205f, 910.0f}
		},
		{0x3d, 0x00, 0x00}, "Handwerker2_MANN", 0xffff, 0, 0
	},
	{ /* AgpC */
		0x41677043, "Boktorus", "Apagack", {0x00, 0x00, 0x7e, 0x00, 0x7e, 0x00, 0x00, 0x00},
		{
			{2.85f, 0.00275f, 920.0f}, {2.3f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {3.0f, 0.0025f, 903.0f},
			{2.3f, 0.0026500002f, 910.0f}, {2.95f, 0.0027f, 920.0f},
			{3.0f, 0.0026500002f, 890.0f}, {3.0f, 0.0028f, 915.0f},
			{2.1f, 0.00275f, 905.0f}, {2.0f, 0.00235f, 880.0f},
			{2.9f, 0.00275f, 912.0f}, {2.4f, 0.0025499999f, 900.0f},
			{2.3f, 0.00275f, 920.0f}, {22.0f, 0.0205f, 910.0f}
		},
		{0x2a, 0x00, 0x00}, "raeubermeister_SOLDAT", 0xffff, 0, 0
	},
	{ /* wdLf */
		0x77644c66, "Cathringin", "Widolf", {0x69, 0x3f, 0x00, 0x2a, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.35f, 0.00275f, 920.0f}, {2.8f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.8f, 0.0025f, 903.0f},
			{2.8f, 0.0026500002f, 910.0f}, {2.35f, 0.0027f, 920.0f},
			{2.6f, 0.0026500002f, 890.0f}, {2.1f, 0.0028f, 915.0f},
			{2.3f, 0.00275f, 905.0f}, {2.3f, 0.00235f, 880.0f},
			{2.4f, 0.00275f, 912.0f}, {2.4f, 0.0025499999f, 900.0f},
			{2.5f, 0.00275f, 920.0f}, {21.6f, 0.0205f, 910.0f}
		},
		{0x43, 0x01, 0x00}, "Handwerkerin3_FRAU", 0xffff, 0, 0
	},
	{ /* sNHB */
		0x734e4842, "Eginhard", "Eisenheber", {0x54, 0x3f, 0x00, 0x15, 0x54, 0x00, 0x00, 0x00},
		{
			{2.55f, 0.00275f, 920.0f}, {2.25f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.6f, 0.0025f, 903.0f},
			{2.25f, 0.0026500002f, 910.0f}, {2.75f, 0.0027f, 920.0f},
			{2.7f, 0.0026500002f, 890.0f}, {2.65f, 0.0028f, 915.0f},
			{2.45f, 0.00275f, 905.0f}, {2.75f, 0.00235f, 880.0f},
			{2.25f, 0.00275f, 912.0f}, {2.55f, 0.0025499999f, 900.0f},
			{2.3f, 0.00275f, 920.0f}, {20.6f, 0.0205f, 910.0f}
		},
		{0x43, 0x00, 0x01}, "wirt3_MANN", 0xffff, 0, 0
	},
	{ /* glDg */
		0x676c4467, "Getrud", "Goldgier", {0x54, 0x54, 0x3f, 0x00, 0x15, 0x00, 0x00, 0x00},
		{
			{2.25f, 0.00275f, 920.0f}, {2.7f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.8f, 0.0025f, 903.0f},
			{2.7f, 0.0026500002f, 910.0f}, {2.15f, 0.0027f, 920.0f},
			{2.55f, 0.0026500002f, 890.0f}, {2.3f, 0.0028f, 915.0f},
			{2.25f, 0.00275f, 905.0f}, {2.25f, 0.00235f, 880.0f},
			{2.65f, 0.00275f, 912.0f}, {2.6f, 0.0025499999f, 900.0f},
			{2.4f, 0.00275f, 920.0f}, {19.8f, 0.0205f, 910.0f}
		},
		{0x48, 0x01, 0x00}, "Buergerin3_FRAU", 0xffff, 0, 0
	},
	{ /* hlVT */
		0x686c5654, "Marcus", "Helveticus", {0x54, 0x54, 0x15, 0x2a, 0x15, 0x00, 0x00, 0x00},
		{
			{2.85f, 0.00275f, 920.0f}, {2.7f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.8f, 0.0025f, 903.0f},
			{2.7f, 0.0026500002f, 910.0f}, {2.65f, 0.0027f, 920.0f},
			{2.45f, 0.0026500002f, 890.0f}, {2.2f, 0.0028f, 915.0f},
			{2.65f, 0.00275f, 905.0f}, {2.15f, 0.00235f, 880.0f},
			{2.85f, 0.00275f, 912.0f}, {2.3f, 0.0025499999f, 900.0f},
			{2.6f, 0.00275f, 920.0f}, {19.8f, 0.0205f, 910.0f}
		},
		{0x14, 0x00, 0x00}, "buerger2_MANN", 0xffff, 0, 0
	},
	{ /* Sfls */
		0x53666c73, "Darion", "Sturmfels", {0x00, 0x15, 0x2a, 0x54, 0x69, 0x00, 0x00, 0x00},
		{
			{2.25f, 0.00275f, 920.0f}, {2.2f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.4f, 0.0025f, 903.0f},
			{2.2f, 0.0026500002f, 910.0f}, {2.45f, 0.0027f, 920.0f},
			{2.9f, 0.0026500002f, 890.0f}, {3.0f, 0.0028f, 915.0f},
			{2.65f, 0.00275f, 905.0f}, {2.7f, 0.00235f, 880.0f},
			{2.3f, 0.00275f, 912.0f}, {2.3f, 0.0025499999f, 900.0f},
			{2.2f, 0.00275f, 920.0f}, {20.25f, 0.0205f, 910.0f}
		},
		{0x30, 0x00, 0x00}, "buerger_MANN", 0xffff, 0, 0
	},
	{ /* rchL */
		0x7263684c, "Armand Jean", "de Richelieu", {0x2a, 0x00, 0x54, 0x15, 0x69, 0x00, 0x00, 0x00},
		{
			{2.55f, 0.00275f, 920.0f}, {2.8f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.7f, 0.0025f, 903.0f},
			{2.8f, 0.0026500002f, 910.0f}, {2.45f, 0.0027f, 920.0f},
			{2.7f, 0.0026500002f, 890.0f}, {2.95f, 0.0028f, 915.0f},
			{2.95f, 0.00275f, 905.0f}, {2.25f, 0.00235f, 880.0f},
			{2.75f, 0.00275f, 912.0f}, {2.25f, 0.0025499999f, 900.0f},
			{2.1f, 0.00275f, 920.0f}, {21.45f, 0.0205f, 910.0f}
		},
		{0x0d, 0x00, 0x00}, "abt_KUTTE", 0xffff, 0, 0
	},
	{ /* SPGl */
		0x5350476c, "Sascha", "Spiegel", {0x54, 0x00, 0x2a, 0x2a, 0x54, 0x00, 0x00, 0x00},
		{
			{2.25f, 0.00275f, 920.0f}, {2.2f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.7f, 0.0025f, 903.0f},
			{2.2f, 0.0026500002f, 910.0f}, {2.6f, 0.0027f, 920.0f},
			{2.6f, 0.0026500002f, 890.0f}, {2.8f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.6f, 0.00235f, 880.0f},
			{2.3f, 0.00275f, 912.0f}, {2.4f, 0.0025499999f, 900.0f},
			{2.3f, 0.00275f, 920.0f}, {21.85f, 0.0205f, 910.0f}
		},
		{0x1b, 0x00, 0x00}, "dieb_MANN2", 0xffff, 0, 0
	},
	{ /* wltS */
		0x776c7453, "Sarif", "Weltenstein", {0x2a, 0x69, 0x2a, 0x00, 0x3f, 0x00, 0x00, 0x00},
		{
			{2.55f, 0.00275f, 920.0f}, {2.95f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.8f, 0.0025f, 903.0f},
			{2.95f, 0.0026500002f, 910.0f}, {2.2f, 0.0027f, 920.0f},
			{2.9f, 0.0026500002f, 890.0f}, {2.6f, 0.0028f, 915.0f},
			{2.45f, 0.00275f, 905.0f}, {2.2f, 0.00235f, 880.0f},
			{2.65f, 0.00275f, 912.0f}, {2.1f, 0.0025499999f, 900.0f},
			{2.25f, 0.00275f, 920.0f}, {21.35f, 0.0205f, 910.0f}
		},
		{0x23, 0x00, 0x01}, "Patrizier_MANN2", 0xffff, 0, 0
	},
	{ /* LbLs */
		0x4c624c73, "Tirzah", "Liebenfels", {0x54, 0x69, 0x2a, 0x00, 0x15, 0x00, 0x00, 0x00},
		{
			{2.85f, 0.00275f, 920.0f}, {2.8f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.55f, 0.0025f, 903.0f},
			{2.8f, 0.0026500002f, 910.0f}, {2.8f, 0.0027f, 920.0f},
			{2.55f, 0.0026500002f, 890.0f}, {2.25f, 0.0028f, 915.0f},
			{2.65f, 0.00275f, 905.0f}, {2.25f, 0.00235f, 880.0f},
			{2.55f, 0.00275f, 912.0f}, {2.65f, 0.0025499999f, 900.0f},
			{2.3f, 0.00275f, 920.0f}, {21.95f, 0.0205f, 910.0f}
		},
		{0x47, 0x01, 0x01}, "Patrizierin_FRAU", 0xffff, 0, 0
	},
	{ /* lQuE */
		0x6c517545, "Kagaine G. J.", "Laque", {0x54, 0x00, 0x2a, 0x54, 0x3f, 0x00, 0x00, 0x00},
		{
			{2.65f, 0.00275f, 920.0f}, {2.4f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.6f, 0.0025f, 903.0f},
			{2.4f, 0.0026500002f, 910.0f}, {2.9f, 0.0027f, 920.0f},
			{2.6f, 0.0026500002f, 890.0f}, {2.4f, 0.0028f, 915.0f},
			{2.85f, 0.00275f, 905.0f}, {2.3f, 0.00235f, 880.0f},
			{2.8f, 0.00275f, 912.0f}, {2.6f, 0.0025499999f, 900.0f},
			{2.4f, 0.00275f, 920.0f}, {21.25f, 0.0205f, 910.0f}
		},
		{0x1a, 0x01, 0x01}, "Buergerin_FRAU", 0xffff, 0, 0
	},
	{ /* MvLS */
		0x4d764c53, "Dorahn", "Mavelius", {0x54, 0x69, 0x00, 0x15, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.15f, 0.00275f, 920.0f}, {2.6f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.4f, 0.0025f, 903.0f},
			{2.6f, 0.0026500002f, 910.0f}, {2.3f, 0.0027f, 920.0f},
			{2.4f, 0.0026500002f, 890.0f}, {2.45f, 0.0028f, 915.0f},
			{2.35f, 0.00275f, 905.0f}, {2.3f, 0.00235f, 880.0f},
			{2.4f, 0.00275f, 912.0f}, {2.3f, 0.0025499999f, 900.0f},
			{2.75f, 0.00275f, 920.0f}, {21.25f, 0.0205f, 910.0f}
		},
		{0x40, 0x00, 0x01}, "Handwerker_MANN", 0xffff, 0, 0
	},
	{ /* eStB */
		0x65537442, "Ferrando", "Esteban", {0x2a, 0x15, 0x69, 0x00, 0x54, 0x00, 0x00, 0x00},
		{
			{2.55f, 0.00275f, 920.0f}, {2.2f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.75f, 0.0025f, 903.0f},
			{2.2f, 0.0026500002f, 910.0f}, {2.9f, 0.0027f, 920.0f},
			{2.25f, 0.0026500002f, 890.0f}, {2.95f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.5f, 0.00235f, 880.0f},
			{2.5f, 0.00275f, 912.0f}, {2.85f, 0.0025499999f, 900.0f},
			{2.1f, 0.00275f, 920.0f}, {20.85f, 0.0205f, 910.0f}
		},
		{0x01, 0x00, 0x01}, "dieb4_KUTTE", 0xffff, 0, 0
	},
	{ /* bRNl */
		0x62524e6c, "Friedrich", "Bernoulli", {0x69, 0x15, 0x15, 0x00, 0x7e, 0x00, 0x00, 0x00},
		{
			{2.85f, 0.00275f, 920.0f}, {2.1f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.4f, 0.0025f, 903.0f},
			{2.1f, 0.0026500002f, 910.0f}, {2.3f, 0.0027f, 920.0f},
			{2.8f, 0.0026500002f, 890.0f}, {3.0f, 0.0028f, 915.0f},
			{2.9f, 0.00275f, 905.0f}, {2.5f, 0.00235f, 880.0f},
			{2.3f, 0.00275f, 912.0f}, {2.6f, 0.0025499999f, 900.0f},
			{2.2f, 0.00275f, 920.0f}, {21.65f, 0.0205f, 910.0f}
		},
		{0x3a, 0x00, 0x01}, "Priester_KUTTE", 0xffff, 0, 0
	},
	{ /* BrbR */
		0x42726252, "Bernhart", "Bierbrauer", {0x3f, 0x2a, 0x2a, 0x15, 0x54, 0x00, 0x00, 0x00},
		{
			{2.35f, 0.00275f, 920.0f}, {2.3f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.8f, 0.0025f, 903.0f},
			{2.3f, 0.0026500002f, 910.0f}, {2.4f, 0.0027f, 920.0f},
			{2.7f, 0.0026500002f, 890.0f}, {2.8f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.1f, 0.00235f, 880.0f},
			{2.8f, 0.00275f, 912.0f}, {2.2f, 0.0025499999f, 900.0f},
			{2.4f, 0.00275f, 920.0f}, {21.35f, 0.0205f, 910.0f}
		},
		{0x08, 0x00, 0x00}, "Ratsherr2_KUTTE", 0xffff, 0, 0
	},
	{ /* GMLi */
		0x474d4c69, "Gimli", "Zwergenh\366h", {0x2a, 0x15, 0xa9, 0x54, 0x15, 0x00, 0x00, 0x00},
		{
			{2.45f, 0.00275f, 920.0f}, {2.3f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.7f, 0.0025f, 903.0f},
			{2.3f, 0.0026500002f, 910.0f}, {2.7f, 0.0027f, 920.0f},
			{2.2f, 0.0026500002f, 890.0f}, {2.8f, 0.0028f, 915.0f},
			{2.1f, 0.00275f, 905.0f}, {2.2f, 0.00235f, 880.0f},
			{2.5f, 0.00275f, 912.0f}, {2.8f, 0.0025499999f, 900.0f},
			{2.4f, 0.00275f, 920.0f}, {20.55f, 0.0205f, 910.0f}
		},
		{0x31, 0x00, 0x00}, "Handwerker2_MANN", 0xffff, 0, 0
	},
	{ /* grMN */
		0x67724d4e, "Germanicus", "von Mailand", {0x15, 0x54, 0x15, 0x54, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.55f, 0.00275f, 920.0f}, {2.25f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.45f, 0.0025f, 903.0f},
			{2.25f, 0.0026500002f, 910.0f}, {2.3f, 0.0027f, 920.0f},
			{2.4f, 0.0026500002f, 890.0f}, {2.8f, 0.0028f, 915.0f},
			{2.5f, 0.00275f, 905.0f}, {2.7f, 0.00235f, 880.0f},
			{2.4f, 0.00275f, 912.0f}, {2.6f, 0.0025499999f, 900.0f},
			{2.5f, 0.00275f, 920.0f}, {22.0f, 0.0205f, 910.0f}
		},
		{0x13, 0x00, 0x00}, "buerger_MANN", 0xffff, 0, 0
	},
	{ /* snHt */
		0x736e4874, "Alchatron", "Eisenhart", {0x2a, 0x54, 0x00, 0x7e, 0x00, 0x00, 0x00, 0x00},
		{
			{2.2f, 0.00275f, 920.0f}, {2.5f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.4f, 0.0025f, 903.0f},
			{2.5f, 0.0026500002f, 910.0f}, {2.5f, 0.0027f, 920.0f},
			{2.2f, 0.0026500002f, 890.0f}, {2.3f, 0.0028f, 915.0f},
			{2.2f, 0.00275f, 905.0f}, {2.8f, 0.00235f, 880.0f},
			{2.4f, 0.00275f, 912.0f}, {3.0f, 0.0025499999f, 900.0f},
			{2.2f, 0.00275f, 920.0f}, {21.5f, 0.0205f, 910.0f}
		},
		{0x35, 0x00, 0x00}, "ratsherr_SOLDAT", 0xffff, 0, 0
	},
	{ /* RmsR */
		0x526d7352, "Gerhard", "Riemeister", {0x69, 0x54, 0x00, 0x15, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.33f, 0.00275f, 920.0f}, {2.55f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.7f, 0.0025f, 903.0f},
			{2.55f, 0.0026500002f, 910.0f}, {2.77f, 0.0027f, 920.0f},
			{2.5f, 0.0026500002f, 890.0f}, {2.45f, 0.0028f, 915.0f},
			{2.44f, 0.00275f, 905.0f}, {2.65f, 0.00235f, 880.0f},
			{2.33f, 0.00275f, 912.0f}, {2.35f, 0.0025499999f, 900.0f},
			{2.35f, 0.00275f, 920.0f}, {21.8f, 0.0205f, 910.0f}
		},
		{0x19, 0x00, 0x01}, "buerger3_DICKER", 0xffff, 0, 0
	},
	{ /* rDhM */
		0x7244684d, "Johannes I.", "von R\374desheim", {0x54, 0x54, 0x15, 0x15, 0x2a, 0x00, 0x00, 0x00},
		{
			{2.77f, 0.00275f, 920.0f}, {2.6f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.8f, 0.0025f, 903.0f},
			{2.6f, 0.0026500002f, 910.0f}, {2.0f, 0.0027f, 920.0f},
			{2.45f, 0.0026500002f, 890.0f}, {2.65f, 0.0028f, 915.0f},
			{2.33f, 0.00275f, 905.0f}, {2.35f, 0.00235f, 880.0f},
			{2.6f, 0.00275f, 912.0f}, {2.35f, 0.0025499999f, 900.0f},
			{2.5f, 0.00275f, 920.0f}, {21.6f, 0.0205f, 910.0f}
		},
		{0x23, 0x00, 0x01}, "bauer_MANN2", 0xffff, 0, 0
	},
	{ /* mTAn */
		0x6d54416e, "Wotan", "von Meucheltann", {0x3f, 0x15, 0x3f, 0x15, 0x54, 0x00, 0x00, 0x00},
		{
			{2.45f, 0.00245f, 920.0f}, {2.55f, 0.0024f, 890.0f},
			{2.0f, 0.0021f, 880.0f}, {2.55f, 0.0025f, 903.0f},
			{2.75f, 0.0026500002f, 910.0f}, {2.6f, 0.0027f, 920.0f},
			{2.5f, 0.0026500002f, 890.0f}, {2.7f, 0.0028f, 915.0f},
			{2.64f, 0.00275f, 905.0f}, {2.1f, 0.00235f, 880.0f},
			{2.7f, 0.00275f, 912.0f}, {2.15f, 0.0025499999f, 900.0f},
			{2.75f, 0.00275f, 920.0f}, {21.2f, 0.0205f, 910.0f}
		},
		{0x33, 0x00, 0x00}, "buerger3_DICKER", 0xffff, 0, 0
	},
};

/* ADDRESS: GOLDTL 0x00690648 */
/* ADDRESS: GOLD 0x00611918 */
/* ADDRESS: GOLDDE 0x0063abc8 */
HEAD_SET gm_WorkerMaleHeadSets[35] = {
	{12, "bergmann3_MANN", {255, 255, 255, 255}},
	{10, "bergmann2_MANN", {255, 255, 255, 255}},
	{11, "bergmann3_MANN", {255, 255, 255, 255}},
	{10, "bergmann2_MANN", {255, 255, 255, 255}},
	{9, "holzfaeller_SOLDAT", {255, 255, 255, 255}},
	{10, "stallbursche_MANN", {255, 255, 255, 255}},
	{17, "handwerker4_MANN", {255, 255, 255, 255}},
	{18, "handwerker_MANN", {255, 255, 255, 255}},
	{23, "handwerker5_MANN", {255, 255, 255, 255}},
	{24, "handwerker2_MANN", {255, 255, 255, 255}},
	{21, "handwerker5_MANN", {255, 255, 255, 255}},
	{22, "handwerker3_MANN", {255, 255, 255, 255}},
	{25, "bergmann_MANN", {255, 255, 255, 255}},
	{26, "stallbursche_MANN", {255, 255, 255, 255}},
	{4, "Priester_KUTTE", {255, 255, 255, 255}},
	{3, "abt_KUTTE", {255, 255, 255, 255}},
	{14, "buerger2_MANN", {255, 255, 255, 255}},
	{13, "buerger2_MANN", {255, 255, 255, 255}},
	{1, "dieb4_KUTTE", {255, 255, 255, 255}},
	{2, "dieb_MANN2", {255, 255, 255, 255}},
	{15, "raeubergeselle_SOLDAT", {255, 255, 255, 255}},
	{16, "raeuberlehrling_SOLDAT", {255, 255, 255, 255}},
	{19, "fechter_SOLDAT", {255, 255, 255, 255}},
	{20, "musketenschuetze_SOLDAT", {255, 255, 255, 255}},
	{7, "holzfaeller_SOLDAT", {255, 255, 255, 255}},
	{8, "stallbursche_MANN", {255, 255, 255, 255}},
	{27, "Diener_KREATUR", {255, 255, 255, 255}},
	{28, "Diener_KREATUR", {255, 255, 255, 255}},
	{31, "zigeuner_MANN", {255, 255, 255, 255}},
	{32, "zigeuner_MANN", {255, 255, 255, 255}},
	{33, "schneider2_MANN", {255, 255, 255, 255}},
	{34, "schneider1_MANN", {255, 255, 255, 255}},
	{0, "handwerker_MANN", {255, 255, 255, 255}},
};

/* ADDRESS: GOLDTL 0x00690f98 */
/* ADDRESS: GOLD 0x00612268 */
/* ADDRESS: GOLDDE 0x0063b518 */
HEAD_SET gm_WorkerFemaleHeadSets[35] = {
	{14, "buergerin_FRAU", {255, 255, 255, 255}},
	{13, "handwerkerin2_FRAU", {255, 255, 255, 255}},
	{5, "handwerkerin_FRAU", {255, 255, 255, 255}},
	{6, "arbeiterin_FRAU", {255, 255, 255, 255}},
	{25, "minerin2_FRAU", {255, 255, 255, 255}},
	{26, "waschfrau_FRAU", {255, 255, 255, 255}},
	{27, "Friedhofsgehilfin_FRAU3", {255, 255, 255, 255}},
	{28, "Friedhofsgehilfin_FRAU3", {255, 255, 255, 255}},
	{33, "schneiderin2_FRAU", {255, 255, 255, 255}},
	{34, "schneiderin1_FRAU", {255, 255, 255, 255}},
	{31, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{32, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{0, "minerin_FRAU", {255, 255, 255, 255}},
};

/* ADDRESS: GOLDTL 0x006918e8 */
/* ADDRESS: GOLD 0x00612bb8 */
/* ADDRESS: GOLDDE 0x0063be68 */
HEAD_SET gm_MaleHeadSets[95] = {
	{33, "feldarbeiter_SOLDAT", {255, 255, 255, 255}},
	{32, "feldarbeiter_SOLDAT", {255, 255, 255, 255}},
	{31, "feldarbeiter_SOLDAT", {255, 255, 255, 255}},
	{46, "wirt_DICKER", {255, 255, 255, 255}},
	{47, "wirt_DICKER", {255, 255, 255, 255}},
	{48, "wirt_DICKER", {255, 255, 255, 255}},
	{49, "wirt_DICKER", {255, 255, 255, 255}},
	{50, "wirt_DICKER", {255, 255, 255, 255}},
	{51, "wirt_DICKER", {255, 255, 255, 255}},
	{64, "wirt3_MANN", {255, 255, 255, 255}},
	{65, "wirt3_MANN", {255, 255, 255, 255}},
	{66, "wirt3_MANN", {255, 255, 255, 255}},
	{67, "wirt3_MANN", {255, 255, 255, 255}},
	{68, "wirt3_MANN", {255, 255, 255, 255}},
	{69, "wirt3_MANN", {255, 255, 255, 255}},
	{58, "arbeiter_MANN", {255, 255, 255, 255}},
	{59, "arbeiter_MANN", {255, 255, 255, 255}},
	{60, "arbeiter_MANN", {255, 255, 255, 255}},
	{61, "arbeiter_MANN", {255, 255, 255, 255}},
	{62, "arbeiter_MANN", {255, 255, 255, 255}},
	{63, "arbeiter_MANN", {255, 255, 255, 255}},
	{70, "wirt2_DICKER", {255, 255, 255, 255}},
	{71, "wirt2_DICKER", {255, 255, 255, 255}},
	{72, "wirt2_DICKER", {255, 255, 255, 255}},
	{73, "wirt2_DICKER", {255, 255, 255, 255}},
	{74, "wirt2_DICKER", {255, 255, 255, 255}},
	{75, "wirt2_DICKER", {255, 255, 255, 255}},
	{13, "domherr_KUTTE", {255, 255, 255, 255}},
	{14, "domherr_KUTTE", {255, 255, 255, 255}},
	{15, "domherr_KUTTE", {255, 255, 255, 255}},
	{16, "domherr_KUTTE", {255, 255, 255, 255}},
	{17, "domherr_KUTTE", {255, 255, 255, 255}},
	{18, "domherr_KUTTE", {255, 255, 255, 255}},
	{34, "buerger_MANN", {255, 255, 255, 255}},
	{35, "buerger_MANN", {255, 255, 255, 255}},
	{36, "buerger_MANN", {255, 255, 255, 255}},
	{37, "buerger_MANN", {255, 255, 255, 255}},
	{38, "buerger_MANN", {255, 255, 255, 255}},
	{39, "buerger_MANN", {255, 255, 255, 255}},
	{19, "bauer_MANN2", {255, 255, 255, 255}},
	{20, "bauer_MANN2", {255, 255, 255, 255}},
	{21, "bauer_MANN2", {255, 255, 255, 255}},
	{22, "bauer_MANN2", {255, 255, 255, 255}},
	{23, "bauer_MANN2", {255, 255, 255, 255}},
	{24, "bauer_MANN2", {255, 255, 255, 255}},
	{1, "DIEB2_KUTTE", {255, 255, 255, 255}},
	{2, "DIEB2_KUTTE", {255, 255, 255, 255}},
	{3, "DIEB2_KUTTE", {255, 255, 255, 255}},
	{4, "DIEB2_KUTTE", {255, 255, 255, 255}},
	{5, "DIEB2_KUTTE", {255, 255, 255, 255}},
	{6, "DIEB2_KUTTE", {255, 255, 255, 255}},
	{40, "raeubermeister_SOLDAT", {255, 255, 255, 255}},
	{41, "raeubermeister_SOLDAT", {255, 255, 255, 255}},
	{42, "raeubermeister_SOLDAT", {255, 255, 255, 255}},
	{43, "raeubermeister_SOLDAT", {255, 255, 255, 255}},
	{44, "raeubermeister_SOLDAT", {255, 255, 255, 255}},
	{45, "raeubermeister_SOLDAT", {255, 255, 255, 255}},
	{52, "offizier_SOLDAT", {255, 255, 255, 255}},
	{53, "offizier_SOLDAT", {255, 255, 255, 255}},
	{54, "offizier_SOLDAT", {255, 255, 255, 255}},
	{55, "offizier_SOLDAT", {255, 255, 255, 255}},
	{56, "offizier_SOLDAT", {255, 255, 255, 255}},
	{57, "offizier_SOLDAT", {255, 255, 255, 255}},
	{25, "buerger3_DICKER", {255, 255, 255, 255}},
	{26, "buerger3_DICKER", {255, 255, 255, 255}},
	{27, "buerger3_DICKER", {255, 255, 255, 255}},
	{28, "buerger3_DICKER", {255, 255, 255, 255}},
	{29, "buerger3_DICKER", {255, 255, 255, 255}},
	{30, "buerger3_DICKER", {255, 255, 255, 255}},
	{7, "buerger3_DICKER", {255, 255, 255, 255}},
	{8, "buerger3_DICKER", {255, 255, 255, 255}},
	{9, "buerger3_DICKER", {255, 255, 255, 255}},
	{10, "buerger3_DICKER", {255, 255, 255, 255}},
	{11, "buerger3_DICKER", {255, 255, 255, 255}},
	{12, "buerger3_DICKER", {255, 255, 255, 255}},
	{76, "Nekromant_MEISTER", {255, 255, 255, 255}},
	{77, "Nekromant_MEISTER", {255, 255, 255, 255}},
	{78, "Nekromant_MEISTER", {255, 255, 255, 255}},
	{79, "Nekromant_MEISTER", {255, 255, 255, 255}},
	{80, "Nekromant_MEISTER", {255, 255, 255, 255}},
	{81, "Nekromant_MEISTER", {255, 255, 255, 255}},
	{83, "zigeunermeister_MANN3", {255, 255, 255, 255}},
	{84, "zigeunermeister_MANN3", {255, 255, 255, 255}},
	{85, "zigeunermeister_MANN3", {255, 255, 255, 255}},
	{86, "zigeunermeister_MANN3", {255, 255, 255, 255}},
	{87, "zigeunermeister_MANN3", {255, 255, 255, 255}},
	{88, "zigeunermeister_MANN3", {255, 255, 255, 255}},
	{89, "schneider3_DICKER", {255, 255, 255, 255}},
	{90, "schneider3_DICKER", {255, 255, 255, 255}},
	{91, "schneider3_DICKER", {255, 255, 255, 255}},
	{92, "schneider3_DICKER", {255, 255, 255, 255}},
	{93, "schneider3_DICKER", {255, 255, 255, 255}},
	{94, "schneider3_DICKER", {255, 255, 255, 255}},
	{82, "wissenschaftler_KUTTE2", {255, 255, 255, 255}},
	{0, "arbeiter_MANN", {255, 255, 255, 255}},
};

/* ADDRESS: GOLDTL 0x00693228 */
/* ADDRESS: GOLD 0x006144f8 */
/* ADDRESS: GOLDDE 0x0063d7a8 */
HEAD_SET gm_FemaleHeadSets[95] = {
	{33, "feldarbeiterin_FRAU", {255, 255, 255, 255}},
	{32, "feldarbeiterin_FRAU", {255, 255, 255, 255}},
	{31, "holzfaellerin_FRAU", {255, 255, 255, 255}},
	{46, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{47, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{48, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{49, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{50, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{51, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{64, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{65, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{66, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{67, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{68, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{69, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{58, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{59, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{60, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{61, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{62, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{63, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{70, "magd_FRAU", {255, 255, 255, 255}},
	{71, "magd_FRAU", {255, 255, 255, 255}},
	{72, "magd_FRAU", {255, 255, 255, 255}},
	{73, "magd_FRAU", {255, 255, 255, 255}},
	{74, "magd_FRAU", {255, 255, 255, 255}},
	{75, "magd_FRAU", {255, 255, 255, 255}},
	{34, "buergerin3_FRAU", {255, 255, 255, 255}},
	{35, "buergerin3_FRAU", {255, 255, 255, 255}},
	{36, "buergerin3_FRAU", {255, 255, 255, 255}},
	{37, "buergerin3_FRAU", {255, 255, 255, 255}},
	{38, "buergerin3_FRAU", {255, 255, 255, 255}},
	{39, "buergerin3_FRAU", {255, 255, 255, 255}},
	{19, "Bauerin_FRAU", {255, 255, 255, 255}},
	{20, "bauerin_FRAU", {255, 255, 255, 255}},
	{21, "bauerin_FRAU", {255, 255, 255, 255}},
	{22, "bauerin_FRAU", {255, 255, 255, 255}},
	{23, "bauerin_FRAU", {255, 255, 255, 255}},
	{24, "bauerin_FRAU", {255, 255, 255, 255}},
	{1, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{2, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{3, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{4, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{5, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{6, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{40, "minerin2_FRAU", {255, 255, 255, 255}},
	{41, "minerin2_FRAU", {255, 255, 255, 255}},
	{42, "minerin2_FRAU", {255, 255, 255, 255}},
	{43, "minerin2_FRAU", {255, 255, 255, 255}},
	{44, "minerin2_FRAU", {255, 255, 255, 255}},
	{45, "minerin2_FRAU", {255, 255, 255, 255}},
	{52, "buergerin_FRAU", {255, 255, 255, 255}},
	{53, "buergerin_FRAU", {255, 255, 255, 255}},
	{54, "buergerin_FRAU", {255, 255, 255, 255}},
	{55, "buergerin_FRAU", {255, 255, 255, 255}},
	{56, "buergerin_FRAU", {255, 255, 255, 255}},
	{57, "buergerin_FRAU", {255, 255, 255, 255}},
	{25, "buergerin2_FRAU", {255, 255, 255, 255}},
	{26, "buergerin2_FRAU", {255, 255, 255, 255}},
	{27, "buergerin2_FRAU", {255, 255, 255, 255}},
	{28, "buergerin2_FRAU", {255, 255, 255, 255}},
	{29, "buergerin2_FRAU", {255, 255, 255, 255}},
	{30, "buergerin2_FRAU", {255, 255, 255, 255}},
	{7, "buergerin2_FRAU", {255, 255, 255, 255}},
	{8, "buergerin2_FRAU", {255, 255, 255, 255}},
	{9, "buergerin2_FRAU", {255, 255, 255, 255}},
	{10, "buergerin2_FRAU", {255, 255, 255, 255}},
	{11, "buergerin2_FRAU", {255, 255, 255, 255}},
	{12, "buergerin2_FRAU", {255, 255, 255, 255}},
	{89, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{90, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{91, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{92, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{93, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{94, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{0, "minerin_FRAU", {255, 255, 255, 255}},
};

/* ADDRESS: GOLDTL 0x00680bd0 */
/* ADDRESS: GOLD 0x00601f68 */
/* ADDRESS: GOLDDE 0x0062b220 */
GM_MISSION_SPEC gm_MissionSpecs[48] = {
	{0, -1, {-1, -1, -1, -1, -1}},
	{1, 0, {6913, 3, 3, 10000, -1}},
	{2, 0, {6916, 4, 4, 4, -1}},
	{3, 0, {6919, 17, 2, 3, 2880}},
	{4, 0, {6922, 1, 1, 3, 4}},
	{5, 1, {6925, 0, 14, 40000, -1}},
	{6, 1, {6928, 3, 18, 30000, -1}},
	{7, 1, {6931, 19, 19, 6, -1}},
	{8, 1, {6934, 9, 9, 5, 7200}},
	{9, 1, {6937, 16, 16, 2, 6}},
	{10, 1, {6940, 2, 17, 4, 2880}},
	{11, 1, {6943, 12, 12, 3, -1}},
	{12, 1, {6946, 10, 10, 3, -1}},
	{13, 2, {6949, 14, 14, 75000, -1}},
	{14, 2, {6952, 18, 18, 60000, -1}},
	{15, 2, {6955, 5, 5, 13, 5760}},
	{16, 2, {6958, 6, 6, 14, 5760}},
	{17, 2, {6961, 7, 7, 19, 5760}},
	{18, 2, {6964, 8, 8, 20, 5760}},
	{19, 2, {6967, 23, 23, 3, 4}},
	{20, 2, {6970, 11, 21, 40000, -1}},
	{21, 3, {6973, 14, 14, 150000, -1}},
	{22, 3, {6976, 18, 18, 125000, -1}},
	{24, 3, {6982, 17, 17, 5, 14400}},
	{25, 3, {6985, 21, 33, 90000, -1}},
	{26, 3, {6988, 22, 34, 70000, -1}},
	{27, 3, {6991, 35, 35, 80000, -1}},
	{28, 3, {6994, 25, 37, 4, -1}},
	{29, 3, {6997, 29, 29, 4, 6}},
	{30, 4, {7000, 27, 27, 250000, -1}},
	{31, 4, {7003, 28, 28, 200000, -1}},
	{32, 4, {7006, 18, 18, 175000, -1}},
	{33, 4, {7009, 30, 30, 6, 6}},
	{34, 4, {7012, 31, 31, 25, 4320}},
	{35, 4, {7015, 32, 32, 26, 4320}},
	{36, 4, {7018, 33, 33, 150000, -1}},
	{37, 4, {7021, 34, 34, 125000, -1}},
	{38, 4, {7024, 36, 36, -1, -1}},
	{39, 4, {7027, 37, 25, 0, -1}},
	{40, 4, {7030, 38, 38, 5, -1}},
	{41, 4, {7033, 39, 39, 90, -1}},
	{43, 5, {7039, 41, 41, 18, -1}},
	{44, 5, {7042, 42, 42, 3, 8640}},
	{45, 5, {7045, 43, 43, 0, -1}},
	{46, 5, {7048, 44, 44, 500, 1440}},
	{47, 5, {7051, 45, 45, 60, 0}},
	{48, 5, {7054, 47, 46, 0, -1}},
	{49, 5, {7057, 46, 47, 0, -1}},
};

/* Keep the byte modifiers readable while initializing the three-word ABI view. */
#define STAT_RECORD(a, b, c, d, e, f) \
	{{(short) ((a) | ((b) << 8)), (short) ((c) | ((d) << 8)), (short) ((e) | ((f) << 8))}}

/* ADDRESS: GOLDTL 0x00699398 */
/* ADDRESS: GOLD 0x0061a668 */
/* ADDRESS: GOLDDE 0x00643918 */
CharacterStatRecord gm_CharacterStatRecords[95] = {
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
	STAT_RECORD(0x69, 0x69, 0xe7, 0xe7, 0x69, 0x04),
	STAT_RECORD(0x3f, 0x3f, 0xbd, 0xbd, 0x3f, 0x03),
	STAT_RECORD(0x3f, 0x3f, 0x7e, 0x7e, 0x2a, 0x02),
	STAT_RECORD(0x3f, 0x2a, 0x54, 0x54, 0x15, 0x02),
	STAT_RECORD(0x3f, 0x15, 0x54, 0x54, 0x15, 0x01),
	STAT_RECORD(0x2a, 0x15, 0x54, 0x54, 0x15, 0x01),
	STAT_RECORD(0x93, 0x69, 0x93, 0x69, 0xbd, 0x04),
	STAT_RECORD(0x69, 0x3f, 0x69, 0x3f, 0x93, 0x03),
	STAT_RECORD(0x69, 0x2a, 0x54, 0x3f, 0x69, 0x02),
	STAT_RECORD(0x69, 0x15, 0x3f, 0x2a, 0x3f, 0x02),
	STAT_RECORD(0x69, 0x15, 0x3f, 0x15, 0x3f, 0x01),
	STAT_RECORD(0x54, 0x15, 0x3f, 0x15, 0x3f, 0x01),
	STAT_RECORD(0x69, 0x7e, 0x93, 0x69, 0xd2, 0x04),
	STAT_RECORD(0x3f, 0x54, 0x69, 0x3f, 0xa8, 0x03),
	STAT_RECORD(0x3f, 0x3f, 0x54, 0x3f, 0x7e, 0x02),
	STAT_RECORD(0x3f, 0x3f, 0x3f, 0x15, 0x54, 0x02),
	STAT_RECORD(0x2a, 0x3f, 0x3f, 0x15, 0x54, 0x01),
	STAT_RECORD(0x15, 0x3f, 0x3f, 0x15, 0x54, 0x01),
	STAT_RECORD(0xd2, 0xa8, 0x69, 0x69, 0x69, 0x04),
	STAT_RECORD(0xa8, 0x7e, 0x3f, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x7e, 0x69, 0x3f, 0x2a, 0x3f, 0x02),
	STAT_RECORD(0x54, 0x54, 0x3f, 0x15, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x54, 0x3f, 0x15, 0x15, 0x01),
	STAT_RECORD(0x54, 0x54, 0x2a, 0x15, 0x15, 0x01),
	STAT_RECORD(0xe7, 0x69, 0x69, 0x69, 0x93, 0x04),
	STAT_RECORD(0xbd, 0x3f, 0x3f, 0x3f, 0x69, 0x03),
	STAT_RECORD(0x93, 0x3f, 0x3f, 0x2a, 0x54, 0x02),
	STAT_RECORD(0x7e, 0x15, 0x2a, 0x2a, 0x3f, 0x02),
	STAT_RECORD(0x7e, 0x15, 0x2a, 0x2a, 0x2a, 0x01),
	STAT_RECORD(0x69, 0x15, 0x2a, 0x2a, 0x2a, 0x01),
	STAT_RECORD(0x54, 0x69, 0x3f, 0x54, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x69, 0x3f, 0x54, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x69, 0x3f, 0x54, 0x2a, 0x02),
	STAT_RECORD(0xa8, 0xbd, 0x69, 0x69, 0x7e, 0x04),
	STAT_RECORD(0x7e, 0x93, 0x3f, 0x3f, 0x54, 0x03),
	STAT_RECORD(0x69, 0x69, 0x3f, 0x3f, 0x3f, 0x02),
	STAT_RECORD(0x54, 0x69, 0x2a, 0x15, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x69, 0x69, 0xa8, 0xd2, 0x69, 0x04),
	STAT_RECORD(0x3f, 0x3f, 0x7e, 0xa8, 0x3f, 0x03),
	STAT_RECORD(0x3f, 0x3f, 0x69, 0x7e, 0x2a, 0x02),
	STAT_RECORD(0x2a, 0x15, 0x54, 0x7e, 0x15, 0x02),
	STAT_RECORD(0x2a, 0x15, 0x54, 0x69, 0x15, 0x01),
	STAT_RECORD(0x2a, 0x15, 0x54, 0x54, 0x15, 0x01),
	STAT_RECORD(0xa8, 0xd2, 0x69, 0x69, 0x69, 0x04),
	STAT_RECORD(0x7e, 0xa8, 0x3f, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x69, 0x7e, 0x3f, 0x3f, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x2a, 0x15, 0x15, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0x69, 0x69, 0xa8, 0xd2, 0x69, 0x04),
	STAT_RECORD(0x3f, 0x3f, 0x7e, 0xa8, 0x3f, 0x03),
	STAT_RECORD(0x3f, 0x3f, 0x69, 0x7e, 0x2a, 0x02),
	STAT_RECORD(0x3f, 0x15, 0x69, 0x54, 0x15, 0x02),
	STAT_RECORD(0x2a, 0x15, 0x69, 0x54, 0x15, 0x01),
	STAT_RECORD(0x2a, 0x15, 0x54, 0x54, 0x15, 0x01),
	STAT_RECORD(0xa8, 0xd2, 0x69, 0x69, 0x69, 0x04),
	STAT_RECORD(0x7e, 0xa8, 0x3f, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x69, 0x7e, 0x3f, 0x3f, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x2a, 0x15, 0x15, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0xa8, 0xd2, 0x69, 0x69, 0x69, 0x04),
	STAT_RECORD(0x7e, 0xa8, 0x3f, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x69, 0x7e, 0x3f, 0x3f, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x2a, 0x15, 0x15, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0xbd, 0xa8, 0x69, 0x69, 0x7e, 0x04),
	STAT_RECORD(0x93, 0x7e, 0x3f, 0x3f, 0x54, 0x03),
	STAT_RECORD(0x69, 0x69, 0x3f, 0x2a, 0x54, 0x02),
	STAT_RECORD(0x54, 0x69, 0x2a, 0x15, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x54, 0x2a, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x93, 0x93, 0xbd, 0x69, 0x69, 0x04),
	STAT_RECORD(0x69, 0x69, 0x93, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x54, 0x54, 0x69, 0x2a, 0x3f, 0x02),
	STAT_RECORD(0x3f, 0x54, 0x54, 0x15, 0x15, 0x02),
	STAT_RECORD(0x3f, 0x3f, 0x54, 0x15, 0x15, 0x01),
	STAT_RECORD(0x3f, 0x3f, 0x54, 0x15, 0x15, 0x01),
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x01),
	STAT_RECORD(0xbd, 0x93, 0x93, 0x69, 0x69, 0x04),
	STAT_RECORD(0x93, 0x69, 0x69, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x69, 0x54, 0x54, 0x2a, 0x3f, 0x02),
	STAT_RECORD(0x54, 0x3f, 0x3f, 0x15, 0x15, 0x02),
	STAT_RECORD(0x54, 0x3f, 0x3f, 0x15, 0x15, 0x01),
	STAT_RECORD(0x54, 0x3f, 0x3f, 0x15, 0x15, 0x01),
	STAT_RECORD(0xa8, 0xbd, 0x69, 0x69, 0x7e, 0x04),
	STAT_RECORD(0x7e, 0x93, 0x3f, 0x3f, 0x54, 0x03),
	STAT_RECORD(0x69, 0x69, 0x3f, 0x2a, 0x54, 0x02),
	STAT_RECORD(0x69, 0x54, 0x2a, 0x15, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x54, 0x2a, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x01),
};

/* ADDRESS: GOLDTL 0x006995d8 */
/* ADDRESS: GOLD 0x0061a8a8 */
/* ADDRESS: GOLDDE 0x00643b58 */
CharacterStatRecord gm_CategoryStatTemplates[35] = {
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
	STAT_RECORD(0x2a, 0x00, 0x7e, 0x7e, 0x15, 0x00),
	STAT_RECORD(0x15, 0x00, 0x54, 0x54, 0x00, 0x00),
	STAT_RECORD(0x54, 0x54, 0x00, 0x00, 0x54, 0x00),
	STAT_RECORD(0x15, 0x2a, 0x00, 0x00, 0x2a, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x2a, 0x00, 0x7e, 0x7e, 0x15, 0x00),
	STAT_RECORD(0x15, 0x00, 0x54, 0x54, 0x00, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x2a, 0x00, 0x7e, 0x7e, 0x15, 0x00),
	STAT_RECORD(0x15, 0x00, 0x54, 0x54, 0x00, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
};

#undef STAT_RECORD

/* ADDRESS: GOLDTL 0x006a4770 */
/* ADDRESS: GOLD 0x00625720 */
/* ADDRESS: GOLDDE 0x0064e9e0 */
char g_AmbushLocationNames[8][32] = {
	"sp_AUFLAUERLEGEN_NORDEN",
	"sp_AUFLAUERLEGEN_OSTEN",
	"sp_AUFLAUERLEGEN_SUEDEN",
	"sp_AUFLAUERLEGEN_WESTEN",
	"sp_AUFLAUERLEGEN_STADT_1",
	"sp_AUFLAUERLEGEN_STADT_2",
	"sp_AUFLAUERLEGEN_STADT_3",
	"sp_AUFLAUERLEGEN_STADT_4",
};

/* ADDRESS: GOLDTL 0x006a4870 */
/* ADDRESS: GOLD 0x00625820 */
/* ADDRESS: GOLDDE 0x0064eae0 */
char he_ActionNames[115][32] = {
	"HE_NULL",
	"HE_HISTORIE",
	"HE_UPGRADE_DUMMY",
	"HE_ABBAU",
	"HE_PRODUKTION",
	"HE_PRODUKTION_FERTIG_MSG",
	"HE_ARBEITER_EINSTELLEN",
	"HE_MEISTER_EINSTELLEN",
	"HE_VORKOMMEN_SUCHEN",
	"HE_NEUE_VORKOMMEN_SUCHEN",
	"HE_NEUE_VORKOMMEN_SUCHEN_MSG",
	"HE_AI_WATCH_TRANSPORT",
	"HE_OBJEKT_BAUEN",
	"HE_GEBAEUDE_BAUEN",
	"HE_MAUER_BAUEN",
	"HE_TRANSPORT",
	"HE_REPARATUR",
	"HE_MESSAGEBOX",
	"HE_LAGERSLOTS_BAUEN",
	"HE_LAGER_ERWEITERN",
	"HE_KRAEUTER_SAMMELN",
	"HE_GETIER_FANGEN",
	"HE_SPIELER_TRAINIEREN",
	"HE_GEHEIM_TREFFEN",
	"HE_SPIONAGE",
	"HE_SABOTAGE",
	"HE_PRUEGEL",
	"HE_GEB_VERKAUFEN",
	"HE_GEB_RENOVIEREN",
	"HE_GEB_VERMIETEN_DUMMY",
	"HE_GEB_UPGRADEN",
	"HE_GEB_RAUM_UPGRADEN",
	"HE_GEB_ABREISSEN",
	"HE_GEB_KAUFANGEBOT",
	"HE_SITZUNG",
	"HE_KREDIT",
	"HE_MEISTER_PRUEFUNG",
	"HE_MEISTER_PRUEFUNG_MSG",
	"HE_MEISTER_BESTANDEN",
	"HE_GELDBOTE",
	"HE_ERNTEN",
	"HE_STAMMTISCH_MSG",
	"HE_STAMMTISCH",
	"HE_GOTTESDIENST",
	"HE_PROZESS",
	"HE_DROHEN_MSG",
	"HE_DROHEN",
	"HE_ANSCHWAERZEN_MSG",
	"HE_BUCH_SCHREIBEN",
	"HE_ENTLASSEN",
	"HE_BEFOERDERN",
	"HE_PERSONAL_KUENDIGEN",
	"HE_PERSONAL_STEHLEN",
	"HE_PAMPHLET",
	"HE_FEST_MSG",
	"HE_FEST",
	"HE_GELAGE",
	"HE_KERKER_MEISTER_BESTECHEN",
	"HE_SIM_PERSONAL",
	"HE_MARKT_SUPERVISOR",
	"HE_ENTFUEHREN",
	"HE_SPIELER_ENTFUEHRT",
	"HE_LOESEGELD",
	"HE_EINBRUCH",
	"HE_GEB_SPIONAGE",
	"HE_WERBUNG",
	"HE_RANDOM_EVENT",
	"HE_STREIFE",
	"HE_RAZZIA",
	"HE_ERPRESSUNG",
	"HE_BELEIDIGUNG_MSG",
	"HE_BELEIDIGUNG",
	"HE_UEBERFALL",
	"HE_ANGRIFF",
	"HE_RANDOM_GESELLE",
	"HE_FURCHT_EINFLOESSEN",
	"HE_MISSION_SUPERVISOR",
	"HE_MISSION_DONE_MSG",
	"HE_EVT_GROSS_BRAND",
	"HE_EVT_BRAND",
	"HE_EVT_WIRBELSTURM",
	"HE_EVT_RAUBRITTER",
	"HE_EVT_KOMMENTARE",
	"HE_EVT_STADTFEST",
	"HE_EVT_SPENDE",
	"HE_EVT_BETEILIGUNG_MSG",
	"HE_EVT_BETEILIGUNG",
	"HE_EVT_SOELDNER_PLUENDERN",
	"HE_EVT_SOELDNER_MARODIEREN",
	"HE_EVT_PEST",
	"HE_ESKORTE_VERHINDERN",
	"HE_GELDSTRAFE",
	"HE_PRANGER",
	"HE_NACHWUCHS",
	"HE_BERUFSAUSBILDUNG",
	"HE_UNI",
	"HE_TALENT_SPIELER",
	"HE_TASCHENDIEB",
	"HE_SCHUTZGELD",
	"HE_SCHUTZGELD_MSG",
	"HE_BETRIEBS_PRUEFUNG",
	"HE_UMLAND_PATROL",
	"HE_SIM_UNFALL",
	"HE_PACHT",
	"HE_SIM_WIRTSHAUS",
	"HE_TITEL_VERGABE",
	"HE_AMT_VERGABE",
	"HE_BARDE",
	"HE_HEILEN",
	"HE_SIM_EINWANDERUNG",
	"HE_INIT_BETRIEB",
	"HE_GELIEBTE",
	"HE_SIM_KRANKHEITEN",
	"HE_DIE_PLAYER",
	"HE_KILL_PLAYER",
};

/* ADDRESS: GOLDTL 0x0067fcb8 */
/* ADDRESS: GOLD 0x00601050 */
/* ADDRESS: GOLDDE 0x0062a308 */
char hst_CommandNames[27][64] = {
	"FEST",
	"BELAGERUNG_START",
	"AUFSTAND",
	"BRAND",
	"WIRBELSTURM",
	"STADTKASSE",
	"VERMOEGEN_STEUER",
	"VERMOEGEN",
	"ANSEHEN_BEI_AMTSTRAEGERN",
	"KILL_PLAYER",
	"STRAFE_HINRICHTUNG",
	"STRAFE_KERKER",
	"AMTSTRAEGER_INVENTAR_PLUS",
	"GESETZ",
	"GESETZ_REL",
	"GLAUBENSWECHSEL",
	"AUFRUHR",
	"GILDENSITZE_BRACH",
	"NACHFRAGE",
	"SOELDNER_PLUENDERN",
	"SOELDNER_MARODIEREN",
	"FERNHANDEL_RAUBRITTER",
	"SPENDE_ANSEHEN",
	"BETEILIGUNG",
	"KOMMENTARE",
	"PEST",
	"INVENTAR_PLUS",
};

/* ADDRESS: GOLDTL 0x00680378 */
/* ADDRESS: GOLD 0x00601710 */
/* ADDRESS: GOLDDE 0x0062a9c8 */
char hst_ContextNames[15][64] = {
	"BUERGERMEISTER",
	"BISCHOF",
	"RND_GILDENMEISTER",
	"RND_AMTSTRAEGERIN",
	"RND_AMTSTRAEGER",
	"RND_AMTSPERSON",
	"REICHSTER_EINWOHNER",
	"BESTES_WIRTSHAUS",
	"GELD",
	"STADTKASSE",
	"RND_KIRCHENBERUF",
	"RND_REICH",
	"RND_NPC_EINWOHNER",
	"RND_HANDELSHERR",
	"RND_SPIELER",
};

/* ADDRESS: GOLDTL 0x00699b18 */
/* ADDRESS: GOLD 0x0061ade8 */
/* ADDRESS: GOLDDE 0x00644098 */
BuildingMotionSet ch_BuildingMotionSets[19] = {
	{20, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"gestik/kinn_kratzen", "gestik/kopf_kratzen", "gestik/bein_kratzen",
		"arbeit/mist_schaufeln", "arbeit/neufegen2", "arbeit/schweissab",
		"arbeit/schmieden", "", "",
		"spezial/runterbeug_such", "spezial/einhand_vom_tisch", "spezial/einhand_vom_tisch",
		"gestik/herranwinken", "gestik/gespraech1", "gestik/gespraech5",
		"gestik/gespraech6", "gestik/manipulieren_stehend", "gestik/zeigen",
		"gestik/kopf_nicken", "gestik/steh_noise7", "gestik/kopf_schuetteln",
		"gestik/durch_haar_fahr", "spezial/auf_tisch_legen", "spezial/meckern"
	}},
	{5, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"gestik/gespraech1", "gestik/kopf_nicken", "gestik/steh_noise7",
		"gestik/kopf_schuetteln", "gestik/durch_haar_fahr", "gestik/kinn_kratzen",
		"gestik/kopf_kratzen", "gestik/haende_reiben", "arbeit/schreiben"
	}},
	{7, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"sitzend/hinsetzen", "sitzend/aufstehen", "gestik/manipulieren_stehend",
		"gestik/kopf_schuetteln", "gestik/durch_haar_fahr", "gestik/bein_kratzen",
		"gestik/zeigen", "spezial/runterbeug_such", "spezial/einhand_vom_tisch",
		"arbeit/neufegen2", "", "",
		"gestik/gespraech1", "gestik/kopf_nicken", "gestik/steh_noise7"
	}},
	{6, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"sitzend/sitz_noise2", "sitzend/sitz_noise3", "sitzend/sitz_noise4",
		"sitzend/sitz_noise5", "sitzend/aufstehen", "sitzend/hinsetzen",
		"sitzend/wuerfeln", "spezial/meckern"
	}},
	{8, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"gestik/manipulieren_sitzend", "spezial/runterbeug_such", "spezial/einhand_vom_tisch",
		"spezial/auf_tisch_legen", "spezial/meckern", "",
		"sitzend/hinsetzen", "sitzend/aufstehen", "sitzend/sitz_noise3",
		"sitzend/sitz_noise4", "sitzend/sitz_noise5", "sitzend/sitzgespraech3",
		"gestik/gespraech1", "gestik/kopf_nicken", "gestik/steh_noise7",
		"gestik/kopf_schuetteln", "gestik/durch_haar_fahr", "gestik/kinn_kratzen",
		"gestik/kopf_kratzen", "gestik/bein_kratzen", "gestik/herranwinken",
		"gestik/gespraech5", "gestik/gespraech6", "gestik/zeigen"
	}},
	{14, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"sitzend/hinsetzen", "sitzend/aufstehen", "sitzend/sitz_noise3",
		"spezial/meckern", "spezial/runterbeug_such", "spezial/einhand_vom_tisch",
		"spezial/auf_tisch_legen", "arbeit/umruehren_auftisch", "",
		"sitzend/sitz_noise4", "sitzend/sitz_noise5", "gestik/zeigen",
		"gestik/kinn_kratzen", "gestik/kopf_kratzen", "gestik/bein_kratzen",
		"gestik/herranwinken", "gestik/gespraech1", "gestik/gespraech5",
		"gestik/gespraech6", "gestik/kopf_nicken", "gestik/steh_noise7",
		"gestik/kopf_schuetteln", "gestik/durch_haar_fahr", "gestik/manipulieren_stehend"
	}},
	{15, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"gestik/steh_noise9", "gestik/durch_haar_fahr", "spezial/einhand_vom_tisch",
		"arbeit/neufegen2", "arbeit/schweissab", "",
		"sitzend/hinsetzen", "sitzend/aufstehen", "sitzend/sitz_noise2",
		"sitzend/sitz_noise3", "sitzend/sitz_noise4", "sitzend/sitz_noise5",
		"gestik/bein_kratzen", "gestik/steh_noise7", "gestik/steh_noise8"
	}},
	{16, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"gestik/kopf_kratzen", "gestik/bein_kratzen", "arbeit/schoepfen"
	}},
	{18, {
		"sitzend/sitz_noise4", "sitzend/sitz_noise5", "gestik/gespraech1",
		"gestik/kopf_nicken", "gestik/steh_noise7", "gestik/kopf_schuetteln",
		"gestik/durch_haar_fahr", "gestik/zeigen", "gestik/kinn_kratzen",
		"gestik/kopf_kratzen", "gestik/bein_kratzen", "gestik/herranwinken",
		"gestik/gespraech5", "gestik/gespraech6", "gestik/manipulieren_hockend",
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"spezial/auf_tisch_legen", "spezial/in_andere_hand_geben", "spezial/runterbeug_such",
		"spezial/einhaendig_vom_boden_nehmen", "arbeit/schweissab", "arbeit/schmieden",
		"arbeit/schoepfen", "arbeit/metall_erhitzen", "arbeit/neufegen2",
		"gestik/manipulieren_stehend", "spezial/meckern", "spezial/einhand_vom_tisch",
		"sitzend/hinsetzen", "sitzend/aufstehen", "sitzend/sitz_noise3"
	}},
	{19, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"sitzend/hinsetzen", "sitzend/aufstehen", "sitzend/sitz_noise2",
		"sitzend/sitz_noise3", "sitzend/sitz_noise4", "sitzend/sitz_noise5",
		"sitzend/sitzgespraech1", "sitzend/sitzgespraech2", "sitzend/sitzgespraech3",
		"sitzend/sitzgespraech4", "sitzend/sitzgespraech5", "sitzend/sitzgespraech6",
		"sitzend/sitzgespraech7", "gestik/steh_noise7", "gestik/steh_noise8",
		"gestik/steh_noise9", "gestik/gespraech1", "gestik/kopf_nicken",
		"gestik/kopf_schuetteln", "gestik/durch_haar_fahr", "gestik/gespraech5"
	}},
	{9, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"spezial/runterbeug_such", "spezial/einhand_vom_tisch", "spezial/auf_tisch_legen",
		"gestik/zeigen", "gestik/gespraech1", "gestik/kopf_nicken",
		"gestik/steh_noise7", "gestik/kopf_schuetteln", "gestik/durch_haar_fahr"
	}},
	{13, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"arbeit/schreiben", "arbeit/schoepfen", "",
		"gestik/zeigen", "kampf/stechen", "kampf/streich"
	}},
	{21, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"spezial/einhand_vom_tisch", "spezial/runterbeug_such", "arbeit/schweissab",
		"arbeit/schmieden", "arbeit/saegen", "arbeit/hobeln",
		"arbeit/neufegen2", "", "",
		"sitzend/sitz_noise3", "sitzend/sitz_noise4", "sitzend/sitz_noise5",
		"gestik/kinn_kratzen", "gestik/kopf_kratzen", "gestik/zeigen",
		"gestik/kopf_nicken", "gestik/bein_kratzen", "gestik/herranwinken",
		"gestik/gespraech1", "gestik/gespraech5", "gestik/gespraech6",
		"gestik/steh_noise7", "gestik/kopf_schuetteln", "gestik/durch_haar_fahr",
		"gestik/manipulieren_hockend", "spezial/meckern", "spezial/auf_tisch_legen"
	}},
	{11, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"spezial/einhand_vom_tisch", "arbeit/schreiben", "arbeit/schoepfen",
		"arbeit/schmieden", "arbeit/schweissab", "arbeit/baumfaellen",
		"gestik/kinn_kratzen", "gestik/kopf_kratzen", "gestik/bein_kratzen",
		"gestik/herranwinken", "gestik/gespraech1", "gestik/gespraech5",
		"gestik/gespraech6", "gestik/jubeln", "spezial/meckern"
	}},
	{22, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"gestik/bein_kratzen", "gestik/herranwinken", "gestik/zeigen",
		"spezial/meckern", "spezial/runterbeug_such", "spezial/einhand_vom_tisch",
		"spezial/auf_tisch_legen", "arbeit/zapfen", "arbeit/umruehren_auftisch",
		"sitzend/hinsetzen", "sitzend/aufstehen", "sitzend/sitz_noise2",
		"sitzend/sitz_noise3", "sitzend/sitz_noise4", "sitzend/sitz_noise5",
		"sitzend/sitzgespraech1", "sitzend/sitzgespraech2", "sitzend/sitzgespraech3",
		"sitzend/sitzgespraech4", "sitzend/sitzgespraech5", "sitzend/sitzgespraech6",
		"sitzend/sitzgespraech7", "gestik/steh_noise7", "gestik/steh_noise8",
		"gestik/steh_noise9", "gestik/gespraech1", "gestik/gespraech5",
		"gestik/gespraech6", "gestik/kopf_nicken", "gestik/kopf_schuetteln",
		"gestik/durch_haar_fahr", "gestik/kinn_kratzen", "gestik/kopf_kratzen"
	}},
	{1, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"sitzend/hinsetzen", "sitzend/aufstehen", "sitzend/sitz_noise2",
		"sitzend/sitz_noise3", "sitzend/sitz_noise4", "sitzend/sitz_noise5",
		"gestik/steh_noise7", "gestik/steh_noise8", "gestik/steh_noise9",
		"gestik/gespraech1", "gestik/kopf_nicken", "gestik/kopf_schuetteln",
		"gestik/durch_haar_fahr", "gestik/gespraech5", "gestik/haende_reiben"
	}},
	{4, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen"
	}},
	{12, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen",
		"spezial/runterbeug_such", "spezial/einhand_vom_tisch", "arbeit/hacken",
		"arbeit/mist_schaufeln", "arbeit/schweissab", "",
		"gestik/manipulieren_stehend", "gestik/bein_kratzen", "gestik/manipulieren_hockend"
	}},
	{0, {
		"bewegung/dreh_90_links", "bewegung/dreh_90_rechts", "bewegung/gehen"
	}},
};

/* ADDRESS: GOLDTL 0x006819b8 */
/* ADDRESS: GOLD 0x00602d50 */
/* ADDRESS: GOLDDE 0x0062c008 */
MSX_LOCATION_TRACK_MAP msx_LocationTrackTable[45] = {
	{7, 0, -1, {"cd1\\LichtUndGnade.mp3", "cd1\\Moenchsgesang.mp3", "cd1\\Sakral.mp3", "cd2\\AmKuehlenGrabe.mp3"}},
	{2, 23, -1, {"cd1\\AufDemBall.mp3"}},
	{2, 20, -1, {"cd1\\FinsterePlaene.mp3", "cd1\\RuestetEuch.mp3", "cd1\\FinstererPriester.mp3"}},
	{2, 19, -1, {"cd1\\Rittersleut.mp3", "cd1\\Burgfraeulein.mp3"}},
	{2, 21, -1, {"cd2\\DerSeuchenzug.mp3", "cd1\\ImDunklenTann.mp3"}},
	{2, 24, -1, {"cd1\\AufDemBall.mp3"}},
	{2, 22, -1, {"cd1\\finsterePlaene.mp3"}},
	{22, 0, -1, {"cd1\\AufspielZumTanz.mp3", "cd1\\ZurSommerzeit.mp3", "cd2\\KraeuterUndPhiolen.mp3"}},
	{19, 0, -1, {"cd1\\RuestetEuch.mp3", "cd1\\ImDunklenTann.mp3", "cd1\\Flucht.mp3", "cd1\\Rittersleut.mp3"}},
	{4, 0, -1, {"cd1\\FinsterePlaene.mp3", "cd1\\Flucht.mp3", "cd2\\ImKerker.mp3", "cd1\\Hungerlohn.mp3"}},
	{16, 0, -1, {"cd1\\FinsterePlaene.mp3", "cd1\\flucht.mp3", "cd1\\Hungerlohn.mp3", "cd1\\ImDunklenTann.mp3"}},
	{11, 0, -1, {"cd1\\BeiDerQuelle.mp3", "cd1\\ImDunklenTann.mp3"}},
	{13, 0, 2, {"cd1\\Immerkalt.mp3"}},
	{13, 0, 3, {"cd1\\Immerkalt.mp3"}},
	{13, 0, -1, {"cd1\\Hungerlohn.mp3"}},
	{12, 0, 2, {"cd1\\Immerkalt.mp3"}},
	{12, 0, 3, {"cd1\\Immerkalt.mp3"}},
	{12, 0, -1, {"cd1\\Hungerlohn.mp3"}},
	{28, 0, -1, {""}},
	{14, 0, -1, {"cd2\\DasParfuem.mp3", "cd2\\DerFernhaendler.mp3", "cd2\\KraeuterUndPhiolen.mp3"}},
	{8, 0, -1, {"cd2\\KraeuterUndPhiolen.mp3", "cd2\\DasParfuem.mp3", "cd2\\DerFernhaendler.mp3"}},
	{6, 0, -1, {"cd2\\ArmerDelinquent.mp3", "cd2\\ImKerker.mp3"}},
	{18, 0, -1, {"cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{18, 0, 2, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{18, 0, 3, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{20, 0, -1, {"cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{20, 0, 2, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{20, 0, 3, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{21, 0, -1, {"cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{21, 0, 2, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{21, 0, 3, {"cd1\\ImmerKalt.mp3", "cd1\\DieTaeglichMueh.mp3", "cd1\\Hungerlohn.mp3", "cd2\\AufDemMarkt.mp3"}},
	{5, 0, -1, {"cd2\\DerFernhaendler.mp3", "cd2\\ZumGutenEnd.mp3", "cd1\\mauerundtor.mp3"}},
	{9, 0, -1, {"cd2\\DerFernhaendler.mp3", "cd2\\ZumGutenEnd.mp3", "cd1\\mauerundtor.mp3"}},
	{15, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3", "cd1\\mauerundtor.mp3"}},
	{23, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{24, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{25, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{26, 0, -1, {"cd1\\AufDemBall.mp3", "cd2\\Hochzeit.mp3"}},
	{29, 0, -1, {"CD3\\DuestresGemaeuer.mp3", "CD3\\DunkleMondesnacht.mp3", "CD2\\AmKuehlenGrabe.mp3", "CD1\\FinstrerPriester.mp3", "CD3\\Grabesklang.mp3", "CD2\\DerSeuchenzug.mp3"}},
	{31, 0, -1, {"CD3\\DerStolzenTraum.mp3", "CD3\\Vagabundentanz.mp3", "CD3\\SchmerzlichErinnerung.mp3", "CD1\\ImDunklenTann.mp3", "CD1\\BeiDerQuelle.mp3", "CD1\\AufspielZumTanz.mp3"}},
	{32, 0, -1, {"CD3\\MitFlinkemStich.mp3", "CD3\\Medley.mp3", "CD2\\DasParfum.mp3", "CD2\\DerFernhaendler.mp3", "CD2\\Hochzeit.mp3", "CD1\\AufDemBall.mp3"}},
	{30, 587, -1, {"CD2\\ZumGutenEnd.mp3", "cd2\\DasParfuem.mp3", "cd2\\KraeuterUndPhiolen.mp3", "CD2\\DerFernhaendler.mp3"}},
	{30, 598, -1, {"CD3\\BurgUndFeste.mp3", "CD3\\Heldenglanz.mp3", "CD2\\Krieg.mp3", "CD2\\Satisfaktion.mp3", "CD1\\AufDenStrassen.mp3", "CD1\\FinsterePlaene.mp3"}},
	{30, 614, -1, {"CD2\\ArmerDelinquent.mp3", "CD2\\DerSeuchenzug.mp3", "CD1\\FinstererPriester.mp3", "CD1\\FinsterePlaene.mp3", "CD1\\AufDemBall.mp3", "CD3\\Heldenglanz.mp3"}},
	{0, 0, -1, {""}},
};

/* ADDRESS: GOLDTL 0x00688118 */
/* ADDRESS: GOLD 0x006094b0 */
/* ADDRESS: GOLDDE 0x00632768 */
IdGroup msx_LocationTrackGroups[26] = {
	{{7, 0, 0, 0}, "", -20, 0, 0},
	{{2, 0, 0, 0}, "", -20, 0, 0},
	{{22, 0, 0, 0}, "", -20, 0, 0},
	{{19, 0, 0, 0}, "", -20, 0, 0},
	{{4, 0, 0, 0}, "", -20, 0, 0},
	{{16, 0, 0, 0}, "", -20, 0, 0},
	{{11, 0, 0, 0}, "", -20, 0, 0},
	{{13, 0, 0, 0}, "", -20, 0, 0},
	{{12, 0, 0, 0}, "", -20, 0, 0},
	{{28, 0, 0, 0}, "", -20, 0, 0},
	{{14, 8, 0, 0}, "", -20, 0, 0},
	{{6, 0, 0, 0}, "", -20, 0, 0},
	{{18, 20, 21, 0}, "", -20, 0, 0},
	{{5, 0, 0, 0}, "", -20, 0, 0},
	{{9, 0, 0, 0}, "", -20, 0, 0},
	{{15, 0, 0, 0}, "", -20, 0, 0},
	{{23, 0, 0, 0}, "", -20, 0, 0},
	{{24, 0, 0, 0}, "", -20, 0, 0},
	{{25, 0, 0, 0}, "", -20, 0, 0},
	{{26, 0, 0, 0}, "", -20, 0, 0},
	{{29, 0, 0, 0}, "", -20, 0, 0},
	{{31, 0, 0, 0}, "", -20, 0, 0},
	{{32, 0, 0, 0}, "", -20, 0, 0},
	{{30, 0, 0, 0}, "", -20, 0, 0},
	{{9876, 0, 0, 0}, "", -20, 0, 0},
	{{0, 0, 0, 0}, "", 0, 0, 0},
};

/* ADDRESS: GOLDTL 0x006aa0b0 */
/* ADDRESS: GOLD 0x0062afa0 */
/* ADDRESS: GOLDDE 0x00654258 */
BuildingHours gm_BuildingHoursTable[19] = {
	{5, 9, 20, 0},
	{6, 7, 22, 0},
	{8, 9, 20, 0},
	{9, 9, 20, 0},
	{14, 9, 20, 0},
	{15, 6, 22, 0},
	{18, 9, 20, 0},
	{19, 9, 20, 0},
	{20, 9, 20, 0},
	{21, 9, 20, 0},
	{22, 12, 23, 0},
	{23, 7, 22, 0},
	{24, 7, 22, 0},
	{25, 7, 22, 0},
	{26, 7, 22, 0},
	{32, 9, 20, 0},
	{31, 9, 20, 0},
	{29, 9, 20, 0},
	{0, 0, 0, 0},
};

/* ADDRESS: GOLDTL 0x006960a8 */
/* ADDRESS: GOLD 0x00617378 */
/* ADDRESS: GOLDDE 0x00640628 */
HEAD_SET g_SpyHeadSets[3] = {
	{0, "spion_MEDIUM", {255, 255, 255, 255}},
	{0, "spion2_MEDIUM", {255, 255, 255, 255}},
	{0, "spion2_MEDIUM", {255, 255, 255, 255}},
};

/* ADDRESS: GOLDTL 0x00696540 */
/* ADDRESS: GOLD 0x00617810 */
/* ADDRESS: GOLDDE 0x00640ac0 */
float gm_BuildingOpenHours[4] = {
	8.0f,
	7.0f,
	8.0f,
	9.0f,
};

/* ADDRESS: GOLDTL 0x00696550 */
/* ADDRESS: GOLD 0x00617820 */
/* ADDRESS: GOLDDE 0x00640ad0 */
float gm_BuildingCloseHours[4] = {
	20.0f,
	21.0f,
	20.0f,
	19.0f,
};

/* ADDRESS: GOLDTL 0x00696560 */
/* ADDRESS: GOLD 0x00617830 */
/* ADDRESS: GOLDDE 0x00640ae0 */
SeasonKindRecord gm_SeasonKindRecords[10] = {
	{0, 0.0f, 0x1},
	{1, 40.0f, 0x10},
	{2, 15.0f, 0x10},
	{3, 20.0f, 0x10},
	{4, 10.0f, 0x4},
	{5, 0.0f, 0x8},
	{6, 8.0f, 0x8},
	{7, 5.0f, 0x8},
	{8, 3.0f, 0x4},
	{9, 12.0f, 0x10},
};

/* ADDRESS: GOLDTL 0x006a2528 */
/* ADDRESS: GOLD 0x006237d8 */
/* ADDRESS: GOLDDE 0x0064ca60 */
CameraPreset d3_CameraPosPresets[3] = {
	{1200.0f, -0.9f},
	{650.0f, -0.4712389f},
	{190.0f, -0.10471976f},
};

/* ADDRESS: GOLDTL 0x006a2540 */
/* ADDRESS: GOLD 0x006237f0 */
/* ADDRESS: GOLDDE 0x0064ca78 */
CameraPreset d3_CameraDirPresets[3] = {
	{1200.0f, -0.9f},
	{1800.0f, -1.0821041f},
	{2400.0f, -1.0471976f},
};
