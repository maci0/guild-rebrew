/*
 * Reconstruction of the native body at 0x00547770.
 *
 * Building-mix driven economic command selection. The function counts 256
 * building records by type and ownership, derives zahl command slot from the
 * world counter modulo five, applies randomised thresholds to pick one of the
 * counted groups, then creates or polls the request and serialises the
 * resulting command.
 *
 * The five case blocks share zahl shape: zahl mask of scarce-group bits, an optional
 * zero-count mask, zahl random pick against the threshold, then one command per
 * set bit.
 */

/* clang-format off */
#include <string.h>
/* clang-format on */
extern float flt_4_0;

typedef int i32;
typedef unsigned int u32;
typedef unsigned short u2;
typedef unsigned char u8;
typedef unsigned int u4;

typedef struct {
	u8 kind;
	u8 unknown01[0x246];
	u8 level;
	u8 unknown248[5];
} BuildingProtoEntry;
extern u8* lpGebaeudePROT;
extern char* lpGebaeudeINST;
extern char* gm_CityEntity;
extern int gm_DifficultyLevel;
extern int gm_GameTime;
extern unsigned char gm_ActiveTownIndex;

extern void* memset(void* p, int v, u32 n);
int rand(void);

int gm_RandomMod();
float gm_RandomFloat01();
int cm_GetCommandStatus();
int cm_GetCommandResult();
int cm_BeginPacketFieldDelta();
int cm_AppendPacketFieldDelta();
int cm_RequestAllocSpieler();
int cm_RequestMoveCredits();
int cm_RequestChangeAttribute();
int gm_GetRangeStatId();
int gm_CalculateGebaeudeValue();
int gm_GetTypeProductValue();
int cm_StepCommandQueue();
int gm_ReplenishPersonFunds();

#define REC_SIZE 0xa9

#define FIND_REC(T)                                                                                                    \
	gebaeude_rec = (u8*) lpGebaeudeINST;                                                                               \
	proto_base = lpGebaeudePROT;                                                                                       \
	stadt_id = (u2*) gm_CityEntity;                                                                                    \
	for (scan_i = 0; scan_i < 0x100; scan_i++, gebaeude_rec += REC_SIZE) {                                             \
		if (*gebaeude_rec != 0) {                                                                                      \
			proto_eintrag = (u8*) &((BuildingProtoEntry*) proto_base)[*gebaeude_rec];                                  \
			if (*proto_eintrag == (T)) {                                                                               \
				besitzer_id = *(u2*) (gebaeude_rec + 0x27);                                                            \
				if ((besitzer_id == 0xffff) || (besitzer_id == *stadt_id)) {                                           \
					break;                                                                                             \
				}                                                                                                      \
			}                                                                                                          \
		}                                                                                                              \
	}

#if defined(REBREW_GOLDDETL)
#define IMM_SLOT_F0C 0x79cd4c
#else
#define IMM_SLOT_F0C 0x7f4cac
#endif

/* ADDRESS: GOLDTL 0x00547770 */
/* ADDRESS: GOLD 0x0053f910 */
/* ADDRESS: GOLDDETL 0x0052dcd0 */
/* ADDRESS: GOLDDE 0x0053f6b0 */
void ai_SpawnRoundImmigrants(void)
{
	int stadt_zaehler[33];
	int typ_zaehler[33];
	float schwelle;
	int fremd_typ7 = 0;
	int stadt_typ7_frei = 0;
	int kommando_wahl;
	int runden_slot;
	int zahl;
	int zahl_b;
	int zahl_c;
	int schwierigkeit;
	int i_loop;
	int scan_i;
	int befehl_id;
	int stufe;
	int kredit_betrag;
	int* ergebnis;
	int los_index;
	int vorrat;
	float anteil_18;
	float anteil_21;
	float anteil_20;
	float anteil_14;
	u8* gebaeude_rec;
	u8* proto_base;
	u8* proto_eintrag;
	u2 besitzer_id;
	u2* stadt_id;
	int knappe_maske;
	int leer_maske;

	schwierigkeit = gm_DifficultyLevel;
	schwierigkeit = schwierigkeit > 4 ? 4 : schwierigkeit <= 0 ? 0 : schwierigkeit;
	zahl = gm_GameTime / 4 + 1;
	schwelle = (float) zahl / ((float) zahl + ((float*) &flt_4_0)[schwierigkeit]);
	gm_ReplenishPersonFunds();
	memset(typ_zaehler, 0, 0x84);
	memset(stadt_zaehler, 0, 0x84);
	gebaeude_rec = (u8*) lpGebaeudeINST;
	proto_base = lpGebaeudePROT;
	for (i_loop = 0; i_loop < 0x100; i_loop++, gebaeude_rec += REC_SIZE) {
		if (*gebaeude_rec != 0) {
			proto_eintrag = (u8*) &((BuildingProtoEntry*) proto_base)[*gebaeude_rec];
			if (*proto_eintrag < 0x21) {
				typ_zaehler[*proto_eintrag]++;
				besitzer_id = *(u2*) (gebaeude_rec + 0x27);
				stadt_id = (u2*) gm_CityEntity;
				proto_base = lpGebaeudePROT;
				if ((besitzer_id == 0xffff) || (besitzer_id == *stadt_id)) {
					stadt_zaehler[*proto_eintrag]++;
				}
				else if (*proto_eintrag == 7) {
					if (*(u8*) ((u32) besitzer_id * 0x21c + IMM_SLOT_F0C) == 0) {
						stadt_typ7_frei++;
					}
					else {
						fremd_typ7++;
					}
				}
			}
		}
	}
	runden_slot = gm_GameTime % 5;
	if (runden_slot == 1) {
		zahl = typ_zaehler[4] - stadt_zaehler[4];
		zahl_c = typ_zaehler[16] - stadt_zaehler[16];
		zahl_b = typ_zaehler[19] - stadt_zaehler[19];
		knappe_maske = 0;
		leer_maske = 0;
		kommando_wahl = 0;
		if (zahl < 3) {
			knappe_maske |= 1;
		}
		if (zahl == 0) {
			leer_maske |= 1;
		}
		if (zahl_b < 3) {
			knappe_maske |= 2;
		}
		if (zahl_b == 0) {
			leer_maske |= 2;
		}
		if (zahl_c < 3) {
			knappe_maske |= 4;
		}
		if (zahl_c == 0) {
			leer_maske |= 4;
		}
		if (leer_maske != 0) {
			los_index = (u2) gm_RandomMod(3);
			i_loop = 3;
			while (i_loop != 0) {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					kommando_wahl = knappe_maske;
					break;
				}
				los_index = ((los_index + 1) % 3);
				i_loop--;
			}
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			if ((zahl + zahl_c > zahl_b * 2) && ((knappe_maske & 2) != 0)) {
				kommando_wahl = 2;
			}
			else if (zahl + zahl_c < zahl_b * 2) {
				if (zahl < zahl_c) {
					if ((knappe_maske & 1) != 0) {
						kommando_wahl = 1;
					}
				}
				else if ((knappe_maske & 4) != 0) {
					kommando_wahl = 4;
				}
			}
			else {
				kommando_wahl = 1 << gm_RandomMod(3);
			}
		}
		if ((knappe_maske & kommando_wahl) != 0) {
			if (kommando_wahl == 1) {
				if (typ_zaehler[4] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0xb) * 2;
					stufe = 6;
				}
				else {
					FIND_REC(4);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xb, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if (kommando_wahl == 2) {
				if (typ_zaehler[19] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x2c) * 2;
					stufe = 0x39;
				}
				else {
					FIND_REC(0x13);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xa, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				kredit_betrag = gm_GetTypeProductValue(0x27) * 2;
				stufe = 0x2d;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, 0);
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta(ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 2) {
		anteil_18 = typ_zaehler[18] > 0 ? (float) stadt_zaehler[18] / (float) typ_zaehler[18] : 0.0f;
		anteil_21 = typ_zaehler[21] > 0 ? (float) stadt_zaehler[21] / (float) typ_zaehler[21] : 0.0f;
		anteil_20 = typ_zaehler[20] > 0 ? (float) stadt_zaehler[20] / (float) typ_zaehler[20] : 0.0f;
		anteil_14 = typ_zaehler[14] > 0 ? (float) stadt_zaehler[14] / (float) typ_zaehler[14] : 0.0f;
		zahl = typ_zaehler[20];
		knappe_maske = 0;
		leer_maske = 0;
		if ((typ_zaehler[18] < 3) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (typ_zaehler[18] == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[21] < 3) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 2;
			if (typ_zaehler[21] == 0) {
				leer_maske |= 2;
			}
		}
		if ((zahl < 3) || (anteil_20 >= 0.5f)) {
			knappe_maske |= 4;
			if (zahl == 0) {
				leer_maske |= 4;
			}
		}
		if ((typ_zaehler[14] < 3) || (anteil_14 >= 0.5f)) {
			knappe_maske |= 8;
			if (typ_zaehler[14] == 0) {
				leer_maske |= 8;
			}
		}
		if (leer_maske == 0) {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(4);
			i_loop = 4;
			do {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					break;
				}
				i_loop--;
				los_index = ((los_index + 1) % 4);
			} while (i_loop != 0);
		}
		else {
			knappe_maske = leer_maske;
		}
		for (scan_i = 0; scan_i < 4; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			if ((knappe_maske & (1 << scan_i)) == 1) {
				if (typ_zaehler[18] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x29) * 2;
					stufe = gm_GetRangeStatId(1, 1);
				}
				else {
					FIND_REC(0x12);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(1, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (typ_zaehler[21] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x32) * 2;
					stufe = gm_GetRangeStatId(3, 1);
				}
				else {
					FIND_REC(0x15);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(3, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 4) {
				if (zahl < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x2f) * 2;
					stufe = gm_GetRangeStatId(2, 1);
				}
				else {
					FIND_REC(0x14);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(2, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 8) {
				if (typ_zaehler[14] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x21) * 2;
					stufe = gm_GetRangeStatId(5, 1);
				}
				else {
					FIND_REC(0xe);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(5, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, gm_RandomMod(2));
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta(ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 3) {
		anteil_18 = typ_zaehler[8] > 0 ? (float) stadt_zaehler[8] / (float) typ_zaehler[8] : 0.0f;
		anteil_21 = typ_zaehler[22] > 0 ? (float) stadt_zaehler[22] / (float) typ_zaehler[22] : 0.0f;
		zahl = typ_zaehler[8];
		knappe_maske = 0;
		leer_maske = 0;
		if ((zahl < 3) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (zahl == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[22] < 3) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 2;
			if (typ_zaehler[22] == 0) {
				leer_maske |= 2;
			}
		}
		if (leer_maske != 0) {
			knappe_maske = leer_maske;
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(2);
			i_loop = 2;
			do {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					break;
				}
				i_loop--;
				los_index = ((los_index + 1) % 2);
			} while (i_loop != 0);
		}
		for (scan_i = 0; scan_i < 2; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			if ((knappe_maske & (1 << scan_i)) == 1) {
				if (zahl < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x17) * 2;
					stufe = gm_GetRangeStatId(6, 1);
				}
				else {
					FIND_REC(8);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(6, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (typ_zaehler[22] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x35) * 2;
					stufe = gm_GetRangeStatId(4, 1);
				}
				else {
					FIND_REC(0x16);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(4, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, gm_RandomMod(2));
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta(ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 0) {
		anteil_18 = typ_zaehler[9] > 0 ? (float) stadt_zaehler[9] / (float) typ_zaehler[9] : 0.0f;
		anteil_21 = typ_zaehler[5] > 0 ? (float) stadt_zaehler[5] / (float) typ_zaehler[5] : 0.0f;
		zahl = typ_zaehler[9];
		knappe_maske = 0;
		leer_maske = 0;
		vorrat = gm_RandomMod(2) & 0xffff;
		if ((zahl < 2) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (zahl == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[7] < 2) || ((typ_zaehler[7] < 3) && ((stadt_typ7_frei == 0) || (fremd_typ7 == 0)))) {
			knappe_maske |= 2;
			if (typ_zaehler[7] == 0) {
				leer_maske |= 2;
			}
		}
		if ((typ_zaehler[5] < 2) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 4;
			if (typ_zaehler[5] == 0) {
				leer_maske |= 4;
			}
		}
		if (leer_maske != 0) {
			knappe_maske = leer_maske;
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(3);
			for (i_loop = 3; i_loop != 0; i_loop--) {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					break;
				}
				los_index = ((los_index + 1) % 3);
			}
		}
		for (scan_i = 0; scan_i < 3; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			if ((knappe_maske & (1 << scan_i)) == 1) {
				if (zahl < 2) {
					kredit_betrag = gm_GetTypeProductValue(0x1a) * 2;
					stufe = gm_GetRangeStatId(8, 1);
				}
				else {
					FIND_REC(9);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(8, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (stadt_typ7_frei < fremd_typ7) {
					vorrat = 0;
				}
				else if (stadt_typ7_frei > fremd_typ7) {
					vorrat = 1;
				}
				FIND_REC(7);
				if (scan_i < 0x100) {
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(7, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
				else if (typ_zaehler[7] < 2) {
					kredit_betrag = gm_GetTypeProductValue(0x14) * 2;
					stufe = gm_GetRangeStatId(7, 1);
				}
				else {
					kredit_betrag = gm_GetTypeProductValue(0x15) * 2;
					stufe = gm_GetRangeStatId(7, 3);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 4) {
				if (typ_zaehler[5] < 1) {
					kredit_betrag = gm_GetTypeProductValue(0xe) * 2;
					stufe = gm_GetRangeStatId(9, 1);
				}
				else {
					FIND_REC(5);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(9, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, gm_RandomMod(2));
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta(ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_AppendPacketFieldDelta(1, 1, 0xc, &vorrat);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	if (runden_slot == 4) {
		anteil_18 = typ_zaehler[32] > 0 ? (float) stadt_zaehler[32] / (float) typ_zaehler[32] : 0.0f;
		anteil_21 = typ_zaehler[31] > 0 ? (float) stadt_zaehler[31] / (float) typ_zaehler[31] : 0.0f;
		anteil_20 = typ_zaehler[29] > 0 ? (float) stadt_zaehler[29] / (float) typ_zaehler[29] : 0.0f;
		knappe_maske = 0;
		leer_maske = 0;
		if ((typ_zaehler[32] < 3) || (anteil_18 >= 0.5f)) {
			knappe_maske |= 1;
			if (typ_zaehler[32] == 0) {
				leer_maske |= 1;
			}
		}
		if ((typ_zaehler[31] < 3) || (anteil_21 >= 0.5f)) {
			knappe_maske |= 2;
			if (typ_zaehler[31] == 0) {
				leer_maske |= 2;
			}
		}
		if ((typ_zaehler[29] < 3) || (anteil_20 >= 0.5f)) {
			knappe_maske |= 4;
			if (typ_zaehler[29] == 0) {
				leer_maske |= 4;
			}
		}
		if (leer_maske != 0) {
			knappe_maske = leer_maske;
		}
		else {
			if (gm_RandomFloat01() > schwelle) {
				return;
			}
			los_index = (u2) gm_RandomMod(3);
			for (i_loop = 3; i_loop != 0; i_loop--) {
				if ((knappe_maske & (1 << los_index)) != 0) {
					knappe_maske = 1 << los_index;
					break;
				}
				los_index = ((los_index + 1) % 3);
			}
		}
		for (scan_i = 0; scan_i < 3; scan_i++) {
			if (knappe_maske == 0) {
				break;
			}
			los_index = 0;
			if ((knappe_maske & (1 << scan_i)) == 1) {
				los_index = (u2) gm_RandomMod(2);
				if (typ_zaehler[32] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x51) * 2;
					stufe = gm_GetRangeStatId(0xf, 1);
				}
				else {
					FIND_REC(0x20);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xf, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 2) {
				if (typ_zaehler[31] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x4e) * 2;
					stufe = gm_GetRangeStatId(0xe, 1);
				}
				else {
					FIND_REC(0x1f);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xe, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else if ((knappe_maske & (1 << scan_i)) == 4) {
				if (typ_zaehler[29] < 3) {
					kredit_betrag = gm_GetTypeProductValue(0x48) * 2;
					stufe = gm_GetRangeStatId(0xd, 1);
				}
				else {
					FIND_REC(0x1d);
					if (scan_i >= 0x100) {
						return;
					}
					kredit_betrag = gm_CalculateGebaeudeValue(gebaeude_rec, 0x64) * 2;
					stufe = gm_GetRangeStatId(0xd, (u32) ((BuildingProtoEntry*) proto_eintrag)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			befehl_id = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, stufe, 0, los_index);
			if (befehl_id != -1) {
				while (1) {
					if (cm_GetCommandStatus(befehl_id) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(befehl_id) == 1) {
				int two = 2;
				ergebnis = (int*) cm_GetCommandResult(befehl_id);
				cm_RequestMoveCredits(ergebnis[1], -1, gm_ActiveTownIndex, kredit_betrag);
				cm_BeginPacketFieldDelta(ergebnis, ergebnis[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	return;
}
