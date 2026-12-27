#include "../../Units/Error/error.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "Units/d3/d3_storage.h"
#include "Units/units_storage.h"
#include "rebrew_globals.h"
#include "rebrew_types.h"
#if !defined(REBREW_SERVER)
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_07.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/head_set.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/predigt_collection.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/tax_slots.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/client_types.h"

#include <io.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#if defined(REBREW_SERVER)
extern int gm_RandomMod(unsigned short range);
#else
extern unsigned short gm_RandomMod(unsigned short range);
#endif
unsigned int gm_AllocSpieler(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
/* Worker role byte in each entity slot. */
unsigned short* gm_QueryEntities(int, int, ...);

#if !defined(REBREW_SERVER)
int gm_ShapeBankIndex = 0;
int gm_HeadIconCount = 0;
char* gm_HeadIconEntries = 0;
int gm_QueuedCommandCount = 0;
float gm_CityPopulation = 0.0f;
float gm_TargetCityPopulation = 0.0f;
float gm_PrevCityPopulation = 0.0f;
float gm_ReferenceCityPopulation = 0.0f;
/* ADDRESS: GOLDTL 0x006905b8 */
/* ADDRESS: GOLD 0x00611888 */
/* ADDRESS: GOLDDETL 0x0063ab38 */
HEAD_SET gm_BoyHeadSet = {0, "junge_JUNGE", {255, 255, 255, 255}};

/* ADDRESS: GOLDTL 0x00690600 */
/* ADDRESS: GOLD 0x006118d0 */
/* ADDRESS: GOLDDETL 0x0063ab80 */
HEAD_SET gm_GirlHeadSet = {0, "maedchen_MAEDCHEN", {255, 255, 255, 255}};

/* ADDRESS: GOLDTL 0x00690648 */
/* ADDRESS: GOLD 0x00611918 */
/* ADDRESS: GOLDDETL 0x0063abc8 */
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
/* ADDRESS: GOLDDETL 0x0063b518 */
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
/* ADDRESS: GOLDDETL 0x0063be68 */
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
/* ADDRESS: GOLDDETL 0x0063d7a8 */
HEAD_SET gm_FemaleHeadSets[95] = {
	{33, "feldarbeiterin_FRAU", {255, 255, 255, 255}}, {32, "feldarbeiterin_FRAU", {255, 255, 255, 255}},
	{31, "holzfaellerin_FRAU", {255, 255, 255, 255}},  {46, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{47, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {48, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{49, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {50, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{51, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {64, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{65, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {66, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{67, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {68, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{69, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {58, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{59, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {60, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{61, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {62, "handwerkerin3_FRAU", {255, 255, 255, 255}},
	{63, "handwerkerin3_FRAU", {255, 255, 255, 255}},  {70, "magd_FRAU", {255, 255, 255, 255}},
	{71, "magd_FRAU", {255, 255, 255, 255}},           {72, "magd_FRAU", {255, 255, 255, 255}},
	{73, "magd_FRAU", {255, 255, 255, 255}},           {74, "magd_FRAU", {255, 255, 255, 255}},
	{75, "magd_FRAU", {255, 255, 255, 255}},           {34, "buergerin3_FRAU", {255, 255, 255, 255}},
	{35, "buergerin3_FRAU", {255, 255, 255, 255}},     {36, "buergerin3_FRAU", {255, 255, 255, 255}},
	{37, "buergerin3_FRAU", {255, 255, 255, 255}},     {38, "buergerin3_FRAU", {255, 255, 255, 255}},
	{39, "buergerin3_FRAU", {255, 255, 255, 255}},     {19, "Bauerin_FRAU", {255, 255, 255, 255}},
	{20, "bauerin_FRAU", {255, 255, 255, 255}},        {21, "bauerin_FRAU", {255, 255, 255, 255}},
	{22, "bauerin_FRAU", {255, 255, 255, 255}},        {23, "bauerin_FRAU", {255, 255, 255, 255}},
	{24, "bauerin_FRAU", {255, 255, 255, 255}},        {1, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{2, "zigeunerin_FRAU", {255, 255, 255, 255}},      {3, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{4, "zigeunerin_FRAU", {255, 255, 255, 255}},      {5, "zigeunerin_FRAU", {255, 255, 255, 255}},
	{6, "zigeunerin_FRAU", {255, 255, 255, 255}},      {40, "minerin2_FRAU", {255, 255, 255, 255}},
	{41, "minerin2_FRAU", {255, 255, 255, 255}},       {42, "minerin2_FRAU", {255, 255, 255, 255}},
	{43, "minerin2_FRAU", {255, 255, 255, 255}},       {44, "minerin2_FRAU", {255, 255, 255, 255}},
	{45, "minerin2_FRAU", {255, 255, 255, 255}},       {52, "buergerin_FRAU", {255, 255, 255, 255}},
	{53, "buergerin_FRAU", {255, 255, 255, 255}},      {54, "buergerin_FRAU", {255, 255, 255, 255}},
	{55, "buergerin_FRAU", {255, 255, 255, 255}},      {56, "buergerin_FRAU", {255, 255, 255, 255}},
	{57, "buergerin_FRAU", {255, 255, 255, 255}},      {25, "buergerin2_FRAU", {255, 255, 255, 255}},
	{26, "buergerin2_FRAU", {255, 255, 255, 255}},     {27, "buergerin2_FRAU", {255, 255, 255, 255}},
	{28, "buergerin2_FRAU", {255, 255, 255, 255}},     {29, "buergerin2_FRAU", {255, 255, 255, 255}},
	{30, "buergerin2_FRAU", {255, 255, 255, 255}},     {7, "buergerin2_FRAU", {255, 255, 255, 255}},
	{8, "buergerin2_FRAU", {255, 255, 255, 255}},      {9, "buergerin2_FRAU", {255, 255, 255, 255}},
	{10, "buergerin2_FRAU", {255, 255, 255, 255}},     {11, "buergerin2_FRAU", {255, 255, 255, 255}},
	{12, "buergerin2_FRAU", {255, 255, 255, 255}},     {89, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{90, "schneiderin3_FRAU", {255, 255, 255, 255}},   {91, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{92, "schneiderin3_FRAU", {255, 255, 255, 255}},   {93, "schneiderin3_FRAU", {255, 255, 255, 255}},
	{94, "schneiderin3_FRAU", {255, 255, 255, 255}},   {0, "minerin_FRAU", {255, 255, 255, 255}},
};

/* Unreferenced patrician head set tables present in all 4 client originals. */
HEAD_SET gm_PatricianMaleHeadSets[40] = {
	{0, "patrizier_MANN2", {255, 255, 255, 255}},
};

HEAD_SET gm_PatricianFemaleHeadSets[40] = {
	{0, "patrizierin_FRAU", {255, 255, 255, 255}},
};

/* ADDRESS: GOLDTL 0x006960a8 */
/* ADDRESS: GOLD 0x00617378 */
/* ADDRESS: GOLDDETL 0x00640628 */
HEAD_SET gm_SpyHeadSets[3] = {
	{0, "spion_MEDIUM", {255, 255, 255, 255}},
	{0, "spion2_MEDIUM", {255, 255, 255, 255}},
	{0, "spion2_MEDIUM", {255, 255, 255, 255}},
};

#pragma intrinsic(memcpy, memset)
/* --- gm_city_stats.c --- */
typedef struct {
	unsigned char count;
	char pad[3];
	int value;
	char tail[0x10];
} CellStat;

/* SIZE 0x24 */
typedef struct {
	char pad0[0xc];
	int amount;
	char pad10[0x24 - 0x10];
} Offer;

#if !defined(REBREW_SERVER)
float gm_CityPopulationSlope;
GRAPH_SAMPLE gm_CityHistorySamples[16];
#else
extern GRAPH_SAMPLE gm_CityHistorySamples[16];
#endif

char d3sm_3D2SuperMap(char*, int, int*, int*, int*);
char* gm_StartFilteredEntitySearch(int, int, ...);
char* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(void* e, int k);
void d3_GridPointToWorld(char*, int, int, int);

/* ADDRESS: GOLDDETL 0x004e6470 */
/* ADDRESS: GOLDDE 0x004f82a0 */
void gm_ResetCityStats(void)
{
	memset(&(*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState)), 0, 36);
	memset(sim_Globals.gm_RoundTaxStatHistory, 0, 340);
	memset(sim_Globals.gm_SimCityStatsRecord, 0, 104);
	memset(((char*) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))), 0, 1536);
	memset(((char*) gm_CityHistorySamples), 0, 320);
	memset(sim_Globals.gm_CityStatsBuffer, 0, 40);
	(*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState)).head = -1;
	(*(int*) &gm_CityPopulation) = 0;
}

/* ADDRESS: GOLDDETL 0x004e64d0 */
/* ADDRESS: GOLDDE 0x004f8300 */
int gm_PosToStatsGrid(char* position, int* column, int* row)
{
	char* g;
	int div;
	int tmp;

	g = (*(char**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0));
	div = *(int*) (g + 0x20) / 8;
	if (d3sm_3D2SuperMap(g, (int) position, column, row, &tmp) != 0) {
		*column /= div;
		*row /= div;
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004fa750 */
/* ADDRESS: GOLDDETL 0x004e6530 */
/* ADDRESS: GOLDDE 0x004f8360 */
void gm_UpdateBuildingGridStats(void)
{
	float values[64];
	BUILDING_RECORD* e;
	int x;
	int y;
	int i;
	int j;
	int t;
	int index;
	CellStat* row;
	CellStat* q;
	row = ((CellStat(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0x4))[0];
	memset(values, 0, sizeof(values));
	do {
		q = row;
		j = 8;
		do {
			q->count = 0;
			q++;
		} while (--j);
		row = q;
	} while ((int) row < (int) ((CellStat(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0x4)) + 0x600);
	e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 6);
	while (e != 0) {
		if (e->scene_object.p != 0 && gm_PosToStatsGrid(e->scene_object.p + 0x4c, &x, &y) != 0) {
			index = x * 8 + y;
			t = gm_CalculateGebaeudeValue(e, e->condition_percent.s8);
			((CellStat*) ((CellStat(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0x4)))[index].count++;
			values[index] = t;
		}
		e = (BUILDING_RECORD*) gm_FindNextFilteredEntity();
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			if (((CellStat(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0x4))[i][j].count != 0) {
				((CellStat(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0x4))[i][j].value =
					(values[i * 8 + j] / ((CellStat(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0x4))[i][j].count);
			}
			else {
				((CellStat(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0x4))[i][j].value = 0;
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x004e6630 */
/* ADDRESS: GOLDDE 0x004f8460 */
void gm_AddNeighborhoodLawEffect(int key, unsigned char kind, int* ox, int* oy)
{
	int x;
	BUILDING_RECORD* p;
	Offer offer;
	int y;
	int xmax;
	int ymax;
	int i;
	int j;

	gm_GetLawEntry(kind, &offer);
	gm_ResolveEntityById((void**) (&p), 0, 0, key);
	x = (unsigned short) gm_RandomMod(8);
	y = (unsigned short) gm_RandomMod(8);
	if (p != 0 && p->scene_object.p != 0) {
		gm_PosToStatsGrid(p->scene_object.p + 0x4c, &x, &y);
		((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[x][y].supply += offer.amount;
		if (x + 1 > 8) {
			xmax = 8;
		}
		else {
			xmax = x + 1;
		}
		ymax = y + 1;
		if (ymax > 8) {
			ymax = 8;
		}
		for (i = x - 1 < 0 ? 0 : x - 1; i <= xmax; i++) {
			for (j = y - 1 < 0 ? 0 : y - 1; j <= ymax; j++) {
				((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[i][j].demand += offer.amount;
			}
		}
		*ox = x;
		*oy = y;
	}
}

/* ADDRESS: GOLD 0x004f8590 */
/* ADDRESS: GOLDTL 0x004fa980 */
/* ADDRESS: GOLDDETL 0x004e6760 */
/* ADDRESS: GOLDDE 0x004f8590 */
void cm_SubtractCrimeGrid(int key, unsigned char kind)
{
	int x;
	BUILDING_RECORD* entity;
	Offer offer;
	int y;
	int xmax;
	int ymax;
	int i;
	int j;

	gm_GetLawEntry(kind, &offer);
	gm_ResolveEntityById((void**) (&entity), 0, 0, key);
	x = (unsigned short) gm_RandomMod(8);
	y = (unsigned short) gm_RandomMod(8);
	if (entity != 0 && entity->scene_object.p != 0) {
		gm_PosToStatsGrid(entity->scene_object.p + 0x4c, &x, &y);
		((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[x][y].supply -= offer.amount;
		if (x + 1 > 8) {
			xmax = 8;
		}
		else {
			xmax = x + 1;
		}
		ymax = y + 1;
		if (ymax > 8) {
			ymax = 8;
		}
		for (i = x - 1 < 0 ? 0 : x - 1; i <= xmax; i++) {
			for (j = y - 1 < 0 ? 0 : y - 1; j <= ymax; j++) {
				((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid))[i][j].demand -= offer.amount;
			}
		}
	}
}

/* ADDRESS: GOLD 0x004f86a0 */
/* ADDRESS: GOLDTL 0x004faa90 */
/* ADDRESS: GOLDDETL 0x004e6870 */
/* ADDRESS: GOLDDE 0x004f86a0 */
void cm_CrimeGridCellToWorld(int x, int y, int c)
{
	char* g;
	int d;
	int a;
	int b;

	g = *(char**) ((char*) d3_SceneCtxData.d3_Universes + 0xb0);
	d = *(int*) (g + 0x20) / 8;
	a = gm_RandomMod((unsigned short) d) + d * x;
	b = gm_RandomMod((unsigned short) d) + d * y;
	d3_GridPointToWorld(g, a, b, c);
}

/* ADDRESS: GOLDDETL 0x004e68d0 */
/* ADDRESS: GOLDDE 0x004f8700 */
int gm_SelectRandomEntityCandidate(ENTITY_SLOT* o)
{
	int types[20];
	int cand[16];
	BUILDING_RECORD* e;
	int k;
	int tries;
	int t;
	int n;

	types[0] = 1;
	types[1] = 2;
	types[2] = 5;
	types[3] = 7;
	types[4] = 10;
	types[5] = 6;
	types[6] = 4;
	types[7] = 19;
	types[8] = 22;
	types[9] = 9;
	types[10] = 15;
	types[11] = 23;
	types[12] = 25;
	types[13] = 26;
	types[14] = 24;
	types[15] = 8;
	types[16] = 14;
	types[17] = 18;
	types[18] = 20;
	types[19] = 21;
	if (o == 0) {
		return -1;
	}
	n = 0;
	tries = 32;
	e = (BUILDING_RECORD*) o->home_building.p;
	if (e != 0 && e->scene_object.s32 != 0) {
		cand[n++] = e->entity_id.s32;
	}
	e = (BUILDING_RECORD*) o->current_building.p;
	if (e != 0 && e->scene_object.s32 != 0) {
		cand[n++] = e->entity_id.s32;
	}
	while (n < 16 && tries != 0) {
		tries--;
		t = types[(unsigned short) gm_RandomMod(4) * 5 + (unsigned short) gm_RandomMod(5)];
		k = 0;
		for (e = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 5, t); e != 0 && k < 3;
			 e = (BUILDING_RECORD*) gm_FindNextFilteredEntity()) {
			if (n >= 16) {
				break;
			}
			if ((unsigned short) gm_RandomMod(4) < 3) {
				cand[n++] = e->entity_id.s32;
				k++;
			}
		}
	}
	return cand[(unsigned short) gm_RandomMod((unsigned short) n)];
}
#endif

/* 0x58 pairs read by gm_GetBuildingSlotLimits; a struct
 * array, 8-aligned like the reference (four zero bytes at SERVER 0x1002da2c). */
/* SIZE 0x8 */
typedef struct {
	int first;
	int second;
} PLANT_PAIR;

/* Indexed by building type ID (0x00..0x57; sim.c:983 loops < 0x44).
 * Each 8-byte entry packs four unsigned shorts across {first, second}:
 *   lo0 (+0x0): slot/resident cap (caps[0], entity +0x65) / weight_a
 *   hi0 (+0x2): sum_c contribution (>0 gates sum_a/sum_b at sim.c:988)
 *   lo1 (+0x4): weight_b contribution (sim.c:986)
 *   hi1 (+0x6): nonzero gate for sum_d/slot0_e (sim.c:992)
 */
PLANT_PAIR plt_PairTable[0x58] = {
	{0, 0},               /* [0x00] (  0,   0,   0,   0) */
	{0x320008, 0},        /* [0x01] (  8,  50,   0,   0) */
	{0x4b000c, 0},        /* [0x02] ( 12,  75,   0,   0) */
	{0x7d0014, 0},        /* [0x03] ( 20, 125,   0,   0) */
	{0x80000, 0},         /* [0x04] (  0,   8,   0,   0) */
	{0xc0000, 0},         /* [0x05] (  0,  12,   0,   0) */
	{0xf0000, 0},         /* [0x06] (  0,  15,   0,   0) */
	{0x140000, 0},        /* [0x07] (  0,  20,   0,   0) */
	{0xa0000, 0x30000},   /* [0x08] (  0,  10,   0,   3) */
	{0xf0000, 0x90000},   /* [0x09] (  0,  15,   0,   9) */
	{0x190000, 0x100000}, /* [0x0a] (  0,  25,   0,  16) */
	{0x140000, 0x140006}, /* [0x0b] (  0,  20,   6,  20) */
	{0x1e0000, 0x3c0009}, /* [0x0c] (  0,  30,   9,  60) */
	{0x2d0000, 0x6e000c}, /* [0x0d] (  0,  45,  12, 110) */
	{0x1e0000, 0xa0000},  /* [0x0e] (  0,  30,   0,  10) */
	{0x2d0000, 0x1e0000}, /* [0x0f] (  0,  45,   0,  30) */
	{0x460000, 0x3c0000}, /* [0x10] (  0,  70,   0,  60) */
	{0xa0000, 0xa0000},   /* [0x11] (  0,  10,   0,  10) */
	{0x140000, 0x1e0000}, /* [0x12] (  0,  20,   0,  30) */
	{0x190000, 0x3c0000}, /* [0x13] (  0,  25,   0,  60) */
	{0x1e0000, 0xf0003},  /* [0x14] (  0,  30,   3,  15) */
	{0x2d0000, 0x320006}, /* [0x15] (  0,  45,   6,  50) */
	{0x500000, 0x780009}, /* [0x16] (  0,  80,   9, 120) */
	{0x1e0000, 0x140003}, /* [0x17] (  0,  30,   3,  20) */
	{0x320000, 0x320005}, /* [0x18] (  0,  50,   5,  50) */
	{0x4b0000, 0x640006}, /* [0x19] (  0,  75,   6, 100) */
	{0x1e0000, 0xf0000},  /* [0x1a] (  0,  30,   0,  15) */
	{0x320000, 0x230000}, /* [0x1b] (  0,  50,   0,  35) */
	{0x4b0000, 0x460000}, /* [0x1c] (  0,  75,   0,  70) */
	{0, 0},               /* [0x1d] (  0,   0,   0,   0) */
	{0x1e0000, 0x1e000a}, /* [0x1e] (  0,  30,  10,  30) */
	{0x1e0000, 0x1e000a}, /* [0x1f] (  0,  30,  10,  30) */
	{0x1e0000, 0x1e000a}, /* [0x20] (  0,  30,  10,  30) */
	{0x1e0000, 0x140003}, /* [0x21] (  0,  30,   3,  20) */
	{0x320000, 0x320005}, /* [0x22] (  0,  50,   5,  50) */
	{0x4b0000, 0x640006}, /* [0x23] (  0,  75,   6, 100) */
	{0x140000, 0x50000},  /* [0x24] (  0,  20,   0,   5) */
	{0x280000, 0xa0000},  /* [0x25] (  0,  40,   0,  10) */
	{0x640000, 0x140000}, /* [0x26] (  0, 100,   0,  20) */
	{0x1e0000, 0x1e000c}, /* [0x27] (  0,  30,  12,  30) */
	{0xa0000, 0},         /* [0x28] (  0,  10,   0,   0) */
	{0x1e0000, 0x140003}, /* [0x29] (  0,  30,   3,  20) */
	{0x320000, 0x320005}, /* [0x2a] (  0,  50,   5,  50) */
	{0x4b0000, 0x640006}, /* [0x2b] (  0,  75,   6, 100) */
	{0x1e0000, 0x140008}, /* [0x2c] (  0,  30,   8,  20) */
	{0x320000, 0x28000a}, /* [0x2d] (  0,  50,  10,  40) */
	{0x4b0000, 0x50000c}, /* [0x2e] (  0,  75,  12,  80) */
	{0x1e0000, 0x140003}, /* [0x2f] (  0,  30,   3,  20) */
	{0x320000, 0x320005}, /* [0x30] (  0,  50,   5,  50) */
	{0x4b0000, 0x640006}, /* [0x31] (  0,  75,   6, 100) */
	{0x1e0000, 0x140003}, /* [0x32] (  0,  30,   3,  20) */
	{0x320000, 0x320005}, /* [0x33] (  0,  50,   5,  50) */
	{0x4b0000, 0x640006}, /* [0x34] (  0,  75,   6, 100) */
	{0x1e0000, 0x190004}, /* [0x35] (  0,  30,   4,  25) */
	{0x320000, 0x280005}, /* [0x36] (  0,  50,   5,  40) */
	{0x500000, 0x460006}, /* [0x37] (  0,  80,   6,  70) */
	{0x140000, 0x50000},  /* [0x38] (  0,  20,   0,   5) */
	{0x280000, 0xa0000},  /* [0x39] (  0,  40,   0,  10) */
	{0x500000, 0x140000}, /* [0x3a] (  0,  80,   0,  20) */
	{0x140000, 0x50000},  /* [0x3b] (  0,  20,   0,   5) */
	{0x280000, 0xa0000},  /* [0x3c] (  0,  40,   0,  10) */
	{0x500000, 0x140000}, /* [0x3d] (  0,  80,   0,  20) */
	{0x140000, 0x50000},  /* [0x3e] (  0,  20,   0,   5) */
	{0x280000, 0xa0000},  /* [0x3f] (  0,  40,   0,  10) */
	{0x500000, 0x140000}, /* [0x40] (  0,  80,   0,  20) */
	{0x140000, 0x50000},  /* [0x41] (  0,  20,   0,   5) */
	{0x280000, 0xa0000},  /* [0x42] (  0,  40,   0,  10) */
	{0x500000, 0x140000}, /* [0x43] (  0,  80,   0,  20) */
	{0, 0},               /* [0x44] (  0,   0,   0,   0) */
	{0, 0},               /* [0x45] (  0,   0,   0,   0) */
	{0, 0},               /* [0x46] (  0,   0,   0,   0) */
	{0, 0},               /* [0x47] (  0,   0,   0,   0) */
	{0, 0},               /* [0x48] (  0,   0,   0,   0) */
	{0, 0},               /* [0x49] (  0,   0,   0,   0) */
	{0, 0},               /* [0x4a] (  0,   0,   0,   0) */
	{0, 0},               /* [0x4b] (  0,   0,   0,   0) */
	{0, 0},               /* [0x4c] (  0,   0,   0,   0) */
	{0, 0},               /* [0x4d] (  0,   0,   0,   0) */
	{0, 0},               /* [0x4e] (  0,   0,   0,   0) */
	{0, 0},               /* [0x4f] (  0,   0,   0,   0) */
	{0, 0},               /* [0x50] (  0,   0,   0,   0) */
	{0, 0},               /* [0x51] (  0,   0,   0,   0) */
	{0, 0},               /* [0x52] (  0,   0,   0,   0) */
	{0, 0},               /* [0x53] (  0,   0,   0,   0) */
	{0, 0},               /* [0x54] (  0,   0,   0,   0) */
	{0, 0},               /* [0x55] (  0,   0,   0,   0) */
	{0, 0},               /* [0x56] (  0,   0,   0,   0) */
	{0, 0},               /* [0x57] (  0,   0,   0,   0) */
};
int plt_PlantPairsEnabled = 1;

/* Copies pair index of the table to out; returns 0 past its end. The clients compile
 * gm_FindAvailableResidence with its body known. */
/* ADDRESS: GOLD 0x004f8890 */
/* ADDRESS: GOLDDE 0x004f8890 */
/* ADDRESS: GOLDDETL 0x004e6a60 */
/* ADDRESS: GOLDTL 0x004fac80 */
/* ADDRESS: SERVER 0x100151b0 */
/* ADDRESS: SERVERDE 0x10013c30 */
int gm_GetBuildingSlotLimits(int index, int* out)
{
	if (index >= 0x58) {
		return 0;
	}
	*out = *(int*) ((int) plt_PairTable + index * 8);
	*(int*) ((char*) out + 4) = *(int*) ((int) plt_PairTable + 4 + index * 8);
	return 1;
}

#if !defined(REBREW_SERVER)

typedef struct {
	int word[2];
} QUERY_LIMIT;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char type;
	char pad3[6];
	unsigned char cls;
	unsigned short age;
	char padc[0x20 - 0xc];
	float years;
	char pad24[0x164 - 0x24];
	unsigned char group;
	unsigned char kind;
	char pad166[0x16c - 0x166];
	int home;
	char pad170[0x1c8 - 0x170];
	int flags;
	char pad1cc[0x21c - 0x1cc];
} Obj;

#pragma pack(push, 2)
typedef struct {
	int day;
	unsigned short hour;
	int min;
	int sec;
} Time;
/* SIZE 0xe */
#pragma pack(pop)

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

void d3_TransformPoint(int, int, float*);
int gm_GetEntityRelation(int a, int i);
char* init_SpawnBuildingCharacter(int, int, int, int, int);
int d2_ReadBmp24Dimensions(const char* name);
int d2_LoadBmp24Surface(char* path);
int shp_CreateSpriteFromSurface(int originX, int originY, int width, int height, int surface, int mode, int alpha);
typedef struct Shape Shape;
typedef struct Bank Bank;
int d2_AppendShapeToBank(Shape* shape, Bank* bank);
void m_FreeTracked(void*);
void d2_ReleaseSurface(int h);
char* m_alloc(int size, char* tag);
float gm_GetEntityAge(int);

#pragma pack(push, 2)
typedef struct {
	int a;
	unsigned short b;
	short b2;
	int c;
	short d;
} Blob14;
/* SIZE 0xe */
#pragma pack(pop)

void cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
int gm_AccumulateTyped2(void* o);
float gm_RandomFloat01(void);
void cm_BeginPacketFieldDelta(char* base, int entity_id);
int cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, void* src);
void cm_RequestChangeFloat(int entity_id, int offset, float delta);
void cm_SendCopyEntityData(void* msg);
int gm_GetBuildingTechEffect(int building, int kind, int flag);
int io_FormatTextBuffer(char* buf, int id, ...);
void he_PostEntityMessage(int slot, int entity, char* text, int flag, int size, int extra);
void gm_ResolveHeadSetIcons(HEAD_SET* hs);
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, int* matchName);

/* --- gm_PushCityHistorySample.c --- */
typedef struct {
	int a;
	int b;
	int missing_residence_rate;
	int d;
	int city_population;
} CITY_HISTORY_SAMPLE;
/* SIZE 0x14 */

extern GRAPH_SAMPLE gm_CityHistorySamples[16];
/* ADDRESS: GOLD 0x4f88c0 */

/* ADDRESS: GOLDDETL 0x004e6a90 */
/* ADDRESS: GOLD 0x004f88c0 */
/* ADDRESS: GOLDDE 0x004f88c0 */
void gm_PushCityHistorySample(void)
{
	memmove(
		((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples),
		((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples) + 1,
		15 * sizeof(CITY_HISTORY_SAMPLE)
	);
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].a = (*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x4));
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].b = (*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x8));
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].missing_residence_rate =
		(*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0xc));
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].d = (*(int*) ((char*) sim_Globals.gm_CityStatsBuffer + 0x24));
	((CITY_HISTORY_SAMPLE*) gm_CityHistorySamples)[15].city_population = gm_CityPopulation;
}

/* --- gm_RebuildCrimeGrid.c --- */
int gm_GetLawEntry(int idx, void* dst);
typedef struct {
	float half;
	float full;
	int count;
	char pad[0xc];
} CrimeCell;

/* ADDRESS: GOLD 0x004f8920 */
/* ADDRESS: GOLDTL 0x004fad10 */
/* ADDRESS: GOLDDETL 0x004e6af0 */
/* ADDRESS: GOLDDE 0x004f8920 */
void gm_RebuildCrimeGrid(void)
{
	char* rec;
	unsigned char record[0x2d];
	GM_LAW_ENTRY stats;
	BUILDING_RECORD* building;
	CrimeCell* p;
	BUILDING_PROTOTYPE* proto;
	int x;
	int y;
	int xmax;
	int ymax;
	int i;
	int j;
	float full;

	p = (CrimeCell*) ((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0xc);
	do {
		j = 8;
		do {
			*(int*) &p->full = 0;
			*(int*) &p->half = 0;
			p->count = 0;
			p++;
		} while (--j);
	} while ((int) p < (int) (((int) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0xc) + 0x600));
	rec = ((char*) gesetz_Storage.cm_CrimeRecords);
	do {
		if (*(int*) (rec + 0x25) != 0 && *(int*) rec != -1) {
			memcpy(record, rec, 0x2d);
			building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (record + 0x21));
			if (building != 0 && building->type.u8 != 0) {
				proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[building->type.u8];
				if (building->scene_object.p != 0 && (proto->category < 0xb || proto->category > 0xd) &&
					proto->category != 0x10 && gm_PosToStatsGrid(building->scene_object.p + 0x4c, &x, &y) != 0) {
					gm_GetLawEntry(record[0x1c], &stats);
					full = (float) *(short*) (record + 0x1a) / stats.initial_count * stats.severity;
					((CrimeCell(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0xc))[x][y].half += full * 0.5f;
					if (x + 1 > 8) {
						xmax = 8;
					}
					else {
						xmax = x + 1;
					}
					ymax = y + 1;
					if (ymax > 8) {
						ymax = 8;
					}
					for (i = x - 1 < 0 ? 0 : x - 1; i <= xmax; i++) {
						for (j = y - 1 < 0 ? 0 : y - 1; j <= ymax; j++) {
							p = &((CrimeCell(*)[8])((char*) &sim_Globals.gm_CrimeGrid + 0xc))[i][j];
							p->full += full;
							p->half += full * 0.5f;
						}
					}
				}
			}
		}
		rec += 0x2d;
	} while ((int) rec < (int) (((char*) gesetz_Storage.cm_CrimeRecords) + 512 * 0x2d));
}

/* --- gm_CollectOccupancyStats.c --- */
/* Aggregate the resident/visitor occupancy statistics into the caller's
   result block.  Entity counts come from the record array at 0x7f4ca0, the
   per-kind totals from the kind table at 0x696178, and the weight sums from
   the cell table at 0x99ef90. */
typedef struct StatsProto {
	unsigned char kind;
	char pad1[0x246];
	unsigned char field247, field248;
	char tail[4];
} StatsProto;
/* plt_PairTable defined above as PLANT_PAIR plt_PairTable[0x58] */

int gm_PosToStatsGrid(char*, int*, int*);
double gm_CalcLaw00And01Factor(int*);

/* ADDRESS: GOLD 0x004f8ae0 */
/* ADDRESS: GOLDTL 0x004faed0 */
/* ADDRESS: GOLDDETL 0x004e6cb0 */
/* ADDRESS: GOLDDE 0x004f8ae0 */
void gm_CollectOccupancyStats(float* out)
{
	char* rec;
	int slot;
	char* ent;
	char* pos;
	unsigned char type;
	BUILDING_PROTOTYPE* proto;
	int total;
	int slot0_count;
	int slot1_count;
	int sum_a;
	int sum_b;
	int sum_d;
	int slot0_e;
	int slot1_e;
	int sum_c;
	int n;
	int idx;
	int limit;
	int* oi;
	int weight_a;
	float accum;
	float scale;
	float cell;
	float lit;
	int weight_b;
	float f;
	int buf_a[12];

	oi = (int*) out;
	total = 0;
	slot1_count = 0;
	slot0_count = 0;
	weight_a = 0;
	sum_c = 0;
	weight_b = 0;
	cell = 0.0f;
	accum = 0.0f;
	gm_RebuildCrimeGrid();
	for (slot = (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c);
		 slot < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x16c + 0x65400);
		 slot += 0x21c) {
		if (*(unsigned short*) (slot - 0x16c) != 0xffff &&
			((type = *(unsigned char*) (slot - 0x16a)) == 0 || type == 1)) {
			total++;
			if (*(char**) slot != 0) {
				type = **(unsigned char**) slot;
				proto = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT;
				proto += type;
				pos = *(char**) (*(char**) slot + 0x61);
				slot0_count++;
				if (pos != 0) {
					int x;
					int y;
					if ((proto->category < 0x0b || proto->category > 0x0d) && proto->category != 0x10) {
						if (gm_PosToStatsGrid(pos + 0x4c, &x, &y) != 0) {
							idx = y + x * 8;
							lit = ((float*) ((char*) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) +
											 0x14))[idx * 6];
							lit += 1.0f;
							((float*) ((char*) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0x14))[idx * 6] =
								lit;
						}
					}
				}
			}
			ent = *(char**) (slot + 4);
			if (ent != 0) {
				type = *(unsigned char*) ent;
				proto = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT;
				proto += type;
				pos = *(char**) (ent + 0x61);
				slot1_count++;
				if (pos != 0) {
					int x2;
					int y2;
					if ((proto->category < 0x0b || proto->category > 0x0d) && proto->category != 0x10) {
						if (gm_PosToStatsGrid(pos + 0x4c, &x2, &y2) != 0) {
							idx = y2 + x2 * 8;
							lit = ((float*) ((char*) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) +
											 0x14))[idx * 6];
							lit += 1.0f;
							((float*) ((char*) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0x14))[idx * 6] =
								lit;
						}
					}
				}
			}
		}
	}
	sum_d = 0;
	sum_a = 0;
	slot0_e = 0;
	sum_b = 0;
	slot1_e = 0;
#if defined(REBREW_GOLD)
	rec = (char*) spiel_BuildingStateData.lpGebaeudeINST;
#else
	rec = (char*) spiel_BuildingStateData.lpGebaeudeINST;
#endif
	for (n = 0x100; n != 0; n--) {
		if (*(unsigned char*) rec != 0 && *(unsigned char*) rec < 0x44 && *(unsigned short*) (rec + 0x27) != 0xffff) {
			proto = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*(unsigned char*) rec];
			weight_a = weight_a + ((unsigned short*) plt_PairTable)[*(unsigned char*) rec * 4];
			weight_b = weight_b + *((unsigned short*) ((char*) plt_PairTable + 0x4) + *(unsigned char*) rec * 4);
			sum_c = sum_c + *((unsigned short*) ((char*) plt_PairTable + 0x2) + *(unsigned char*) rec * 4);
			if (*((unsigned short*) ((char*) plt_PairTable + 0x2) + *(unsigned char*) rec * 4) > 0) {
				sum_a = sum_a + proto->level;
				sum_b = sum_b + proto->level_limit;
			}
			if (*((unsigned short*) ((char*) plt_PairTable + 0x6) + *(unsigned char*) rec * 4) != 0) {
				sum_d = sum_d + proto->level;
				slot0_e = slot0_e + proto->level_limit;
			}
		}
		rec += 0xa9;
	}
	limit = (*(int*) ((char*) plt_PairTable + 0x8) & 0xffff) * 2;
	if (weight_a <= limit) {
		weight_a = limit;
	}
	f = total;
	out[5] =
		((((double) sum_a / (double) sum_b) * ((double) sum_d / (double) slot0_e) + 0.5) * (f / weight_a) *
		 (double) sum_c);
	oi[7] = weight_b;
	oi[4] = total;
	oi[8] = weight_a;
	out[0] = gm_GetJusticeRating();
	{
		float share1;
		float share0;

		share1 = (double) slot1_count / f;
		out[3] = 1.0f - share1;
		share0 = (double) slot0_count / f;
		out[1] = 1.0f - share0;
	}
	scale = 1.0f / (f + f);
	rec = (char*) ((char*) ((CRIME_GRID_CELL(*)[8])(&sim_Globals.gm_CrimeGrid)) + 0x10);
	do {
		for (n = 8; n != 0; n--) {
			if (!(*(float*) (rec - 4) < (double) cell)) {
				cell = *(float*) (rec - 4);
			}
			f = *(float*) rec > 1.0f ? *(float*) rec : 1.0f;
			*(float*) rec = f;
			*(float*) (rec + 4) = scale * *(float*) (rec + 4);
			accum = (*(float*) (rec - 4) / f) * *(float*) (rec + 4) + accum;
			rec += 0x18;
		}
	} while ((int) rec < (int) &(*(Blob14*) (&sim_Globals.gm_LastCityPopTime)));
	lit = gm_CalcWeightedLawFactor(buf_a);
	out[2] = ((1.0 - (gm_CalcLaw00And01Factor(buf_a) * 0.3 + lit * 0.7f)) * (double) accum);
	{
		float d = 1.0f - out[3];
		float c = 1.0f - out[1];
		float b = out[0];
		float a = 1.0f - out[2];

		out[9] = ((a + b + c + d) * 0.25f + a * b * c * d * 2.0f) * 0.33333334f;
	}
}

/* --- gm_UpdateCityStats.c --- */
#if !defined(REBREW_GOLD)

#pragma intrinsic(memcpy)

float gm_GetCityStatsSummary(char* p);

/* ADDRESS: GOLDTL 0x004fb2c0 */
int gm_UpdateCityStats(void)
{
	float city_stats[10];
	float population_change_ratio;
	float projected_population;

	population_change_ratio = gm_GetCityStatsSummary((char*) city_stats);
	if (gm_CityPopulation == 0.0f) {
		memcpy(sim_Globals.gm_CityStatsBuffer, city_stats, 40);
		projected_population = ((double) population_change_ratio + 1.0) * gm_PrevCityPopulation;
		gm_TargetCityPopulation = projected_population;
		gm_CityPopulation = (projected_population * 0.75);
	}
	else {
		memcpy(sim_Globals.gm_CityStatsBuffer, city_stats, 40);
		projected_population = ((double) population_change_ratio + 1.0) * gm_PrevCityPopulation;
		gm_TargetCityPopulation = ((projected_population - gm_TargetCityPopulation) * 0.5f + gm_TargetCityPopulation);
	}
	(*(Blob14*) (&sim_Globals.gm_LastCityPopTime)) = *(Blob14*) &gm_ClockTimestampNow;
	gm_CityPopulationSlope = (gm_TargetCityPopulation - gm_CityPopulation) * 0.0007336182331406322;
	return gm_TargetCityPopulation;
}
#endif

/* --- gm_UpdateEconomyStats.c --- */
#if defined(REBREW_GOLD)
/* clang-format off */
typedef struct {
    int   f0;
    int   f1;
    int   f2;
    int   f3;
    int   f4;
    float f5;
    float f6;
    int   f7;
    int   f8;
    int   f9;
} CityStats;

typedef struct {
    int   f0;
    int   f1;
    int   f2;
    int   f3;
    int   f4;
    float target;
    float population;
    int   f7;
    int   f8;
    int   f9;
    float rate;
    int   year;
    int   hour;
    int   slice;
    short tail;
} CityUpdate;

/* ADDRESS: GOLD 0x004f8ed0 */
/* ADDRESS: GOLDDE 0x004f8ed0 */
void gm_UpdateEconomyStats(void)
{
	CityUpdate update;
	CityStats occ;

	gm_CollectOccupancyStats((float*) &occ);

	if (gm_CityPopulation == 0.0f) {
		(*(CityStats*) sim_Globals.gm_CityStatsBuffer) = occ;
		gm_TargetCityPopulation = occ.f5;
		gm_CityPopulation = occ.f5 * 0.95;
	}
	else {
		(*(CityStats*) sim_Globals.gm_CityStatsBuffer) = occ;
		gm_TargetCityPopulation = (occ.f5 - gm_TargetCityPopulation) * 0.5f + gm_TargetCityPopulation;
	}

	(*(CityStats*) sim_Globals.gm_CityStatsBuffer).f5 = gm_TargetCityPopulation;
	gm_CityPopulationSlope = (gm_TargetCityPopulation - gm_CityPopulation) * 0.00073361823314063224;
	(*(CityStats*) sim_Globals.gm_CityStatsBuffer).f6 = gm_CityPopulation;

	(*(int*) sim_Globals.gm_LastCityPopTime) = (*(int*) (&gm_ClockTimestampNow));
	(*(int*) (sim_Globals.gm_LastCityPopTime + 0x4)) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	(*(int*) (sim_Globals.gm_LastCityPopTime + 0x8)) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	(*(short*) (sim_Globals.gm_LastCityPopTime + 0xc)) = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));

	update.f0 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f0;
	update.f1 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f1;
	update.f2 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f2;
	update.f3 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f3;
	update.f4 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f4;
	update.target = gm_TargetCityPopulation;
	update.population = gm_CityPopulation;
	update.f7 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f7;
	update.f8 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f8;
	update.f9 = (*(CityStats*) sim_Globals.gm_CityStatsBuffer).f9;
	update.rate = gm_CityPopulationSlope;
	update.year = (*(int*) (&gm_ClockTimestampNow));
	update.hour = (*(int*) ((char*) &gm_ClockTimestampNow + 0x4));
	update.slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	update.tail = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));

	cm_RequestUpdateEconomyStats(&update);
}
/* clang-format on */
#else
void* memcpy(void* dst, const void* src, unsigned int n);

typedef struct {
	int f00;
	int f04;
	int f08;
	int f0c;
	int f10;
	float f14;
	float f18;
	int f1c;
	int f20;
	int f24;
} ECON_STATS;

typedef struct {
	ECON_STATS stats;
	float slope;
	pos14_7f4c00 time;
} ECON_PACKET;

/* ADDRESS: GOLDTL 0x004fb390 */
/* ADDRESS: GOLDDETL 0x004e70a0 */
void gm_UpdateEconomyStats(void)
{
	ECON_STATS buf;
	ECON_PACKET pkt;

	gm_CollectOccupancyStats((float*) &buf);
	if (gm_CityPopulation == 0.0f) {
		*(ECON_STATS*) sim_Globals.gm_CityStatsBuffer = buf;
		gm_TargetCityPopulation = buf.f14;
		gm_CityPopulation = buf.f14 * 0.95;
	}
	else {
		*(ECON_STATS*) sim_Globals.gm_CityStatsBuffer = buf;
		gm_TargetCityPopulation = (buf.f14 - gm_TargetCityPopulation) * 0.5f + gm_TargetCityPopulation;
	}

	((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f14 = gm_TargetCityPopulation;
	gm_CityPopulationSlope = (gm_TargetCityPopulation - gm_CityPopulation) * 0.00073361823314063224;
	((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f18 = gm_CityPopulation;

	*(pos14_7f4c00*) &(*(Blob14*) (&sim_Globals.gm_LastCityPopTime)) = gm_ClockTimestampNow;

	pkt.stats.f00 = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f00;
	pkt.stats.f04 = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f04;
	pkt.stats.f08 = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f08;
	pkt.stats.f0c = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f0c;
	pkt.stats.f10 = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f10;
	pkt.stats.f14 = gm_TargetCityPopulation;
	pkt.stats.f18 = gm_CityPopulation;
	pkt.stats.f1c = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f1c;
	pkt.stats.f20 = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f20;
	pkt.stats.f24 = ((ECON_STATS*) sim_Globals.gm_CityStatsBuffer)->f24;
	pkt.slope = gm_CityPopulationSlope;
	pkt.time = gm_ClockTimestampNow;

	cm_RequestUpdateEconomyStats(&pkt);
}
#endif

/* --- gm_UpdateCityEconomyStats.c --- */
/* clang-format off */
/* clang-format on */

typedef struct {
	unsigned short words[7];
} CityTime14;

/* ADDRESS: GOLDTL 0x004fb4e0 */
/* ADDRESS: GOLDDETL 0x004e71f0 */
/* ADDRESS: GOLD 0x004f9020 */
/* ADDRESS: GOLDDE 0x004f9020 */
void gm_UpdateCityEconomyStats(char* a)
{
	int count;
	int sum;
	int acc[5];
	float f14;
	float f18;
	int j;
	int w;
	int i;

	count = 0;
	sum = 0;
	*(int*) sim_Globals.gm_CityStatsBuffer = *(int*) a;
	*(int*) (sim_Globals.gm_CityStatsBuffer + 4) = *(int*) (a + 4);
	*(int*) (sim_Globals.gm_CityStatsBuffer + 8) = *(int*) (a + 0x8);
	*(int*) (sim_Globals.gm_CityStatsBuffer + 0xc) = *(int*) (a + 0xc);
	*(int*) (sim_Globals.gm_CityStatsBuffer + 0x10) = *(int*) (a + 0x10);
	f14 = *(float*) (a + 0x14);
	*(float*) (sim_Globals.gm_CityStatsBuffer + 0x14) = f14;
	f18 = *(float*) (a + 0x18);
	*(float*) (sim_Globals.gm_CityStatsBuffer + 0x18) = f18;
	*(int*) (sim_Globals.gm_CityStatsBuffer + 0x1c) = *(int*) (a + 0x1c);
	*(int*) (sim_Globals.gm_CityStatsBuffer + 0x20) = *(int*) (a + 0x20);
	*(int*) (sim_Globals.gm_CityStatsBuffer + 0x24) = *(int*) (a + 0x24);
	*(int*) &gm_CityPopulationSlope = *(int*) (a + 0x28);
	*(CityTime14*) &(*(Blob14*) (&sim_Globals.gm_LastCityPopTime)) = *(CityTime14*) (a + 0x2c);
	for (j = 0; j < 5; j++) {
		acc[j] = 0;
	}
	gm_CityPopulation = f18;
	gm_TargetCityPopulation = f14;
	for (i = 0; i < 0x300; i++) {
		if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index != 0xffff) {
			if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_type < 0xa) {
				w = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].health;
				if (w > 0) {
					count++;
					w = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].mode;
					j = 0;
					sum += w;
					sum += w * 4;
					for (; j < 5; j++) {
						acc[j] =
							acc[j] + ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].levels[j];
					}
				}
			}
		}
	}
	for (j = 0; j < 5; j++) {
		sim_Globals.gm_CitySkillAverages[j] = ((double) acc[j] / (double) count);
	}
	sim_Globals.gm_CitySkillAverages[5] = ((double) sum / (double) count);
	gm_PostPeriodicCityReport();
}

/* --- gm_GetDisasterState.c --- */

/* ADDRESS: GOLDTL 0x004fb630 */
/* ADDRESS: GOLDDETL 0x004e7340 */
/* ADDRESS: GOLDDE 0x004f9170 */
void gm_GetDisasterState(Rec24_99f5a0* p)
{
	*p = (*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState));
}

/* --- gm_disaster_state.c --- */
/* clang-format off */
/* clang-format on */

void cm_SendRandomEventState(void* msg);
/* ADDRESS: GOLDTL 0x004fb650 */
/* ADDRESS: GOLD 0x004f9190 */
/* ADDRESS: GOLDDETL 0x004e7360 */
/* ADDRESS: GOLDDE 0x004f9190 */
void gm_InitDisasterState(int enabled, int scaleA, int scaleB, int duration)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p                       ; edi = destination
			mov esi, offset sim_Globals + 0x840 ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
	}
	buf[9] = 0x696e6974;
	buf[0] = enabled;
	buf[1] = 0;
	buf[2] = (*(int*) &gm_ClockTimestampNow);
	buf[3] = scaleA;
	buf[4] = scaleB;
	buf[5] = 0;
	buf[6] = duration;
	buf[7] = 0;
	buf[8] = 0;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fb6e0 */
void gm_EnableDisasterState(void)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p                       ; edi = destination
			mov esi, offset sim_Globals + 0x840 ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
	}
	buf[0] = 1;
	buf[9] = 0x656e626c;
	cm_SendRandomEventState(buf);
}

/* ADDRESS: GOLDTL 0x004fb740 */
void gm_DisableDisasterState(void)
{
	int buf[10];

	{
		int len;
		char* p;

		len = 0x24;
		p = (char*) buf;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p                       ; edi = destination
			mov esi, offset sim_Globals + 0x840 ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
	}
	buf[0] = 0;
	buf[9] = 0x6473626c;
	cm_SendRandomEventState(buf);
}

/* --- gm_UpdateDisasterState.c --- */
extern char* gm_CityEntity;

#pragma pack(push, 2)
typedef struct Time14 {
	int day;
	unsigned short hour;
	int min;
	int sec;
} Time14;
#pragma pack(pop)
int he_StartHandlungSearch(int, int, int);
void gm_AddTime(Time14* t, int hours, int minutes, int seconds);

/* ADDRESS: GOLD 0x004f9220 */
/* ADDRESS: GOLDTL 0x004fb7a0 */
/* ADDRESS: GOLDDETL 0x004e73f0 */
/* ADDRESS: GOLDDE 0x004f9220 */
void gm_UpdateDisasterState(void)
{
	Rec24_99f5a0 st;
	int copyInfo[3];
	unsigned char ev[0xf8];
	int msg[10];
	int phase;
	float f;
	int copySize;

	if ((*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState)).head != 1) {
		return;
	}
	st = (*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState));
	phase = *(int*) ((char*) &(*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState)) + 0x1c);
	if (phase > 0) {
		if (phase == 1) {
			if (he_StartHandlungSearch(1, 0, 0x59)) {
				return;
			}
		}
		else if (phase == 2) {
			if (he_StartHandlungSearch(1, 0, 0x4e)) {
				return;
			}
		}
		else if (phase == 3) {
			if (he_StartHandlungSearch(1, 0, 0x50)) {
				return;
			}
		}
		st.rest[6] = 0;
		*(float*) &st.rest[4] = 0.0f;
		goto send_state;
	}
	f = gm_RandomFloat01() * *(float*) &st.rest[3] + *(float*) &st.rest[2] + *(float*) &st.rest[4];
	*(float*) &st.rest[4] = f;
	if (!(f > *(float*) &st.rest[5])) {
		goto send_state;
	}
	memset(ev, 0, sizeof(ev));
	st.rest[0] += 1;
	st.rest[1] = *(int*) &gm_ClockTimestampNow;
	copySize = 2;
	if (st.rest[7] >= 4) {
		*(volatile int*) &st.rest[7] = 0;
		st.rest[6] = 3;
		goto state3;
	}
	else if (st.rest[7] == 0) {
		st.rest[6] = 3;
		goto state3;
	}
	if (st.rest[7] == 1) {
		int sel[16] = {0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2};

		st.rest[6] = sel[gm_RandomMod(0x10) & 0xffff] + 1;
	}
	else if (st.rest[7] == 2) {
		int sel[16] = {0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2};

		st.rest[6] = sel[gm_RandomMod(0x10) & 0xffff] + 1;
	}
	else {
		int sel[16] = {0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 2};

		st.rest[6] = sel[gm_RandomMod(0x10) & 0xffff] + 1;
	}
	if (st.rest[6] == 1) {
		ev[4] = 'Y';
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) ev)->game_time = *(int*) &gm_ClockTimestampNow;
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		ev[0x36] = copySize;
		*(int*) (ev + 0x58) = (gm_RandomMod(3) & 0xffff) * 3;
		((HE_MESSAGE_HEADER*) ev)->game_time = *(int*) &gm_ClockTimestampNow;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		((Time14*) (ev + 0x28))->min = 0;
		if ((unsigned short) (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) < 0x17 &&
			(unsigned short) (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) >= 7) {
			gm_AddTime((Time14*) (ev + 0x28), gm_RandomMod(4) & 0xffff, (gm_RandomMod(copySize) & 0xffff) * 30, 0);
		}
		else {
			gm_AddTime(
				(Time14*) (ev + 0x28),
				(gm_RandomMod(4) & 0xffff) + 7,
				(gm_RandomMod(copySize) & 0xffff) * 30,
				0
			);
		}
		cm_SendCopyEntityData(ev);
	}
	else if (st.rest[6] == 2) {
		ev[4] = 'N';
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
		*(int*) (ev + 0x58) = -1;
		((HE_MESSAGE_HEADER*) ev)->game_time = *(int*) &gm_ClockTimestampNow;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		ev[0x36] = 1;
		*(int*) (ev + 0x9c) = 1000;
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		((Time14*) (ev + 0x28))->min = 0;
		if ((unsigned short) (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) >= 0x17) {
			gm_AddTime(
				(Time14*) (ev + 0x28),
				(gm_RandomMod(4) & 0xffff) + 7,
				(gm_RandomMod(copySize) & 0xffff) * 30,
				0
			);
		}
		else {
			gm_AddTime((Time14*) (ev + 0x28), gm_RandomMod(4) & 0xffff, (gm_RandomMod(copySize) & 0xffff) * 30, 0);
		}
		cm_SendCopyEntityData(ev);
	}
	else if (st.rest[6] == 3) {
	state3:
		ev[4] = 'P';
		((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) ev)->game_time = *(int*) &gm_ClockTimestampNow;
		((HE_MESSAGE_HEADER*) ev)->f_c.s32 = -1;
		((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
		((HE_MESSAGE_HEADER*) ev)->game_time_slice = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
		((HE_MESSAGE_HEADER*) ev)->game_time_tail.u16 = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
		ev[0x36] = copySize;
		*(int*) (ev + 0x58) = -1;
		*(int*) (ev + 0x9c) = 1000;
		if ((unsigned short) (*(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4)) >= 0x17) {
			gm_AddTime(
				(Time14*) (ev + 0x28),
				(gm_RandomMod(4) & 0xffff) + 7,
				(gm_RandomMod(copySize) & 0xffff) * 30,
				0
			);
		}
		else {
			gm_AddTime((Time14*) (ev + 0x28), gm_RandomMod(4) & 0xffff, (gm_RandomMod(copySize) & 0xffff) * 30, 0);
		}
		cm_SendCopyEntityData(ev);
	}
	st.rest[7] = st.rest[6];
send_state:
	copyInfo[2] = sizeof(st);
	copyInfo[0] = (int) &st;
	copyInfo[1] = (int) msg;
	/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
	 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
	 * because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
	 * asm.md). */
	/* clang-format off */
	__asm {
		mov edi, copyInfo[4]             ; edi = destination
		mov esi, copyInfo[0]             ; esi = source
		mov ebx, copyInfo[8]             ; ebx = byte count
		lea ecx, [edi+edi*2]             ; ecx = 3 * destination
		and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                     ; bytes left after the head
		jle short L1                     ; too short for the aligned path: do it all bytewise
		rep movsb                        ; copy one byte at a time
		mov ecx, ebx                     ; ecx = bytes after the head
		and ebx, 3                       ; ebx = tail bytes
		shr ecx, 2                       ; ecx = whole dwords
		rep movsd                        ; copy four bytes at a time
	L1:
		add ecx, ebx                     ; ecx = remaining bytes
		rep movsb                        ; copy one byte at a time
	}
	/* clang-format on */
	msg[9] = 0x73657420;
	cm_SendRandomEventState(msg);
}

/* --- gm_disaster_state.c (cont.) --- */
/* ADDRESS: GOLDTL 0x004fbc90 */
/* ADDRESS: GOLDDETL 0x004e78e0 */
/* ADDRESS: GOLDDE 0x004f9710 */
int gm_DispatchDisasterCommand(unsigned int* msg)
{
	int len;

	switch (msg[9]) {
	case 0x656e626c:
		(*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState)).head = 1;
		break;
	case 0x6473626c:
		(*(Rec24_99f5a0*) (&sim_Globals.gm_DisasterState)).head = 0;
		break;
	case 0x696e6974:
	case 0x73657420:
		len = 0x24;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, offset sim_Globals + 0x840 ; edi = destination
			mov esi, msg                     ; esi = source
			mov ebx, len                     ; ebx = byte count
			lea ecx, [edi+edi*2]             ; ecx = 3 * destination
			and ecx, 3                       ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                     ; bytes left after the head
			jle short L1                     ; too short for the aligned path: do it all bytewise
			rep movsb                        ; copy one byte at a time
			mov ecx, ebx                     ; ecx = bytes after the head
			and ebx, 3                       ; ebx = tail bytes
			shr ecx, 2                       ; ecx = whole dwords
			rep movsd                        ; copy four bytes at a time
		L1:
			add ecx, ebx                     ; ecx = remaining bytes
			rep movsb                        ; copy one byte at a time
		}
		/* clang-format on */
		break;
	default:
		return 0;
	}
	return 1;
}

/* --- gm_GetCitySkillAverage.c --- */
/* ADDRESS: GOLD 0x004f97a0 */
/* ADDRESS: GOLDTL 0x004fbd20 */
/* ADDRESS: GOLDDETL 0x004e7970 */
/* ADDRESS: GOLDDE 0x004f97a0 */
unsigned char gm_GetCitySkillAverage(int index)
{
	if (index >= 5) {
		return 0x7e;
	}
	return *(sim_Globals.gm_CitySkillAverages + index);
}

/* --- gm_GetBuildingLevelRatio.c --- */

/* ADDRESS: GOLDDETL 0x004e7990 */
/* ADDRESS: GOLDDE 0x004f97c0 */
float gm_GetBuildingLevelRatio(void)
{
	int s1;
	int s2;
	int i;
	unsigned char* rec;
	BUILDING_PROTOTYPE* t;

	s1 = 0;
	s2 = 0;
	rec = spiel_BuildingStateData.lpGebaeudeINST + 0xa9;
	for (i = 0; i < 32; i++, rec += 0xa9) {
		if (rec[0] != 0) {
			t = &((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[rec[0]];
			s1 += t->level;
			s2 += t->level_limit;
		}
	}
	if (s2 != 0) {
		return (float) s1 / s2;
	}
	return 0.0f;
}

/* --- gm_PostPeriodicCityReport.c --- */
/* ADDRESS: GOLDTL 0x004fbdd0 */
/* ADDRESS: GOLDDETL 0x004e7a20 */
/* ADDRESS: GOLDDE 0x004f9850 */
void gm_PostPeriodicCityReport(void)
{
	float sum[3];
	float sum3;
	float lit;
	float min;
	int id0;
	int id1;
	int id2;
	int id3;
	int table[132];
	char text[512];
	int index;
	int have;
	char* slot;

	if ((*(int*) &gm_ClockTimestampNow) < 8) {
		return;
	}
	if ((*(int*) &gm_ClockTimestampNow) % 4 != 0) {
		return;
	}
	sum[0] = (gm_CityHistorySamples[15].missing_residence_rate + gm_CityHistorySamples[14].missing_residence_rate +
			  gm_CityHistorySamples[13].missing_residence_rate + gm_CityHistorySamples[12].missing_residence_rate) *
			 0.25f;
	sum[1] = (gm_CityHistorySamples[15].a + gm_CityHistorySamples[14].a + gm_CityHistorySamples[13].a +
			  gm_CityHistorySamples[12].a) *
			 0.25f;
	sum[2] = (gm_CityHistorySamples[15].b + gm_CityHistorySamples[14].b + gm_CityHistorySamples[13].b +
			  gm_CityHistorySamples[12].b) *
			 0.25f;
	sum3 = (gm_CityHistorySamples[15].d + gm_CityHistorySamples[14].d + gm_CityHistorySamples[13].d +
			gm_CityHistorySamples[12].d) *
		   0.25f;
	lit = gm_GetJusticeRating();
	id0 = 0x1c11;
	if (!(sum[0] <= 0.15)) {
		id0 = 0x1c15;
	}
	id1 = 0x1c12;
	if (!(sum[1] <= 0.15)) {
		id1 = 0x1c16;
	}
	id2 = 0x1c13;
	if (!(lit >= 0.0)) {
		id2 = 0x1c17;
	}
	id3 = 0x1c14;
	if (!(sum[2] <= 0.15)) {
		id3 = 0x1c18;
	}
	min = sum[0];
	index = 0;
	have = 0;
	if (sum[1] > min) {
		index = 1;
	}
	min = min < sum[1] ? min : sum[1];
	if (lit > min) {
		index = 2;
	}
	min = min < lit ? min : lit;
	if (sum[2] > min) {
		index = 3;
	}
	min = min < sum[2] ? min : sum[2];
	if (min > 0.2) {
		table[0] = 0x1bf5;
		table[1] = 0x1bfb;
		table[2] = 0x1c01;
		table[3] = 0x1c07;
		if (min < 0.3) {
			index = table[index];
		}
		else if (min < 0.5) {
			index = table[index + 2];
		}
		else {
			index = table[index + 4];
		}
		io_FormatTextBuffer((char*) &table[4], (int) "%s%s", index, index + 1);
		have = 1;
	}
	if (sum3 > 0.55) {
		io_FormatTextBuffer(text, 0x1c0d, id0, id1, id2, id3, 0x1c0e);
		for (slot = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
			 (int) slot < ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x65400);
			 slot += 0x21c) {
			if (*(slot - 2) == 6) {
				he_PostEntityMessage(*(int*) slot, -1, text, 1, 0x5f8, 0);
				if (have != 0) {
					he_PostEntityMessage(*(int*) slot, -1, (char*) &table[4], 0, 0x5f8, 0);
				}
			}
		}
		return;
	}
	if (sum3 < 0.45) {
		io_FormatTextBuffer(text, 0x1c0f, id0, id1, id2, id3, 0x1c10);
		for (slot = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
			 (int) slot < ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x65400);
			 slot += 0x21c) {
			if (*(slot - 2) == 6) {
				he_PostEntityMessage(*(int*) slot, -1, text, 1, 0x5f8, 0);
				if (have != 0) {
					he_PostEntityMessage(*(int*) slot, -1, (char*) &table[4], 0, 0x5f8, 0);
				}
			}
		}
		return;
	}
	if (have == 0) {
		return;
	}
	for (slot = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
		 (int) slot < ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4)) + 0x65400);
		 slot += 0x21c) {
		if (*(slot - 2) == 6) {
			he_PostEntityMessage(*(int*) slot, -1, (char*) &table[4], 0, 0x5f8, 0);
		}
	}
}

/* --- gm_StepCityPopulation.c --- */
/* clang-format off */
/* clang-format on */
/* clang-format off */
/* clang-format on */
int gm_GetElapsedMinutes(Blob14* a, Blob14* b);

/* ADDRESS: GOLDDETL 0x004e7dd0 */
/* ADDRESS: GOLDDE 0x004f9c00 */
void gm_StepCityPopulation(void)
{
	int r;
	double lim;

	r = gm_GetElapsedMinutes(&(*(Blob14*) (&sim_Globals.gm_LastCityPopTime)), &(*(Blob14*) &gm_ClockTimestampNow));
	if (r == 0) {
		(*(Blob14*) (&sim_Globals.gm_LastCityPopTime)) = (*(Blob14*) &gm_ClockTimestampNow);
		return;
	}
	if (gm_TargetCityPopulation != 0.0f && (*(Blob14*) &gm_ClockTimestampNow).b > 6 &&
		(*(Blob14*) &gm_ClockTimestampNow).b < 0x15) {
		gm_CityPopulation += r * gm_CityPopulationSlope;
		lim = gm_TargetCityPopulation * 0.25;
		if (gm_CityPopulation < lim) {
			gm_CityPopulation = lim;
		}
		(*(Blob14*) (&sim_Globals.gm_LastCityPopTime)) = (*(Blob14*) &gm_ClockTimestampNow);
	}
}

/* --- gm_GetDefaultPopulationFactor.c --- */

/* ADDRESS: GOLDTL 0x004fc260 */
float gm_GetDefaultPopulationFactor(void)
{
	return 0.0f;
}

/* --- gm_GetDefaultPopulationDelta.c --- */
/* ADDRESS: GOLDTL 0x004fc270 */
float gm_GetDefaultPopulationDelta(void)
{
	return 0.0f;
}

#if !defined(REBREW_GOLD)
/* --- gm_CalcRelativePopulationDifference.c --- */

/* One expression keeps the quotient on the x87 stack; a named local spills it. */
float gm_CalcRelativePopulationDifference(void)
{
	return MIN(1.0f, MAX(-1.0f, (gm_ReferenceCityPopulation - gm_CityPopulation) / gm_CityPopulation));
}

/* --- gm_GetCityEconomyDelta.c --- */

/* One expression keeps the quotient on the x87 stack; a named local spills it. */
float gm_GetCityEconomyDelta(void)
{
	return MIN(1.0f, MAX(-1.0f, (gm_PrevCityPopulation - gm_CityPopulation) / gm_CityPopulation));
}
#endif

/* --- gm_CalcLaw00And01Factor.c --- */
/* ADDRESS: GOLDDETL 0x004e7eb0 */
/* ADDRESS: GOLDDE 0x004f9ce0 */
double gm_CalcLaw00And01Factor(int* unused)
{
	GM_LAW_ENTRY a;
	GM_LAW_ENTRY b;

	(void) unused;
	gm_GetLawEntry(0, &a);
	gm_GetLawEntry(1, &b);
	return (4 - a.value) * 0.25f * 0.75 + (1 - b.value) * 0.25;
}

/* --- gm_CalcWeightedLawFactor.c --- */
/* k indexes both arrays, so the out address is derived from the weight
   pointer; the product goes through a float temporary, so its load issues
   before the out store. */
/* ADDRESS: GOLD 0x4f9d40 */
/* ADDRESS: GOLDDETL 0x004e7f10 */
/* ADDRESS: GOLD 0x004f9d40 */
/* ADDRESS: GOLDDE 0x004f9d40 */
float gm_CalcWeightedLawFactor(int* out)
{
	float sum = 0;
	GM_LAW_ENTRY buf;
	float w[12] = {0.06f, 0.05f, 0.08f, 0.04f, 0.13f, 0.1f, 0.13f, 0.12f, 0.14f, 0.15f};
	float f;
	int i;
	int k;

	for (k = 0, i = 0x11; i < 0x1d; i++, k++) {
		gm_GetLawEntry(i, &buf);
		f = buf.value * w[k];
		out[k] = buf.value;
		sum += f;
	}
	return sum;
}

/* --- gm_GetCityStatsSummary.c --- */
/* clang-format off */



/* clang-format on */

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDDETL 0x004e7fd0 */
/* ADDRESS: GOLDDE 0x004f9e00 */
float gm_GetCityStatsSummary(char* p)
{
	float v;

	if (p == 0) {
		return 0.0f;
	}
	memcpy(p, sim_Globals.gm_CityStatsBuffer, 40);
	v = *(float*) (p + 0x24);
	*(int*) (p + 0x18) = *(int*) ((char*) &gm_CityPopulation);
	return v;
}

/* --- d2_ShowTaxStatistics.c --- */
int d2_LoadForm(int a, int b, char* s);
void d2_CenterDialogWindows(int h);
void d2_SetOverlayAnimation(int a, int b);
void d2_SetForm(int h, int b);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(int h);

/* ADDRESS: GOLDDETL 0x004e8000 */
/* ADDRESS: GOLDDE 0x004f9e30 */
void d2_ShowTaxStatistics(void)
{
	int h;
	int i;

	h = d2_LoadForm(0, 0, "misc\\statistics_taxes");
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 0);
	for (i = 0; i < 0x11; i++) {
		io_AppendText(
			"Runde %i:   %T$N",
			(*(int*) &gm_ClockTimestampNow) + i - 0x10,
			((int*) sim_Globals.gm_RoundTaxStatHistory)[i]
		);
	}
	do {
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20))) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowTaxStatistics, 0x677c7));
	d2_DestroyForm(h);
}

/* --- gm_GetJusticeRating.c --- */
/* ADDRESS: GOLDDETL 0x004e8090 */
/* ADDRESS: GOLDDE 0x004f9ec0 */
float gm_GetJusticeRating(void)
{
	float w[7] = {0.3f, 0.25f, 0.12f, 0.1f, 0.05f, 0.08f, 0.1f};
	float sum = 0.0f;
	GM_LAW_ENTRY info;
	float lo;
	float t;
	int k;

	for (k = 9; k <= 0xf; k++) {
		gm_GetLawEntry(k, &info);
		lo = info.minimum;
		t = ((1.0 - (info.value - lo) / (info.maximum - lo)) * w[k - 9]);
		sum += t;
	}
	return t + sum;
}

/* --- gm_ComputeLawNormalizedRatios.c --- */
void gm_ComputeLawNormalizedRatios(float* out)
{
	GM_LAW_ENTRY buf;
	int i;
	float lo;

	for (i = 9; i <= 15; i++) {
		gm_GetLawEntry(i, &buf);
		lo = buf.minimum;
		out[i] = (buf.value - lo) / (buf.maximum - lo);
	}
}

/* --- gm_CollectCityTaxOffers.c --- */
/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x19c - 8];
	int count;
	char pad1a0[0x21c - 0x1a0];
} TaxOffersObj;

char* gm_GetGuildHall(int n);
/* ADDRESS: GOLDDETL 0x004e8130 */
/* ADDRESS: GOLDDE 0x004f9f60 */
int gm_CollectCityTaxOffers(unsigned short id, GM_TAX_SLOTS* s, unsigned char flags)
{
	GM_LAW_ENTRY offer;
	int i;
	int n;
	int v;
	float f;
	char* p;

	gm_GetLawEntry(9, &offer);
	for (i = 0; i < 6; i++) {
		if (s->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	n = ((TaxOffersObj*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])->count;
	f = n * (offer.value * 0.01f);
	if (!(f > 0.0f)) {
		f = 0.0f;
	}
	v = f;
	if (n > 0) {
		s->used[i] = 1;
		s->value[i] = v;
		s->amount[i] = offer.value;
		if (flags & 1) {
			p = gm_GetGuildHall(1);
			p = (char*) gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p + 2),
				((TaxOffersObj*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id])->owner,
				0,
				v
			);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x40)) += v;
		}
	}
	return 1;
}

/* --- gm_ApplySteuerLaw0aToSlots.c --- */
/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x19c - 8];
	int count;
	char pad1a0[0x21c - 0x1a0];
} SteuerLaw0aObj;

/* ADDRESS: GOLDDETL 0x004e8230 */
/* ADDRESS: GOLDDE 0x004fa060 */
int gm_ApplySteuerLaw0aToSlots(unsigned short id, GM_TAX_SLOTS* slots, unsigned char flags)
{
	GM_LAW_ENTRY offer;
	int i;
	int wealth;
	int tax_amount;
	float calc_amount;
	char* treasury;

	gm_GetLawEntry(10, &offer);
	for (i = 0; i < 6; i++) {
		if (slots->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	wealth = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].value_19c);
	calc_amount = wealth * (offer.value * 0.01f);
	if (!(calc_amount > 0.0f)) {
		calc_amount = 0.0f;
	}
	tax_amount = calc_amount;
	if (wealth > 0) {
		slots->used[i] = 2;
		slots->value[i] = tax_amount;
		slots->amount[i] = offer.value;
		if (flags & 1) {
			treasury = gm_GetGuildHall(1);
			treasury = (char*) gm_QueryEntities(*(int*) (treasury + 0x5d), 2, 6, 0, 0x115);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (treasury + 2),
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id),
				0,
				tax_amount
			);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x84)) += tax_amount;
		}
	}
	return 1;
}

/* --- gm_CalcLaw0x0dTaxSlot.c --- */
/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x1a8 - 8];
	int count;
	char pad1ac[0x21c - 0x1ac];
} TaxLaw0x0dObj;

/* ADDRESS: GOLDDETL 0x004e8330 */
/* ADDRESS: GOLDDE 0x004fa160 */
int gm_CalcLaw0x0dTaxSlot(unsigned short id, GM_TAX_SLOTS* s, unsigned char flags)
{
	int amt;
	GM_LAW_ENTRY offer;
	int i;
	int n;
	int v;
	float f;
	char* p;

	gm_GetLawEntry(0xd, &offer);
	amt = offer.value;
	p = gm_GetGuildHall(1);
	gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	for (i = 0; i < 6; i++) {
		if (s->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	n = ((TaxLaw0x0dObj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].count;
	f = n * (amt * 0.01f);
	if (!(f > 0.0f)) {
		f = 0.0f;
	}
	v = (int) f;
	if (n > 0) {
		s->used[i] = 3;
		s->value[i] = v;
		s->amount[i] = amt;
		if (flags & 1) {
			p = gm_GetGuildHall(1);
			p = (char*) gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
			if (gm_AccumulateTyped2(&((TaxLaw0x0dObj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id]) >= v) {
				cm_RequestTransferCurrencyNoKill(
					*(int*) (p + 2),
					((TaxLaw0x0dObj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].owner,
					((char) gm_ActiveTownIndex),
					v
				);
			}
		}
		if (flags & 2) {
			(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0xc8)) += v;
			((TaxLaw0x0dObj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].count = 0;
		}
	}
	return 1;
}

/* --- gm_CalcLaw0x0cTaxSlot.c --- */
/* SIZE 0x21c */
typedef struct {
	char pad0[4];
	int owner;
	char pad8[0x1a0 - 8];
	int count_a;
	int count_b;
	char pad1a8[0x21c - 0x1a8];
} TaxLaw0x0cObj;

/* ADDRESS: GOLDDETL 0x004e8470 */
/* ADDRESS: GOLDDE 0x004fa2a0 */
int gm_CalcLaw0x0cTaxSlot(unsigned short id, GM_TAX_SLOTS* s, unsigned char flags)
{
	int amt;
	GM_LAW_ENTRY offer;
	int i;
	int n;
	int v;
	float f;
	char* p;

	gm_GetLawEntry(0xc, &offer);
	amt = offer.value;
	p = gm_GetGuildHall(1);
	gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	n = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].value_1a0) +
		(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].value_1a4);
	f = n * (amt * 0.01f);
	if (!(f > 0.0f)) {
		f = 0.0f;
	}
	v = (int) f;
	for (i = 0; i < 6; i++) {
		if (s->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	if (n > 0) {
		s->used[i] = 4;
		s->amount[i] = amt;
		s->value[i] = v;
		if (flags & 1) {
			p = gm_GetGuildHall(1);
			p = (char*) gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (p + 2),
				(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id),
				0,
				v
			);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x10c)) += v;
		}
	}
	return 1;
}

/* --- gm_ApplyLaw0x0bTaxSlot.c --- */
/* ADDRESS: GOLDDETL 0x004e85a0 */
/* ADDRESS: GOLDDE 0x004fa3d0 */
int gm_ApplyLaw0x0bTaxSlot(unsigned short id, unsigned char* s, unsigned char flags)
{
	GM_LAW_ENTRY info;
	int i;
	int n;
	int amt;
	float v;
	GM_TAX_SLOTS* slots;

	slots = (GM_TAX_SLOTS*) s;
	gm_GetLawEntry(0xb, &info);
	for (i = 0; i < 6; i++) {
		if (slots->used[i] == 0) {
			break;
		}
	}
	if (i >= 6) {
		return 0;
	}
	n = ((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].value_19c;
	v = n * (info.value * 0.01f);
	if (!(v > 0.0f)) {
		v = 0.0f;
	}
	amt = (int) v;
	if (n > 0) {
		slots->used[i] = 5;
		slots->value[i] = amt;
		slots->amount[i] = info.value;
		if (flags & 1) {
			cm_RequestTransferCurrencyNoKill(
				-1,
				((ENTITY_RECORD*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id,
				0,
				amt
			);
			gm_QueuedCommandCount++;
		}
		if (flags & 2) {
			(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x150)) += amt;
		}
	}
	return 1;
}

/* --- gm_CalcEntityTaxSlots.c --- */
/* clang-format off */
/* clang-format on */
int gm_CheckEntityAgeLimit(unsigned short id);
/* clang-format off */
/* clang-format on */
int amt_CheckZunftTaxLaw(int k);
/* clang-format off */
/* clang-format on */

/* ADDRESS: GOLDTL 0x004fcb50 */
/* ADDRESS: GOLDDETL 0x004e8680 */
/* ADDRESS: GOLDDE 0x004fa4b0 */
int gm_CalcEntityTaxSlots(unsigned short id, int* out, int flag)
{
	int offset;

	offset = id * 0x21c;
	memset(out, 0, 0xe * sizeof(int));
	if (*(unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + offset) == 0xffff) {
		return 0;
	}
	if (*(unsigned char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + offset + 8) == 0) {
		return 0;
	}
	if (gm_CheckEntityAgeLimit(id) != 0) {
		return 0;
	}
	if (amt_CheckZunftTaxLaw(gm_MapEntityStatRange(*(unsigned char*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) +
																	  offset + 0x164))) != 0) {
		gm_ApplySteuerLaw0aToSlots(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	}
	else {
		gm_CollectCityTaxOffers(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	}
	gm_ApplyLaw0x0bTaxSlot(id, (unsigned char*) out, flag);
	if (*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + offset + 0x1a8) > 0) {
		gm_CalcLaw0x0dTaxSlot(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	}
	gm_CalcLaw0x0cTaxSlot(id, (GM_TAX_SLOTS*) out, (unsigned char) flag);
	return 1;
}

/* --- gm_UpdateBuildingSubsidies.c --- */
#if defined(REBREW_GOLD)
#define SLOT_TABLE_END ((int) spiel_ActorSlots.g_entity_base + 0x170)
#else
#define SLOT_TABLE_END ((int) ((char (*)[])((char*) &spiel_ActorSlots.g_entity_base + 0x170)))
#endif

char* gm_FindPublicTreasury(int a);
int gm_ConvertUnitsToAmount(int a, unsigned char b);
void cm_StepCommandQueue(void);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
float gm_ApplyEntityHealthDelta(unsigned short, int);
/* ADDRESS: GOLD 0x004fa580 */
/* ADDRESS: GOLDTL 0x004fcc20 */
/* ADDRESS: GOLDDETL 0x004e8750 */
/* ADDRESS: GOLDDE 0x004fa580 */
int gm_UpdateBuildingSubsidies()
{
	int handle;
	GM_LAW_ENTRY law;
	int i;
	int n;
	int r;
	char* rec;
	char* q;
	char* e;

	handle = (int) gm_FindPublicTreasury(1);
	gm_GetLawEntry(5, &law);
	r = 0xe - law.value;
	n = gm_ConvertUnitsToAmount(r, gm_ActiveTownIndex);
	i = 0;
	gm_QueuedCommandCount = 0;
	q = (char*) ((int) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable)) + 0x170);
	do {
		rec = q - 0x170;
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if (*(unsigned short*) rec != 0xffff && *(unsigned char*) (rec + 8) != 0 && *(unsigned char*) (rec + 2) == 0 &&
			*(int*) (rec + 0x170) != 0) {
			e = (char*) &(
				(BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT
			)[*(unsigned char*) *(int*) (rec + 0x170)];
			r = gm_AccumulateTyped2(rec);
			if (r < 0) {
				int obj;

				obj = *(int*) (rec + 0x16c);
				if (*(int*) (rec + 0x16c) == 0 && *(int*) (rec + 0x5c) == -1) {
					r = abs(r);
					if (r > n * 2) {
						gm_ApplyEntityHealthDelta(i, 0xffffec78);
						goto inc;
					}
				}
				if (obj != 0) {
					cm_RequestCopyEntityData(
						(
							(ENTITY_RECORD*) ((char (*)[])(&spiel_ActorSlots.gm_EntitySlotTable))
						)[*(unsigned short*) (obj + 0x27)]
							.entity_id,
						*(int*) (rec + 4),
						-0xa,
						1
					);
					gm_QueuedCommandCount++;
				}
			}
			if (*e == 1) {
				cm_RequestTransferCurrencyNoKill(((OBJECT_INSTANCE*) handle)->entity_id.s32, *(int*) (rec + 4), 0, n);
			inc:
				gm_QueuedCommandCount++;
			}
		}
		q += sizeof(ENTITY_RECORD);
		i++;
	} while ((int) q < SLOT_TABLE_END);
	gm_QueuedCommandCount = 0;
}

/* --- amt_ProcessPrivilegeIncome.c --- */
typedef struct Ent {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	unsigned char alive;
	char pad9[0x166 - 9];
	unsigned char x166;
	char pad167[2];
	unsigned char x169;
	char pad16a[0x1cc - 0x16a];
	int flags;
	char pad1d0[0x21c - 0x1d0];
} Ent;
/* SIZE 0x21c */

typedef struct PRIVILEGE_INCOME_INFO {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	char pad3;
	int va;
	int vb;
	int vc;
} PRIVILEGE_INCOME_INFO;
/* SIZE 0x10 */

extern const float amt_OfficePayLawMultipliers[];

int amt_GetRoleTemplate(int idx, OFFICE_ROLE_TEMPLATE* out);
/* ADDRESS: GOLDTL 0x004fcda0 */
/* ADDRESS: GOLDDETL 0x004e88d0 */
/* ADDRESS: GOLDDE 0x004fa700 */
int amt_ProcessPrivilegeIncome(unsigned short id, int pay, void* out_ptr)
{
	PRIVILEGE_INCOME_INFO* out = out_ptr;
	OFFICE_ROLE_TEMPLATE role_template;
	GM_LAW_ENTRY pay_law;
	float pay_multiplier;
	char* guild_hall;
	int eligible;
	int title_code;
	int amount;

	eligible = 0;
	out->a = (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].class_166);
	out->b = (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].grade);
	if ((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].flags_1cc) & 0x1000) {
		title_code = 0x26;
	}
	else if ((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].flags_1cc) & 0x2000) {
		title_code = 0x27;
	}
	else if ((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].flags_1cc) & 0x800) {
		title_code = 0x25;
	}
	else if ((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].flags_1cc) & 0x400) {
		title_code = 0x24;
	}
	else {
		title_code =
			((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].flags_1cc) & 0x200)
				? 0x23
				: 0;
	}
	out->c = title_code;
	out->va = 0;
	out->vb = 0;
	out->vc = 0;
	if ((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_index) != 0xffff &&
		(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_type) < 0xa &&
		(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].health) > 0 &&
		((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].class_166) != 0 ||
		 (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].grade) != 0 ||
		 ((*(int*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].flags_1cc) & 0xe00) !=
			 0)) {
		gm_GetLawEntry(0xf, &pay_law);
		pay_multiplier = amt_OfficePayLawMultipliers[pay_law.value];
		amt_GetRoleTemplate(
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].grade),
			&role_template
		);
		out->vb = ((role_template.base_pay_units << 5) * pay_multiplier);
		amt_GetRoleTemplate(
			(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].class_166),
			&role_template
		);
		out->va = ((role_template.base_pay_units << 5) * pay_multiplier);
		amt_GetRoleTemplate(out->c, &role_template);
		out->vc = ((role_template.base_pay_units << 5) * pay_multiplier);
		eligible = 1;
		if (pay != 0) {
			guild_hall = gm_GetGuildHall(1);
			if (guild_hall == 0) {
				return 0;
			}
			if (gm_QueryEntities(((BUILDING_RECORD*) guild_hall)->object_list_head.s32, 2, 6, 0, 0x115) == 0) {
				return 0;
			}
			if (out->va != 0) {
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id),
					-1,
					0,
					out->va
				);
				gm_QueuedCommandCount++;
			}
			if (out->vb != 0) {
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id),
					-1,
					0,
					out->vb
				);
				gm_QueuedCommandCount++;
			}
			if (out->vc != 0) {
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id),
					-1,
					0,
					out->vc
				);
				gm_QueuedCommandCount++;
			}
			if ((((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_type) == 3) {
				amount = ((unsigned short) gm_RandomMod(((unsigned char) role_template.role_level + 2)) +
						  (unsigned char) role_template.role_level) *
						 6400;
				cm_RequestTransferCurrencyNoKill(
					(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id),
					-1,
					0,
					amount
				);
				cm_RequestModifyHealth(
					(((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id].entity_id),
					(unsigned char) role_template.role_level
				);
				gm_QueuedCommandCount += 2;
			}
		}
	}
	return eligible;
}

/* --- gm_CollectAllTaxes.c --- */

/* ADDRESS: GOLDDETL 0x004e8b80 */
/* ADDRESS: GOLDDE 0x004fa9b0 */
void gm_CollectAllTaxes(void)
{
	int buf[4];
	int i;

	gm_QueuedCommandCount = 0;
	for (i = 0; i < 0x300; i++) {
		amt_ProcessPrivilegeIncome(i, 1, buf);
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
	}
	gm_QueuedCommandCount = 0;
}

/* --- gm_RefreshEntityChainStats.c --- */
extern int gm_QueuedCommandCount;
#if defined(REBREW_GOLD)

int gm_FindRichestEntity(short* out, int* value);
void cm_StepCommandQueue(void);
int gm_CalcPersonWealth(unsigned short raw_idx);
void cm_RequestChangeAttribute(void);
void cm_BeginSecondaryPacketDelta(int* entity);
int cm_AppendDesireDelta(unsigned char kind, int value);
void cm_SendChangeDesire(void);
/* ADDRESS: GOLD 0x004faa00 */
/* ADDRESS: GOLDDE 0x004faa00 */
void gm_RefreshEntityChainStats(void)
{
	short flag;
	int n;
	int total;
	int count;
	int v;
	int r;
	int i;
	float dmem[2];
	float inv;
	float x;
	char* e;
	int* p;

	gm_FindRichestEntity(&flag, &n);
	gm_QueuedCommandCount = 0;
	for (e = (char*) spiel_ActorSlots.gm_EntitySlotTable;
		 (int) e < (int) (spiel_ActorSlots.gm_EntitySlotTable + 0x65400);
		 e += 0x21c) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if (*(unsigned short*) e == 0xffff) {
			continue;
		}
		if (*(unsigned char*) (e + 2) >= 0xa) {
			continue;
		}
		if (*(unsigned char*) (e + 8) <= 0) {
			continue;
		}
		total = 0;
		count = 0;
		r = gm_CalcPersonWealth(*(unsigned short*) e);
		cm_BeginPacketFieldDelta(e, *(int*) (e + 4));
		p = (int*) (e + 0x1d8);
		for (i = 0; i < 3; i++, p++) {
			v = *p;
			total += v;
			count += (v != 0);
			cm_AppendPacketFieldDelta(4, 1, i * 4 + 0x1d4 - (int) cm_AttrDeltaBase + (int) e, (char*) &v);
		}
		count = (r + total) / (count + 1);
		cm_AppendPacketFieldDelta(4, 1, (int) e - (int) cm_AttrDeltaBase + 0x1e0, (char*) &r);
		x = (float) count / (float) r;
		*(double*) dmem = x < 1.0 ? x : 1.0;
		inv = 1.0f - (float) r / (float) n;
		cm_RequestChangeAttribute();
		x = *(double*) dmem;
		x += inv;
		x *= 0.5;
		gm_QueuedCommandCount++;
		cm_RequestChangeFloat(*(int*) (e + 4), 0x1e4, -(*(float*) (e + 0x1e4) - x));
		inv = -(*(float*) (e + 0xb4) - 0.95 * *(float*) (e + 0xb4));
		cm_BeginSecondaryPacketDelta((int*) e);
		cm_AppendDesireDelta(3, *(int*) &inv);
		cm_SendChangeDesire();
		gm_QueuedCommandCount++;
	}
	gm_QueuedCommandCount = 0;
}
#else
/* Per-tick refresh of the visible entity rows: sends the three slot amounts
 * and the averaged fill level, then updates the row's animation values. */
void cm_RequestChangeAttribute(void);
void cm_StepCommandQueue(void);
/* ADDRESS: GOLDTL 0x004fd0a0 */
/* ADDRESS: GOLDDETL 0x004e8bd0 */
void gm_RefreshEntityChainStats(void)
{
	short flag;
	int n;
	int total;
	int count;
	int v;
	int r;
	int i;
	int* p;
	float x;
	/* Unaligned 8-byte temp: the native body stores the ratio as a qword at
	 * [esp+0x24] without a /Oy frame, so it cannot be a plain `double` local. */
	float dmem[2];
	float inv;

	char* e;

	gm_FindRichestEntity(&flag, &n);
	gm_QueuedCommandCount = 0;
	for (e = (char*) spiel_ActorSlots.gm_EntitySlotTable;
		 (int) e < (int) (spiel_ActorSlots.gm_EntitySlotTable + 0x65400);
		 e += 0x21c) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if (*(unsigned short*) e == 0xffff) {
			continue;
		}
		if (*(unsigned char*) (e + 2) >= 0xa) {
			continue;
		}
		if (*(unsigned char*) (e + 8) <= 0) {
			continue;
		}
		total = 0;
		count = 0;
		r = gm_CalcPersonWealth(*(unsigned short*) e);
		cm_BeginPacketFieldDelta(e, *(int*) (e + 4));
		p = (int*) (e + 0x1d8);
		for (i = 0; i < 3; i++, p++) {
			v = *p;
			total += v;
			count += (v != 0);
			cm_AppendPacketFieldDelta(4, 1, i * 4 + 0x1d4 - (int) cm_AttrDeltaBase + (int) e, (char*) &v);
		}
		count = (r + total) / (count + 1);
		cm_AppendPacketFieldDelta(4, 1, (int) e - (int) cm_AttrDeltaBase + 0x1e0, (char*) &r);
		x = (float) count / (float) r;
		*(double*) dmem = x < 1.0 ? x : 1.0;
		inv = 1.0f - (float) r / (float) n;
		cm_RequestChangeAttribute();
		x = *(double*) dmem;
		x += inv;
		x *= 0.5;
		gm_QueuedCommandCount++;
		cm_RequestChangeFloat(*(int*) (e + 4), 0x1e4, -(*(float*) (e + 0x1e4) - x));
		inv = (-(*(float*) (e + 0xb4) - 0.95 * *(float*) (e + 0xb4)));
		cm_BeginSecondaryPacketDelta((int*) e);
		cm_AppendDesireDelta(3, *(int*) &inv);
		cm_SendChangeDesire();
		gm_QueuedCommandCount++;
	}
	gm_QueuedCommandCount = 0;
}
#endif

/* --- gm_AdvanceRoundCounters.c --- */
typedef struct {
	unsigned char padding[0x247];
	unsigned char level;
	unsigned char tail[5];
} EntityType;
typedef struct {
	unsigned char type;
	unsigned char before_counter[0x4c];
	unsigned char counter[4];
	unsigned char before_extra[0x18];
	unsigned char extra[4];
	unsigned char tail[0x3c];
} EntityInstance;

void* memmove(void*, const void*, unsigned int);
int gm_CalcEntityTaxSlots(unsigned short, int*, int);
void gm_ApplyFaithLaw(void);
/* ADDRESS: GOLDTL 0x004fd280 */
/* ADDRESS: GOLDDETL 0x004e8db0 */
/* ADDRESS: GOLD 0x004fabe0 */
/* ADDRESS: GOLDDE 0x004fabe0 */
void gm_AdvanceRoundCounters(int flag)
{
	unsigned char* p;
	unsigned char* ent;
	int out[14];
	int vals[8];
	int i;
	int n;
	int count;
	unsigned int type;
	EntityType* prototype;

	memmove(
		((unsigned char*) (&sim_Globals.gm_RoundTaxStatHistory)),
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x4)),
		0x40
	);
	memmove(
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x44)),
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x48)),
		0x40
	);
	memmove(
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x88)),
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x8c)),
		0x40
	);
	memmove(
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0xcc)),
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0xd0)),
		0x40
	);
	memmove(
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x110)),
		((unsigned char*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x114)),
		0x40
	);
	(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x40)) = 0;
	(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x84)) = 0;
	(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0xc8)) = 0;
	(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x10c)) = 0;
	(*(int*) ((char*) sim_Globals.gm_RoundTaxStatHistory + 0x150)) = 0;
	gm_QueuedCommandCount = 0;
	i = 0;
	p = ((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x198));
	do {
		/* Keep out marked escaped in C1 when gm_CalcEntityTaxSlots is in the same TU. */
		if (0) {
			memmove(out, out, 0);
		}
		gm_CalcEntityTaxSlots(i, out, flag);
		count = gm_QueuedCommandCount;
		*(int*) (p + 4) = 0;
		*(int*) p = 0;
		if (count > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		p += 0x21c;
		i++;
	} while ((int) p < (int) ((unsigned char*) ((char*) spiel_ActorSlots.g_entity_base + 0x198)));

	if (flag & 1) {
		gm_ApplyFaithLaw();
	}
	if (flag & 1) {
		ent = (unsigned char*) gm_StartFilteredEntitySearch(1, 5, 7);
		if (ent != 0) {
			n = 0;
			do {
				if (n >= 8) {
					break;
				}
				if (*(unsigned short*) (ent + 0x27) != 0xffff) {
					type = ent[0];
					prototype = &(*(EntityType**) (&gm_QueryBaseRegistry.lpGebaeudePROT))[type];
					((unsigned char**) out)[n] = ent;
					vals[n] = prototype->level;
					n++;
				}
				ent = (unsigned char*) gm_FindNextFilteredEntity();
			} while (ent != 0);
		}
	}

	i = 0;
	do {
		*(int*) (*(EntityInstance**) (&spiel_BuildingStateData.lpGebaeudeINST))[i].counter = 0;
		if ((*(EntityInstance**) (&spiel_BuildingStateData.lpGebaeudeINST))[i].type >= 0xb &&
			(*(EntityInstance**) (&spiel_BuildingStateData.lpGebaeudeINST))[i].type <= 0xd) {
			*(int*) (*(EntityInstance**) (&spiel_BuildingStateData.lpGebaeudeINST))[i].extra = 0;
		}
		i++;
	} while (i < 0x100);
}

/* --- gm_FindRichestEntity.c --- */
static int gm_RichestEntityYear = -1;
static int gm_RichestEntityWealth = -1000000;
static int* gm_RichestEntity = 0;

/* ADDRESS: GOLDTL 0x004fd400 */
/* ADDRESS: GOLDDETL 0x004e8f30 */
/* ADDRESS: GOLDDE 0x004fad60 */
int gm_FindRichestEntity(short* out, int* value)
{
	int* rec;
	int now;
	int limit;
	int best;
	int i;
	int v;
	unsigned char* p;
	int ret;

	now = gm_ClockTimestampNow.a;
	rec = gm_RichestEntity;
	best = -100000;
	limit = 0xffff;
	if (rec == 0 || gm_RichestEntityYear < now || *(unsigned short*) rec == 0xffff || ((unsigned char*) rec)[8] == 0) {
		gm_RichestEntityYear = now;
		i = 0;
		p = (unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2;
		while ((int) p < (int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x65402) {
			if (*(unsigned short*) (p - 2) != 0xffff && *p < 0xa && p[6] > 0) {
				v = gm_CalcPersonWealth(i);
				if (v > best) {
					best = v;
					limit = i;
				}
			}
			p += 0x21c;
			i++;
		}
		if (limit != 0xffff) {
			rec = (int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + limit * 0x21c);
			gm_RichestEntityWealth = best;
			gm_RichestEntity = rec;
		}
		else {
			rec = 0;
			gm_RichestEntity = rec;
			gm_RichestEntityWealth = 0xc80;
		}
	}
	if (rec != 0) {
		ret = 1;
		*out = *(short*) rec;
	}
	else {
		ret = 0;
		*out = -1;
	}
	*value = gm_RichestEntityWealth;
	return ret;
}

/* --- gm_ApplyPredigtCollection.c --- */

/* ADDRESS: GOLDTL 0x004fd4f0 */
/* ADDRESS: GOLDDETL 0x004e9020 */
/* ADDRESS: GOLDDE 0x004fae50 */
int gm_ApplyPredigtCollection(BUILDING_RECORD* building, PREDIGT_RESULT* out)
{
	GM_LAW_ENTRY law;
	union {
		short richest_slot;
		float multiplier;
	} scratch;
	int donor_count;
	int total_donations;
	float mood_delta;
	/* Round wealth to single precision before both divisions. */
	volatile float divisor;
	int richest_wealth;
	int skill_value;

	PREDIGT_ENTITY* building_entity;
	PREDIGT_ENTITY* donor;
	float donation_factor;
	float rank_factor;
	int i;
	int donation;

	total_donations = 0;
	donor_count = 0;
	gm_FindRichestEntity(&scratch.richest_slot, &richest_wealth);
	if (building->slot_index.u16 == 0xffff) {
		return 0;
	}
	building_entity = &((PREDIGT_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[building->slot_index.u16];
	gm_GetEntitySkill((char*) building_entity, 4);
	gm_GetLawEntry(2, &law);
	scratch.multiplier = gm_GetBuildingTechEffect((int) building, 9, 1) * 0.0125f + 1.0f;
	for (i = 0; i < 768; i++) {
		donor = &((PREDIGT_ENTITY*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
		if (donor->entity_index == 0xffff || donor->kind == 6 || donor->kind == 7 || donor->kind == 8 ||
			donor->kind >= 10) {
			continue;
		}
		if (donor->entity_id == building_entity->entity_id) {
			continue;
		}
		rank_factor = donor->rank * 0.25f;
		if (donor->side == building_entity->side) {
			donation_factor = rank_factor * scratch.multiplier;
			mood_delta = 0.05f;
		}
		else {
			if (law.value == 2) {
				donation_factor = rank_factor * (double) scratch.multiplier * 0.8;
			}
			else if (building_entity->side == law.value) {
				donation_factor = rank_factor * (double) scratch.multiplier * 0.7;
			}
			else {
				donation_factor = rank_factor * (double) scratch.multiplier * 0.6;
			}
			mood_delta = -0.05f;
		}
		if (!(donation_factor >= gm_RandomFloat01() * 2.0f)) {
			continue;
		}
		divisor = richest_wealth;
		donation =
			((MAX(gm_CalcPersonWealth(donor->entity_index) / divisor * 160.0f, 0.0f) + 160.0f) * donation_factor);
		total_donations += donation;
		cm_RequestTransferCurrencyNoKill(-1, donor->entity_id, gm_ActiveTownIndex, donation);
		donor_count++;
		if (donor->mood < 0.95f && donor->mood > 0.05f) {
			cm_RequestChangeFloat(donor->entity_id, 0x1d0, mood_delta);
		}
		if (out->preacher != 0) {
			skill_value = (gm_CalcSkillDuelScore((char*) building_entity, (char*) donor, 4) * 10.0f + 1.0f);
			cm_RequestCopyEntityData(out->preacher->entity_id, donor->entity_id, skill_value, 1);
		}
	}
	out->donor_count = donor_count;
	out->total_donations = total_donations;
	return 1;
}

/* --- gm_ApplyFaithLaw.c --- */
void cm_RequestChangeAttribute(void);
typedef struct FAITH_SLOT {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int entity_id;
	char pad8[2];
	unsigned short age;
	unsigned char faith;
	char padd[0x170 - 0xd];
	char* house;
	char pad174[0x1d0 - 0x174];
	float piety;
	char pad1d4[0x21c - 0x1d4];
} FAITH_SLOT;
int gm_TryRecordCrime(int, int, int, int, int);

/* Per-frame object tick: on every fourth frame, walks the object table and
 * either advances the animation of the visible objects or updates the state of
 * the objects selected by the current filter. */

/* ADDRESS: GOLDTL 0x004fd780 */
/* ADDRESS: GOLDDETL 0x004e92b0 */
/* ADDRESS: GOLDDE 0x004fb0e0 */
void gm_ApplyFaithLaw(void)
{
	GM_LAW_ENTRY info;
	int faith_law_mode;
	int new_faith_value;
	int arg;
	int i;
	int excluded_faith_state;
	int crime;

	if (((*(int*) &gm_ClockTimestampNow) % 4) != 0) {
		return;
	}
	gm_GetLawEntry(2, &info);
	faith_law_mode = info.value;
	if (faith_law_mode == 2) {
		gm_QueuedCommandCount = 0;
		for (i = 0; i < 768; i++) {
			if (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].id != 0xffff) {
				if (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind < 10 &&
					((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind > 0 &&
					((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind != 6 &&
					((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind != 7 &&
					((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind != 8 &&
					((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].age >= 0xc) {
					if (gm_RandomFloat01() * 0.2f > ((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].piety) {
						new_faith_value = (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].faith == 0);
						cm_RequestChangeFloat(
							((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_id,
							0x1d0,
							gm_RandomFloat01() * 0.5f + 0.25f
						);
						gm_QueuedCommandCount++;
						cm_BeginPacketFieldDelta(
							(char*) &((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i],
							((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_id
						);
						cm_AppendPacketFieldDelta(1, 1, 0xc, &new_faith_value);
						cm_RequestChangeAttribute();
						gm_QueuedCommandCount++;
						if (gm_QueuedCommandCount > 0x40) {
							cm_StepCommandQueue();
							gm_QueuedCommandCount = 0;
						}
					}
				}
			}
		}
		gm_QueuedCommandCount = 0;
		return;
	}
	if (faith_law_mode == 0) {
		excluded_faith_state = 0;
		crime = 1;
	}
	else {
		excluded_faith_state = 1;
		crime = 0;
	}
	gm_QueuedCommandCount = 0;
	for (i = 0; i < 768; i++) {
		if (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].id != 0xffff) {
			if (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind < 10 &&
				((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind > 0 &&
				((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind != 6 &&
				((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind != 7 &&
				((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].kind != 8 &&
				((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].age >= 0xc &&
				((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].faith != excluded_faith_state) {
				arg = -1;
				if (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].house != 0) {
					arg = *(int*) (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].house + 1);
				}
				if (gm_TryRecordCrime(
						2,
						crime,
						((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_id,
						-1,
						arg
					) != -1) {
					gm_QueuedCommandCount++;
				}
				if (((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].piety > 0.1f) {
					cm_RequestChangeFloat(
						((FAITH_SLOT*) spiel_ActorSlots.gm_EntitySlotTable)[i].entity_id,
						0x1d0,
						-0.1f
					);
				}
				gm_QueuedCommandCount++;
				if (gm_QueuedCommandCount > 0x40) {
					cm_StepCommandQueue();
					gm_QueuedCommandCount = 0;
				}
			}
		}
	}
	gm_QueuedCommandCount = 0;
}

/* --- gm_FindOrAllocHeadSet.c --- */
/* clang-format off */
/* clang-format on */

/* SIZE 0x44 */
/* ADDRESS: GOLDDETL 0x004e9500 */
/* ADDRESS: GOLDDE 0x004fb330 */
HEAD_SET* gm_FindOrAllocHeadSet(int which, int key)
{
	HEAD_SET* base;
	int i;

	i = 0;
	if (which == 0) {
		base = gm_MaleHeadSets;
	}
	else if (which == 1) {
		base = gm_FemaleHeadSets;
	}
	else {
		return 0;
	}
	for (; i < 0x5f; i++) {
		if (base[i].key == 0) {
			break;
		}
		if (base[i].key == key) {
			gm_ResolveHeadSetIcons(&base[i]);
			return &base[i];
		}
	}
	return &base[i];
}

/* --- gm_SelectEntityHeadSet.c --- */
/* Next gm_PortraitHeadSets slot to overwrite. */
/* ADDRESS: GOLDTL 0x00773d60 */
/* ADDRESS: GOLDDETL 0x0071d080 */
int gm_HeadSetRotationIdx = 0;
int gm_HeadIconAllocCursor = 0;

/* Head sets built from an entity's own model name and portrait. */
#if !defined(REBREW_SERVER)
SIM_GLOBALS sim_Globals;
#endif

/* ADDRESS: GOLDTL 0x004fda30 */
/* ADDRESS: GOLDDETL 0x004e9560 */
/* ADDRESS: GOLD 0x004fb390 */
/* ADDRESS: GOLDDE 0x004fb390 */
HEAD_SET* gm_SelectEntityHeadSet(unsigned int entityIndex)
{
	HEAD_SET* headSet;
	char* srcName;
	int* headEntry;
	int entOff;
	int idx;
	int portraitId;
	int dstOff;
	int i;

	headSet = 0;
	idx = 0;
	entOff = entityIndex * 0x21c;
	if (!*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x164))) {
		if ((float) *(unsigned short*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0xa)) <
			*(float*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x20))) {
			return *(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) == 0
					   ? &gm_BoyHeadSet
					   : &gm_GirlHeadSet;
		}
	}
	srcName = (char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x1f4));
	if (*srcName &&
		(portraitId = *(int*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x18c))) != -1) {
		char ch;
		char* cp;
		char* dst;
		gm_HeadSetRotationIdx = (gm_HeadSetRotationIdx + 1) % 8;
		idx = gm_HeadSetRotationIdx;
		cp = srcName;
		dst = sim_Globals.gm_PortraitHeadSets[idx].name;
		do {
			ch = *cp;
			*dst = ch;
			cp++;
			dst++;
		} while (ch);
		for (i = 0; i < 4; i++) {
			sim_Globals.gm_PortraitHeadSets[idx].head[i] = portraitId - 0x639;
		}
		return &sim_Globals.gm_PortraitHeadSets[idx];
	}
	if (*(char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x2)) == 0x11) {
		dstOff = (gm_RandomMod(3) & 0xffff) * 0x44;
		return (HEAD_SET*) (dstOff + ((int) gm_SpyHeadSets));
	}
	if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x164))) {
		if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) == 0) {
			headSet = (HEAD_SET*) gm_MaleHeadSets;
		}
		else if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) == 1) {
			headSet = (HEAD_SET*) gm_FemaleHeadSets;
		}
		headEntry = (int*) headSet;
		for (; idx < 0x5f; idx++, headEntry = (int*) ((char*) headEntry + 0x44)) {
			if (*headEntry == 0) {
				break;
			}
			if (*headEntry ==
				*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x164))) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
		}
		return &headSet[idx];
	}
	if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x165))) {
		if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) == 0) {
			headSet = (HEAD_SET*) gm_WorkerMaleHeadSets;
		}
		else if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) == 1) {
			headSet = (HEAD_SET*) gm_WorkerFemaleHeadSets;
		}
		headEntry = (int*) headSet;
		do {
			if (*headEntry == 0) {
				break;
			}
			if (*headEntry ==
				*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x165))) {
				gm_ResolveHeadSetIcons(&headSet[idx]);
				return &headSet[idx];
			}
			idx++;
			headEntry = (int*) ((char*) headEntry + 0x44);
		} while (idx < 0x23);
		if (idx < 0x23) {
			return &headSet[idx];
		}
	}
	if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) == 0) {
		headSet = (HEAD_SET*) gm_WorkerMaleHeadSets;
	}
	else if (*(unsigned char*) (entOff + ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 0x9)) == 1) {
		headSet = (HEAD_SET*) gm_WorkerFemaleHeadSets;
	}
	return headSet;
}

/* --- gm_PickRandomWorkerHeadSet.c --- */
/* clang-format off */
/* clang-format on */

/* SIZE 0x44 */
HEAD_SET* gm_PickRandomWorkerHeadSet(void)
{
	switch ((unsigned short) gm_RandomMod(4)) {
	case 0:
		return &gm_WorkerMaleHeadSets[(unsigned short) gm_RandomMod(0x19)];
	case 1:
		return &gm_WorkerFemaleHeadSets[(unsigned short) gm_RandomMod(5)];
	case 2:
		return &gm_MaleHeadSets[(unsigned short) gm_RandomMod(0x46)];
	case 3:
		return &gm_FemaleHeadSets[(unsigned short) gm_RandomMod(0x46)];
	}
	return 0;
}

/* --- d3_UpdateEntityTextureVariant.c --- */
extern char SelectTextureSet(void* e, void* o, unsigned char lod, char refresh);

/* ADDRESS: GOLDTL 0x004fdcf0 */
/* ADDRESS: GOLDDETL 0x004e9770 */
/* ADDRESS: GOLDDE 0x004fb5a0 */
void d3_UpdateEntityTextureVariant(int* entityRecord)
{
	char* sceneObject;
	char* sceneContext;
	char* textureResource;
	char* variantInfo;
	unsigned int variantIndex;

	variantIndex = 0;
	if (entityRecord == 0) {
		return;
	}
	sceneObject = *(char**) ((char*) entityRecord + 0x184);
	if (sceneObject == 0) {
		return;
	}
	sceneContext = *(char**) (sceneObject + 0x34);
	textureResource = *(char**) (sceneContext + 0x1ec) + 0xf4;
#if defined(REBREW_GOLD)
	variantInfo = *(char**) (textureResource + 0x10);
#else
	variantInfo = *(char**) (textureResource + 0x318);
#endif
	if (*(char**) (sceneObject + 0x88) != d3_SceneCtxData.d3_Universes) {
#if defined(REBREW_GOLD)
		if (*(int*) (variantInfo + 0x1e4) <= 4) {
			variantIndex = (unsigned int) entityRecord[1] % (unsigned int) *(int*) (variantInfo + 0x1e4);
		}
		else {
			variantIndex = (unsigned int) entityRecord[1] & 3;
		}
#else
		if (*(int*) (variantInfo + 0x1e8) <= 4) {
			variantIndex = (unsigned int) entityRecord[1] % (unsigned int) *(int*) (variantInfo + 0x1e8);
		}
		else {
			variantIndex = (unsigned int) entityRecord[1] & 3;
		}
#endif
		sceneObject[0x23a] = variantIndex;
	}
	if (ch_RenderSceneId == *(int*) (sceneObject + 0x2c)) {
		SelectTextureSet(sceneContext, textureResource, variantIndex, 1);
	}
}

/* --- gm_ResolveHeadSetIcons.c --- */
/* clang-format off */
/* clang-format on */

/* SIZE 0x44 */
/* clang-format off */
/* clang-format on */

/* ADDRESS: GOLDTL 0x004fdd70 */
/* ADDRESS: GOLDDETL 0x004e97f0 */
/* ADDRESS: GOLDDE 0x004fb620 */
void gm_ResolveHeadSetIcons(HEAD_SET* hs)
{
	char base[0x80];
	char kind[0x80];
	char icon[0x80];
	char* p;
	int j;
	int i;
	int* slot;

	if (hs->head[0] != 0xff) {
		return;
	}
	strcpy(base, hs->name);
	p = strrchr(base, '_');
	if (p != 0) {
		strcpy(kind, p + 1);
		*p = 0;
	}
	for (i = 0, slot = hs->head; i < 4; i++, slot++) {
		sprintf(icon, "%s_HEAD%i_%s_ICON.bmp", base, i, kind);
		*slot = 0xff;
		for (j = 0; j < gm_HeadIconCount; j++) {
			if (gm_HeadIconEntries[j * 0x30] == 0) {
				break;
			}
			if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
				*slot = j;
				goto next;
			}
		}
		sprintf(icon, "%s_HEAD%i_ICON.bmp", base, i);
		*slot = 0xff;
		for (j = 0; j < gm_HeadIconCount; j++) {
			if (gm_HeadIconEntries[j * 0x30] == 0) {
				break;
			}
			if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
				*slot = j;
				goto next;
			}
		}
	next:;
	}
}

/* --- gm_FindHeadIconIndex.c --- */
int strcmpi(const char* a, const char* b);

/* ADDRESS: GOLDDETL 0x004e9940 */
/* ADDRESS: GOLDDE 0x004fb770 */
int gm_FindHeadIconIndex(char* name)
{
	char base[128];
	char full[128];
	char suffix[128];
	char* p;
	int result;
	int i;
	int j;

	result = 0xff;
	strcpy(base, name);
	p = strrchr(base, '_');
	if (p != 0) {
		strcpy(suffix, p + 1);
		*p = 0;
	}
	for (i = 0; i < 4 && result == 0xff; i++) {
		sprintf(full, "%s_HEAD%i_%s_ICON.bmp", base, i, suffix);
		if (strstr(base, "zigeunermeister") != 0) {
			sprintf(full, "%s_HEAD%i_ICON.bmp", base, i);
		}
		for (j = 0; j < gm_HeadIconCount; j++) {
			if (gm_HeadIconEntries[j * 0x30] == 0) {
				break;
			}
			if (strcmpi(full, gm_HeadIconEntries + j * 0x30) == 0) {
				result = j;
				break;
			}
		}
	}
	if (result == 0xff) {
		return 0;
	}
	return result;
}

/* --- ch_AssignHeadIcon.c --- */
#if defined(REBREW_GOLD)
/* clang-format off */
/* clang-format on */

/* SIZE 0x190 */
typedef struct Figure {
	unsigned short id;
	char pad2[2];
	unsigned int seed;
	char pad8[0x184 - 8];
	char* model;
	char pad188[4];
	int icon;
} Figure;

/* SIZE 0x44 */
/* clang-format off */
/* clang-format on */
/* ADDRESS: GOLD 0x004fb890 */
void ch_AssignHeadIcon(Figure* f)
{
	char icon[0x80];
	int i;
	int j;
	int found;

	found = 0;
	if (f == 0) {
		return;
	}
	if (f->model != 0 && gm_HeadIconEntries != 0) {
		int lod;
		char* o;
		char* lst;
		char* name;

		if (*(char**) (f->model + 0x88) == d3_SceneCtxData.d3_Universes) {
			return;
		}
		o = *(char**) (*(char**) (f->model + 0x34) + 0x1ec) + 0xf4;
		lst = *(char**) (o + 0x10);
		lod = *(unsigned char*) (o + 0x195);
		for (i = 0; i < *(int*) (lst + 0x1e0); i++) {
			if (found != 0) {
				return;
			}
			name = *(char**) (lst + 0x204) + (*(int*) (lst + 0x1e0) * lod + i) * 0x40;
			if (*name == 0) {
				continue;
			}
			if (strstr(name, "kopf") != 0 || strstr(name, "KOPF") != 0 || strstr(name, "HEAD") != 0 ||
				strstr(name, "head") != 0) {
				sprintf(icon, "%s_ICON.bmp", name);
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						found = 1;
						f->icon = j + 0x639;
						break;
					}
				}
			}
		}
		if (found != 0) {
			return;
		}
	}
	else {
		HEAD_SET* hs;
		int n;
		char base[0x80];
		char kind[0x80];
		char* p;

		hs = gm_SelectEntityHeadSet(f->id);
		n = 0;
		if (hs->head[0] == 0xff) {
			strcpy(base, hs->name);
			p = strrchr(base, '_');
			if (p != 0) {
				strcpy(kind, p + 1);
				*p = 0;
			}
			hs->head[0] = 0;
			for (i = 0; i < 4; i++) {
				sprintf(icon, "%s_HEAD%i_%s_ICON.bmp", base, i, kind);
				if (strstr(base, "zigeunermeister") != 0) {
					sprintf(icon, "%s_HEAD%i_ICON.bmp", base, i);
				}
				hs->head[i] = 0xff;
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						hs->head[i] = j;
						break;
					}
				}
			}
		}
		for (; n < 4; n++) {
			if (hs->head[n] == 0xff) {
				break;
			}
		}
		if (n != 0) {
			f->icon = hs->head[f->seed % n] + 0x639;
			return;
		}
	}
	f->icon = 0x639;
}
#else
/* clang-format off */
/* clang-format on */

/* SIZE 0x190 */
typedef struct Figure {
	unsigned short id;
	char pad2[2];
	unsigned int seed;
	char pad8[0x184 - 8];
	char* model;
	char pad188[4];
	int icon;
} Figure;

/* SIZE 0x44 */
/* clang-format off */
/* clang-format on */
/* ADDRESS: GOLDTL 0x004fdfe0 */
/* ADDRESS: GOLDDE 0x004fb890 */
/* ADDRESS: GOLDDETL 0x004e9a60 */
void ch_AssignHeadIcon(Figure* f)
{
	char icon[0x80];
	int i;
	int j;
	int found;

	found = 0;
	if (f == 0) {
		return;
	}
	if (f->model != 0 && gm_HeadIconEntries != 0) {
		int lod;
		char* o;
		char* lst;
		char* name;

		if (*(char**) (f->model + 0x88) == d3_SceneCtxData.d3_Universes) {
			return;
		}
		o = *(char**) (*(char**) (f->model + 0x34) + 0x1ec) + 0xf4;
		lst = *(char**) (o + 0x318);
		lod = *(unsigned char*) (o + 0x4a1);
		for (i = 0; i < *(int*) (lst + 0x1e4) && found == 0; i++) {
			name = *(char**) (lst + 0x200) + (*(int*) (lst + 0x1e4) * lod + i) * 0x40;
			if (*name == 0) {
				continue;
			}
			if (strstr(name, "kopf") != 0 || strstr(name, "KOPF") != 0 || strstr(name, "HEAD") != 0 ||
				strstr(name, "head") != 0) {
				sprintf(icon, "%s_ICON.bmp", name);
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						found = 1;
						f->icon = j + 0x639;
						break;
					}
				}
			}
		}
		if (found != 0) {
			return;
		}
	}
	else {
		HEAD_SET* hs;
		int n;
		char base[0x80];
		char kind[0x80];
		char* p;

		hs = gm_SelectEntityHeadSet(f->id);
		n = 0;
		if (hs->head[0] == 0xff) {
			strcpy(base, hs->name);
			p = strrchr(base, '_');
			if (p != 0) {
				strcpy(kind, p + 1);
				*p = 0;
			}
			hs->head[0] = 0;
			for (i = 0; i < 4; i++) {
				sprintf(icon, "%s_HEAD%i_%s_ICON.bmp", base, i, kind);
				if (strstr(base, "zigeunermeister") != 0) {
					sprintf(icon, "%s_HEAD%i_ICON.bmp", base, i);
				}
				hs->head[i] = 0xff;
				for (j = 0; j < gm_HeadIconCount; j++) {
					if (gm_HeadIconEntries[j * 0x30] == 0) {
						break;
					}
					if (strcmpi(icon, &gm_HeadIconEntries[j * 0x30]) == 0) {
						hs->head[i] = j;
						break;
					}
				}
			}
		}
		for (; n < 4; n++) {
			if (hs->head[n] == 0xff) {
				break;
			}
		}
		if (n != 0) {
			f->icon = hs->head[f->seed % n] + 0x639;
			return;
		}
	}
	f->icon = 0x639;
}
#endif

/* --- ch_SpawnEntityCharacter.c --- */
char* ch_CreateAtPosition(char*, float*);
#if defined(REBREW_GOLD)
int sprintf(char*, const char*, ...);
#endif
void d3_SetObjectRotation(char*, int*);
/* ADDRESS: GOLD 0x004fbb80 */
/* ADDRESS: GOLDDE 0x004fbb80 */
/* ADDRESS: GOLDTL 0x004fe2e0 */
/* ADDRESS: GOLDDETL 0x004e9d60 */
int ch_SpawnEntityCharacter(char* entity, int sceneCtx, int* posPtr, int* rotPtr, int parentObj, int* dummyName)
{
	int savedContext;
	int found;
	float def[4];
	float opt[4];
	int* rot;
	int* pos;
	int dummy_or_head_set;
	char* character_asset_name;

	savedContext = d3_CurrentContextIndex;
	found = 0;
	def[0] = 0.0f;
	def[1] = 0.0f;
	def[2] = 0.0f;
	def[3] = 0.0f;
	pos = posPtr;
	if (pos == 0) {
		pos = (int*) def;
	}
	rot = rotPtr;
	if (rot == 0) {
		rot = (int*) def;
	}
	if (sceneCtx < 0) {
		return 0;
	}
	d3_SelectSceneContext(sceneCtx, 1);
	if (dummyName != 0) {
		dummy_or_head_set = d3_FindSceneObject(parentObj, 0x100, 0, dummyName);
		if (dummy_or_head_set != 0) {
			found = 1;
		}
	}
	if (found || pos != 0 || rot != 0) {
		if (found) {
			d3_TransformPoint(dummy_or_head_set, (int) ((char*) dummy_or_head_set + 0x4c), opt);
		}
		else {
			*(int*) &opt[0] = pos[0];
			*(int*) &opt[1] = pos[1];
			*(int*) &opt[2] = pos[2];
		}
		dummy_or_head_set = (int) gm_SelectEntityHeadSet(*(unsigned short*) entity);
		if (dummy_or_head_set != 0) {
			character_asset_name = (char*) (dummy_or_head_set + 4);
			*(char**) (entity + 0x184) = ch_CreateAtPosition(character_asset_name, opt);
			if (*(char**) (entity + 0x184) != 0) {
				sprintf(*(char**) (*(char**) (entity + 0x184) + 0x34), "sp_%i", *(int*) (entity + 4));
#if defined(REBREW_GOLD)
				*(void**) (*(char**) (*(char**) (entity + 0x184) + 0x34) + 0x200) = (void*) entity;
#else
				*(void**) (*(char**) (*(char**) (entity + 0x184) + 0x34) + 0x204) = entity;
#endif
				*(int*) (*(char**) (*(char**) (entity + 0x184) + 0x34) + 0x48) = *(unsigned short*) entity | 0x3000000;
				if (rotPtr != 0) {
					d3_SetObjectRotation(*(char**) (*(char**) (entity + 0x184) + 0x34), rotPtr);
				}
				strcpy(entity + 0x1f4, character_asset_name);
				d3_UpdateEntityTextureVariant((int*) entity);
				ch_AssignHeadIcon((Figure*) entity);
			}
		}
	}
	d3_SelectSceneContext(savedContext, 1);
	return *(int*) (entity + 0x184);
}

/* --- init_SpawnBuildingCharacter.c --- */
char* gm_LookupEntityRecordById(int id);
int gm_CheckEntityType(char* e);
int init_AllocateGebaeudeSceneSlot(char* e);
int init_EnsureObjektSceneContext(char* q);
void ch_PreloadCharacterMotions(char* v, int n, ...);
void ch_SetVisible(char* v, int a);

/* ADDRESS: GOLDDETL 0x004e9ef0 */
/* ADDRESS: GOLDDE 0x004fbd10 */
char* init_SpawnBuildingCharacter(int id, int type, int sub, int x, int y)
{
	int old;
	ENTITY_SLOT* o;
	char* b;
	char* q;
	char* m;
	int h;

	q = 0;
	old = d3_CurrentContextIndex;
	o = (ENTITY_SLOT*) gm_LookupEntityRecordById(id);
	if (o == 0 || o->character_instance.p != 0) {
		return 0;
	}
	b = gm_StartFilteredEntitySearch(1, 1, type);
	if (b == 0) {
		return 0;
	}
	if (sub != -1) {
		q = (char*) gm_QueryEntities(((BUILDING_RECORD*) b)->object_list_head.s32, 1, 1, sub);
		if (q == 0) {
			return 0;
		}
	}
	if (gm_CheckEntityType(b)) {
		h = init_AllocateGebaeudeSceneSlot(b);
	}
	else if (q != 0) {
		h = init_EnsureObjektSceneContext(q);
	}
	else {
		h = 0;
	}
	if (h < 0) {
		return 0;
	}
	d3_SelectSceneContext(h, 1);
	if (q != 0) {
		m = ch_SelectRandomDummy();
		if (m != 0) {
			ch_SpawnEntityCharacter((char*) o, h, (int*) x, (int*) y, 0, (int*) m);
		}
		else {
			ch_SpawnEntityCharacter((char*) o, h, (int*) x, (int*) y, 0, (int*) "dummy_EINGANG");
		}
	}
	else {
		ch_SpawnEntityCharacter((char*) o, h, 0, 0, ((BUILDING_RECORD*) b)->scene_object.s32, (int*) "dummy_TUER");
	}
	if (o->character_instance.p != 0) {
		ch_PreloadCharacterMotions(o->character_instance.p, 1, "bewegung/gehen");
	}
	d3_SelectSceneContext(old, 1);
	if (o->character_instance.p == 0) {
		return 0;
	}
	*(int*) (o->character_instance.p + 0x2c) = type;
	*(int*) (o->character_instance.p + 0x30) = sub;
	if ((d2_VisitedBuilding != 0 && d2_VisitedBuilding != b) ||
		((*(char**) &d2_InteriorBuilding) != 0 && (*(char**) &d2_InteriorBuilding) != b)) {
		ch_SetVisible(o->character_instance.p, 0);
	}
	return o->character_instance.p;
}

/* --- gm_AgeAndUpdateEntity.c --- */

int gm_CanDeleteEntity(char*);
int gm_DecayServantHealth(char*);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, char*);
void cm_RequestChangeBits(int, int, int, int, int);
void gm_UpdateEntityPregnancy(char*);

/* ADDRESS: GOLDTL 0x004fe5f0 */
/* ADDRESS: GOLDDETL 0x004ea070 */
/* ADDRESS: GOLDDE 0x004fbe90 */
float gm_AgeAndUpdateEntity(char* entity)
{
	char msg[0xf8];
	char nb[0x200];
	char c;
	char kind;
	float updated_health;
	float age_or_effective_health;
	double effective_health;
	int e;
	int check_or_tech_effect;
	unsigned int packed_afflictions;
	int affliction_counter;
	unsigned short w = 0;

	if (*(unsigned short*) entity == 0xffff) {
		return -1.0f;
	}
	if (entity[2] == 0x0f) {
		check_or_tech_effect = gm_CanDeleteEntity(entity);
		if (check_or_tech_effect != 0) {
			cm_RequestKillSpieler(*(int*) (entity + 4), 1);
			gm_QueuedCommandCount += 1;
		}
		return -1.0f;
	}
	if (entity[2] == 0x14) {
		check_or_tech_effect = gm_DecayServantHealth(entity);
		if (check_or_tech_effect == 1) {
			c = 0;
			cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
			cm_AppendCommandSyncField(1, 1, (short) ((int) entity + (8 - (int) cm_AttrDeltaBase)), &c);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;

			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;

			*(int*) (msg + 0x58) = *(int*) (entity + 4);
			cm_SendCopyEntityData(msg);
			e = *(int*) (entity + 0x16c);
			if (e != 0 && *(unsigned short*) (e + 0x27) != 0xffff) {
				kind = *(char*) ((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
								 *(unsigned short*) (e + 0x27) * 0x21c);
				if (kind == 6 || kind == 7) {
					io_FormatTextBuffer(nb, 0x414a, *(unsigned short*) entity, e);
					/* cast extra */ he_PostEntityMessage(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
								 *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						(int) ("")
					);
				}
			}
		}
		return 0.0f;
	}
	packed_afflictions = *(int*) (entity + 0x2c);
	if (packed_afflictions != 0) {
		if ((packed_afflictions & 0xf) != 0) {
			if ((packed_afflictions & 0xf) == 1) {
				packed_afflictions &= 0xfffffff0;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfffffff0) | ((packed_afflictions >> 1) & 7);
			}
		}
		affliction_counter = (packed_afflictions >> 4) & 0xf;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xffffff0f;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xffffff0f) | ((packed_afflictions >> 1) & 0x70);
			}
		}
		affliction_counter = (packed_afflictions >> 8) & 0xf;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfffff0ff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfffff0ff) | ((packed_afflictions >> 1) & 0x700);
			}
		}
		affliction_counter = (packed_afflictions >> 0xc) & 3;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xffffcfff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xffffcfff) | ((packed_afflictions >> 1) & 0x1000);
			}
		}
		affliction_counter = (packed_afflictions >> 0xe) & 7;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfffe3fff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfffe3fff) | ((packed_afflictions >> 1) & 0xc000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x11) & 7;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfff1ffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfff1ffff) | ((packed_afflictions >> 1) & 0x60000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x14) & 7;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xff8fffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xff8fffff) | ((packed_afflictions >> 1) & 0x300000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x17) & 3;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xfe7fffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xfe7fffff) | ((packed_afflictions >> 1) & 0x800000);
			}
		}
		affliction_counter = (packed_afflictions >> 0x19) & 0xf;
		if (affliction_counter != 0) {
			if (affliction_counter == 1) {
				packed_afflictions &= 0xe1ffffff;
			}
			else {
				packed_afflictions = (packed_afflictions & 0xe1ffffff) | ((packed_afflictions >> 1) & 0xe000000);
			}
		}
		cm_RequestChangeBits(*(int*) (entity + 4), 0x2c, 4, packed_afflictions, -1);
		gm_QueuedCommandCount += 1;
	}
	if ((*(unsigned char*) (entity + 0x1cc) & 2) != 0) {
		updated_health = *(float*) (entity + 0x1c) - (float) ((gm_RandomMod(0x10) & 0xffff) + 0x11);
		cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
		cm_AppendPacketFieldDelta(4, 1, 0x1c, &updated_health);
		cm_RequestChangeAttribute();
		gm_QueuedCommandCount += 1;
		if (updated_health <= 0.0f) {
			c = 0;
			cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
			cm_AppendCommandSyncField(1, 1, (short) ((int) entity + (8 - (int) cm_AttrDeltaBase)), &c);
			cm_SendSetAttribute();
			gm_QueuedCommandCount += 1;
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;

			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;

			*(int*) (msg + 0x58) = *(int*) (entity + 4);
			cm_SendCopyEntityData(msg);
			gm_QueuedCommandCount += 1;
			e = *(int*) (entity + 0x16c);
			if (e != 0 && *(unsigned short*) (e + 0x27) != 0xffff) {
				kind = *(char*) ((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
								 *(unsigned short*) (e + 0x27) * 0x21c);
				if (kind == 6 || kind == 7) {
					io_FormatTextBuffer(nb, 0x1c51, e, *(unsigned short*) entity);
					/* cast extra */ he_PostEntityMessage(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
								 *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						(int) ("")
					);
					gm_QueuedCommandCount += 1;
				}
			}
		}
		return updated_health;
	}
	age_or_effective_health = *(unsigned short*) (entity + 0xa);
	if (age_or_effective_health <= *(float*) (entity + 0x20)) {
		updated_health = ((*(float*) (entity + 0x1c) - *(float*) (entity + 0x10)) / *(float*) (entity + 0x20)) *
							 age_or_effective_health +
						 *(float*) (entity + 0x10);
	}
	else {
		float adjusted;
		float penalty;
		adjusted = *(float*) (entity + 0x14);
		if (*(int*) (entity + 0x170) != 0) {
			check_or_tech_effect = gm_GetBuildingTechEffect(*(int*) (entity + 0x170), 8, 1);
			penalty = check_or_tech_effect * 0.0125f;
			penalty *= -3.0f;
			adjusted += penalty;
		}
		updated_health = adjusted / *(float*) (entity + 0x1c);
		updated_health += *(float*) (entity + 0x1c) - adjusted;
		cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
		cm_AppendPacketFieldDelta(4, 1, 0x1c, &updated_health);
		cm_RequestChangeAttribute();
		gm_QueuedCommandCount += 1;
	}
	effective_health = (double) *(int*) (entity + 0x24) + updated_health;
	age_or_effective_health = effective_health;
	if (effective_health <= 0.0) {
		c = 0;
		if ((*(unsigned char*) (entity + 0x1cc) & 1) != 0 && entity[2] != 6 && entity[2] != 7) {
			float cleared_health_adjustment = 0.0f;
			updated_health = 100.0f;
			cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &updated_health);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &cleared_health_adjustment);
			cm_RequestChangeAttribute();
			gm_QueuedCommandCount += 1;
			cm_RequestChangeBits(*(int*) (entity + 4), 0x1cc, 4, 2, 0);
			gm_QueuedCommandCount = gm_QueuedCommandCount + 1;
			return updated_health;
		}
		cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
		cm_AppendCommandSyncField(1, 1, (short) ((int) entity + (8 - (int) cm_AttrDeltaBase)), &c);
		cm_SendSetAttribute();
		gm_QueuedCommandCount += 1;
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x72;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;

		msg[0x36] = 2;
		*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;

		*(int*) (msg + 0x58) = *(int*) (entity + 4);
		cm_SendCopyEntityData(msg);
		gm_QueuedCommandCount += 1;
		e = *(int*) (entity + 0x16c);
		if (e != 0 && *(unsigned short*) (e + 0x27) != 0xffff) {
			kind = *(char*) ((char*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)) +
							 *(unsigned short*) (e + 0x27) * 0x21c);
			if (kind == 6 || kind == 7) {
				if ((*(unsigned char*) (entity + 0x1cc) & 4) != 0) {
					io_FormatTextBuffer(nb, 0x4080, entity + 0x30, entity + 0x40, *(unsigned short*) (entity + 0xa));
					/* cast extra */ he_PostEntityMessage(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
								 *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						(int) ("_NACHRICHTEN_DOMIZIL_05")
					);
				}
				else {
					io_FormatTextBuffer(nb, 0x1c51, e, *(unsigned short*) entity);
					/* cast extra */ he_PostEntityMessage(
						*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
								 *(unsigned short*) (*(int*) (entity + 0x16c) + 0x27) * 0x21c),
						-1,
						nb,
						0,
						0x60a,
						(int) ("")
					);
				}
				gm_QueuedCommandCount += 1;
			}
		}
		return 0.0f;
	}
	gm_UpdateEntityPregnancy(entity);
	if (age_or_effective_health > 0.0) {
		effective_health = age_or_effective_health;
	}
	else {
		effective_health = 0.0;
	}
	w = *(unsigned short*) (entity + 0xa) + 1;
	cm_BeginPacketFieldDelta(entity, *(int*) (entity + 4));
	cm_AppendPacketFieldDelta(2, 1, 10, &w);
	cm_RequestChangeAttribute();
	gm_QueuedCommandCount = gm_QueuedCommandCount + 1;
	return effective_health;
}

/* --- gm_SetEntityAge.c --- */

/* ADDRESS: GOLD 0x004fc6f0 */
/* ADDRESS: GOLDTL 0x004fee50 */
/* ADDRESS: GOLDDETL 0x004ea8d0 */
/* ADDRESS: GOLDDE 0x004fc6f0 */
void gm_SetEntityAge(char* o, int v)
{
	float f;
	float x;
	float s;
	float t;
	int n;

	if (o != 0) {
		f = (v & 0xffff);
		if (f <= ((ENTITY_SLOT*) o)->rotation.f32) {
			cm_RequestChangeFloat(
				((ENTITY_SLOT*) o)->entity_id.s32,
				0x1c,
				((ENTITY_SLOT*) o)->pos_z.f32 - ((ENTITY_SLOT*) o)->scale.f32
			);
		}
		else {
			x = ((ENTITY_SLOT*) o)->pos_z.f32;
			s = ((ENTITY_SLOT*) o)->pos_y;
			for (n = (f - ((ENTITY_SLOT*) o)->rotation.f32); n > 0; n--) {
				t = s / x;
				x = x - s + t;
			}
			cm_RequestChangeFloat(((ENTITY_SLOT*) o)->entity_id.s32, 0x1c, x - ((ENTITY_SLOT*) o)->scale.f32);
		}
		cm_BeginPacketFieldDelta(o, ((ENTITY_SLOT*) o)->entity_id.s32);
		cm_AppendPacketFieldDelta(2, 1, 10, (char*) &v);
		cm_RequestChangeAttribute();
		gm_QueuedCommandCount++;
	}
}

/* --- gm_EstimateEntityDeathAge.c --- */

/* ADDRESS: GOLDTL 0x004fef00 */
/* ADDRESS: GOLDDETL 0x004ea980 */
/* ADDRESS: GOLDDE 0x004fc7a0 */
int gm_EstimateEntityDeathAge(char* p)
{
	float v;
	float s;
	float t;
	int n;

	n = 0;
	s = *(float*) (p + 0x14);
	for (v = *(float*) (p + 0x1c); v > 1.0f; v = v - s + s / v) {
		n++;
	}
	t = *(float*) (p + 0x20) - *(unsigned short*) (p + 0xa);
	if (!(t > 0.0f)) {
		t = 0.0f;
	}
	return (*(unsigned short*) (p + 0xa) + n + t);
}

#endif

/* Simulation entity records are 0x21c bytes, based at g_slot_table
 * (0x100358a0). Fields used here: +0x00 slot id (0xffff = free), +0x02 state
 * byte, +0x04 entity id, +0x08 usable flag, +0x0a weight, +0x20 float
 * threshold, +0x68 five linked children.
 *
 * Records are addressed by byte offset into g_slot_table, not through a struct
 * pointer. Subscripting the array keeps the pure record offset in a register
 * and leaves the symbol as each access's displacement (`lea ecx,[eax+eax*8]` /
 * `shl ecx,2` / `cmp word[ecx+g_slot_table+0x0]`), as in the target. A struct
 * pointer built from the address of a scalar folds the final *4 into the SIB
 * scale and adds the symbol into the pointer, which cost every access in both
 * scan loops. */

/* Client-only family check (the Gold T&L client's sim order).  No server
 * function calls it, so /OPT:REF discards it; its absolute fixups still count
 * toward LINK's .reloc reservation. */
#if defined(REBREW_SERVERDE)
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int h;
	unsigned char alive;
	char pad9;
	unsigned short age;
	char padc[4];
	float lo;
	char pad14[8];
	float hi;
	float span;
	int bonus;
	char pad28[0x21c - 0x28];
} HEALTH_DELTA_ENTITY_VIEW;

int cm_AppendCommandSyncField(unsigned char type, unsigned char count, short id, char* data);
void cm_SendCopyEntityData(char* msg);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeFloat(int entity_id, int offset, float delta);

float gm_ApplyEntityHealthDelta(unsigned short id, int delta)
{
	char dead;
	float res;
	char msg[0xf8];
	HEALTH_DELTA_ENTITY_VIEW* e;

	e = &((HEALTH_DELTA_ENTITY_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[id];
	if (e->id == 0xffff || e->kind == 10 || e->alive == 0) {
		return -1.0f;
	}
	if (e->kind != 0x14) {
		res = (e->age <= e->span ? (e->hi - e->lo) / e->span * e->age + e->lo : e->hi) + ((float) e->bonus + delta);
		res = (res > 0.0 ? res : 0.0);
		if (res <= 0.0) {
			dead = 0;
			cm_BeginPacketFieldDelta((char*) e, e->h);
			cm_AppendCommandSyncField(1, 1, ((char*) e - cm_AttrDeltaBase + 8), &dead);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = e->h;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = (*(pos14_7f4c00*) &(*(int*) (&gm_ClockTimestampNow)));
			*(int*) (msg + 0x58) = e->h;
			cm_SendCopyEntityData(msg);
			return 0.0f;
		}
		cm_BeginPacketFieldDelta((char*) e, e->h);
		cm_AppendPacketFieldValue(4, 1, 0x24, &delta);
		cm_RequestChangeAttribute();
		return res;
	}
	{
		float d;

		d = delta;
		res = e->hi;
		res += d;
		if (res <= 0.0) {
			dead = 0;
			cm_BeginPacketFieldDelta((char*) e, e->h);
			cm_AppendCommandSyncField(1, 1, ((char*) e - cm_AttrDeltaBase + 8), &dead);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = e->h;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = (*(pos14_7f4c00*) &(*(int*) (&gm_ClockTimestampNow)));
			*(int*) (msg + 0x58) = e->h;
			cm_SendCopyEntityData(msg);
			return 0.0f;
		}
		cm_RequestChangeFloat(e->h, 0x1c, d);
		return res;
	}
}
#endif

#if !defined(REBREW_SERVER)
typedef struct {
	unsigned short id;
	char pad2[6];
	unsigned char x8;
	char pad9;
	unsigned short xa;
	char padc[4];
	float f10;
	char pad14[8];
	float f1c;
	float f20;
	int x24;
} ENTITY_HEALTH_OBJ;
/* SIZE 0x28 */

/* ADDRESS: GOLDDETL 0x004eaa00 */
/* ADDRESS: GOLDDE 0x004fc820 */
float gm_GetEntityHealth(ENTITY_HEALTH_OBJ* p)
{
	float x;
	float v;

	if (p->id == 0xffff) {
		return -1.0f;
	}
	if (p->x8 == 0) {
		return -1.0f;
	}
	x = p->xa;
	if (x <= p->f20) {
		v = x * ((p->f1c - p->f10) / p->f20) + p->f10;
	}
	else {
		v = p->f1c;
	}
	v += p->x24;
	return (v > 0.0 ? v : 0.0);
}

typedef struct {
	unsigned short id;
	char p2[6];
	char active;
	char p9;
	unsigned short cur;
	char pc[4];
	float lo;
	char p14[8];
	float hi;
	float max;
} ENTITY_HEALTH_VIEW;
/* SIZE 0x24 */

/* ADDRESS: GOLDDETL 0x004eaa70 */
/* ADDRESS: GOLDDE 0x004fc890 */
float gm_GetEntityMaxHealth(ENTITY_HEALTH_VIEW* bar)
{
	float v;

	if (bar->id == 0xffff) {
		return -1.0f;
	}
	if (bar->active == 0) {
		return -1.0f;
	}
	v = bar->cur;
	if (v <= bar->max) {
		return (bar->hi - bar->lo) / bar->max * v + bar->lo;
	}
	return bar->hi;
}

/* ADDRESS: GOLDTL 0x004ff040 */
/* ADDRESS: GOLDDETL 0x004eaac0 */
/* ADDRESS: GOLDDE 0x004fc8e0 */
float gm_GetEntityHealthRatio(char* ent)
{
	ENTITY_HEALTH_VIEW* bar = (ENTITY_HEALTH_VIEW*) ent;
	if (bar->id == 0xffff) {
		return 0.0f;
	}
	if (bar->active == 0) {
		return 0.0f;
	}
	return gm_GetEntityHealth((ENTITY_HEALTH_OBJ*) bar) / gm_GetEntityMaxHealth(bar);
}

/* Named float addends: the two rounding stores die late and leave the
 * reference's fxch; fxch before faddp. */
/* ADDRESS: GOLDTL 0x004ff080 */
float gm_CalcEntityHealthScore(unsigned short id)
{
	ENTITY_HEALTH_VIEW* p;
	float v;
	float a;
	float b;

	p = (ENTITY_HEALTH_VIEW*) (((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id]));
	if (p->active == 1 || p->active == 0) {
		return 0.0f;
	}
	v = gm_GetEntityMaxHealth(p);
	a = (gm_GetEntityHealth((ENTITY_HEALTH_OBJ*) p) / v * 0.8);
	b = (v * 0.001f * 0.2);
	return a + b;
}
#else
int sim_IsUnrelated(unsigned char* entity)
{
	int id;
	int slot_index;
	int child_index;
	int found;
	int count;
	unsigned char* candidate;

	if (entity[2] == 6 || entity[2] == 7) {
		return 0;
	}
	id = *(int*) (entity + 4);
	for (slot_index = 0; slot_index < 0x300; slot_index++) {
		candidate = spiel_ActorSlots.gm_EntitySlotTable + slot_index * 0x21c;
		found = 0;
		count = 0;
		if (*(int*) (candidate + 4) != id && (candidate[2] == 6 || candidate[2] == 7)) {
			if (*(int*) (candidate + 0x5c) == id || *(int*) (candidate + 0x60) == id ||
				*(int*) (candidate + 0x64) == id) {
				return 0;
			}
			for (child_index = 0; child_index < 5; child_index++) {
				if (*(int*) (candidate + 0x68 + child_index * 4) == id) {
					found |= 1;
					count++;
				}
				else if (*(int*) (candidate + 0x68 + child_index * 4) != -1) {
					count++;
				}
			}
			if (found && count < 5) {
				return 0;
			}
		}
	}
	return 1;
}
#endif

#if !defined(REBREW_SERVER)
/* --- gm_UpdateActiveEntities.c --- */
#pragma pack(2)
typedef struct {
	unsigned char kind;
	char pad1[1];
	int id;
	unsigned char active;
	unsigned char b7;
	unsigned short value;
	char pad10[0x1e - 0xa];
	float pos;
	char pad22[0x182 - 0x22];
	int flag;
	char pad186[0x21c - 0x186];
} ENTITY_UPDATE_SLOT;
#pragma pack()

void gm_MaintainNpcPopulation(void);

/* ADDRESS: GOLDTL 0x004ff0f0 */
/* ADDRESS: GOLDDETL 0x004eab00 */
/* ADDRESS: GOLDDE 0x004fc920 */
/* ADDRESS: GOLD 0x004fc920 */
void gm_UpdateActiveEntities(void)
{
	unsigned char* kind;
	int i;
	int v;

	gm_QueuedCommandCount = 0;
	for (i = 0; i < 768; i++) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		kind = &((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)))[i]
					.kind;
		if (*kind == 0x12) {
			v = 8;
			cm_BeginPacketFieldDelta(
				(char*) kind - 2,
				((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)))[i]
					.id
			);
			cm_AppendPacketFieldDelta(1, 1, 2, (char*) &v);
			cm_RequestChangeAttribute();
			++gm_QueuedCommandCount;
		}
	}
	for (i = 0; i < 768; i++) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if ((((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)))[i]
					 .kind < 10 ||
			 ((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)))[i]
					 .kind == 0x14) &&
			((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)))[i]
					.active != 0) {
			gm_AgeAndUpdateEntity(
				(char*) &((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																		0x2)))[i] -
				2
			);
			v = ((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)))[i]
					.value;
			if ((float) v ==
					((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																   0x2)))[i]
							.pos -
						1.0f &&
				((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x2)))[i]
						.flag != 0) {
				if (((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																   0x2)))[i]
						.b7 == 0) {
					cm_SendSwapEntityModel(
						((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																	   0x2)))[i]
							.id,
						"stallbursche_MANN"
					);
				}
				else {
					cm_SendSwapEntityModel(
						((ENTITY_UPDATE_SLOT*) ((GM_SLOT_TABLE_KIND*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
																	   0x2)))[i]
							.id,
						"magd_FRAU"
					);
				}
				++gm_QueuedCommandCount;
			}
		}
	}
	gm_MaintainNpcPopulation();
	gm_QueuedCommandCount = 0;
}

/* --- gm_ApplyEntityHealthDelta.c --- */
/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int h;
	unsigned char alive;
	char pad9;
	unsigned short age;
	char padc[4];
	float lo;
	char pad14[8];
	float hi;
	float span;
	int bonus;
	char pad28[0x21c - 0x28];
} HEALTH_DELTA_ENTITY_VIEW;

void cm_AppendPacketFieldValue(int, int, int, int*);

/* ADDRESS: GOLDTL 0x004ff210 */
/* ADDRESS: GOLDDETL 0x004eac20 */
/* ADDRESS: GOLDDE 0x004fca40 */
/* ADDRESS: GOLD 0x004fca40 */
float gm_ApplyEntityHealthDelta(unsigned short id, int delta)
{
	char dead;
	float res;
	char msg[0xf8];
	HEALTH_DELTA_ENTITY_VIEW* e;

	e = &((HEALTH_DELTA_ENTITY_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[id];
	if (e->id == 0xffff || e->kind == 10 || e->alive == 0) {
		return -1.0f;
	}
	if (e->kind != 0x14) {
		res = (e->age <= e->span ? (e->hi - e->lo) / e->span * e->age + e->lo : e->hi) + ((float) e->bonus + delta);
		res = (res > 0.0 ? res : 0.0);
		if (res <= 0.0) {
			dead = 0;
			cm_BeginPacketFieldDelta((char*) e, e->h);
			cm_AppendCommandSyncField(1, 1, (short) ((char*) e - cm_AttrDeltaBase + 8), &dead);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = e->h;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;
			*(int*) (msg + 0x58) = e->h;
			cm_SendCopyEntityData(msg);
			return 0.0f;
		}
		cm_BeginPacketFieldDelta((char*) e, e->h);
		cm_AppendPacketFieldValue(4, 1, 0x24, &delta);
		cm_RequestChangeAttribute();
		return res;
	}
	{
		float d;

		d = delta;
		res = e->hi;
		res += d;
		if (res <= 0.0) {
			dead = 0;
			cm_BeginPacketFieldDelta((char*) e, e->h);
			cm_AppendCommandSyncField(1, 1, (short) ((char*) e - cm_AttrDeltaBase + 8), &dead);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = e->h;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = gm_ClockTimestampNow;
			*(int*) (msg + 0x58) = e->h;
			cm_SendCopyEntityData(msg);
			return 0.0f;
		}
		cm_RequestChangeFloat(e->h, 0x1c, d);
		return res;
	}
}

/* --- gm_UpdateEntityPregnancy.c --- */
float gm_PregnancyAgeWeights[6] = {0.2400154f, 0.2222f, 0.125f, 0.05555f, 0.01385f};

int cm_RequestAllocSpieler(char, int, int, short, int, char, char, char);
int cm_GetCommandResult(int);

/* ADDRESS: GOLDTL 0x004ff490 */
/* ADDRESS: GOLDDETL 0x004eaea0 */
/* ADDRESS: GOLDDE 0x004fccc0 */
/* ADDRESS: GOLD 0x004fccc0 */
void gm_UpdateEntityPregnancy(char* entity)
{
	ENTITY_SLOT* ent;
	char* other;
	char* p;
	ENTITY_SLOT* e;
	int id;
	int handle;
	int count;
	int i;
	int extra;
	GAME_TIMESTAMP t;

	char pkt[0x114];
	float f;

	if ((unsigned char) entity[2] >= 10) {
		return;
	}
	if (entity[8] == 0) {
		return;
	}
	if (entity[9] != 1) {
		return;
	}
	if ((unsigned char) entity[0x1b1] > 0) {
		return;
	}
	if ((*(unsigned int*) (entity + 0x1c8)) & 0x40000) {
		return;
	}

	ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(unsigned int*) (entity + 0x5c));
	if (*(float*) (entity + 0x7c) > 1.0f) {
		cm_RequestChangeFloat(
			*(unsigned int*) (entity + 4),
			0x7c,
			gm_RandomFloat01() * -0.5f - *(float*) (entity + 0x7c)
		);
		gm_QueuedCommandCount++;
		if (ent == 0) {
			return;
		}

		t = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
		extra = 2;
		gm_AddTime((Time14*) &t, 8, 0, 0);

		other = 0;
		t.hour = gm_RandomMod(4) + 8;
		t.minute = 0;
		handle = *(int*) (entity + 0x170);
		if (handle != 0) {
			id = *(int*) (handle + 1);
		}
		else {
			id = -1;
		}
		if (ent->entity_state.c == 6 || ent->entity_state.c == 7) {
			count = 0;
			p = ((char*) ent) + 0x68;
			for (i = 0; i < 4; i++) {
				if (*(int*) p != -1) {
					count++;
				}
				p += 4;
			}
			if (count == 0) {
				extra = (unsigned char) ent->gender.c;
			}
			if (ent->current_building.s32 != 0) {
				id = *(int*) (ent->current_building.s32 + 1);
			}
			else if (handle != 0) {
				id = *(int*) (handle + 1);
			}
			else {
				id = -1;
			}
			other = (char*) ent;
		}
		else if (entity[2] == 6 || entity[2] == 7) {
			count = 0;
			p = entity + 0x68;
			for (i = 0; i < 4; i++) {
				if (*(int*) p != -1) {
					count++;
				}
				p += 4;
			}
			if (count == 0) {
				extra = (unsigned char) entity[9];
			}
			if (handle != 0) {
				id = *(int*) (handle + 1);
			}
			else if (ent->current_building.s32 != 0) {
				id = *(int*) (ent->current_building.s32 + 1);
			}
			else {
				id = -1;
			}
			other = entity;
		}

		id = cm_RequestAllocSpieler(8, ent->entity_id.s32, *(int*) (entity + 4), 0, id, 0, 0, extra);
		while (cm_GetCommandStatus(id) == 0) {
			cm_StepCommandQueue();
		}
		if (cm_GetCommandStatus(id) == 2) {
			return;
		}
		handle = cm_GetCommandResult(id);
		if (other != 0) {
			int mode;

			mode = 0x12;
			memset(pkt, 0, 0x114);
			id = ((ENTITY_SLOT*) other)->entity_id.s32;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_18 = t.unit_0;
			((CM_CUTSCENE_PACKET_07*) pkt)->game_time_hour = *(int*) ((char*) &t + 4);
			((CM_CUTSCENE_PACKET_07*) pkt)->f_c = id;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_34 = id;
			id = *(int*) (handle + 4);
			((CM_CUTSCENE_PACKET_07*) pkt)->game_time_slice_dword = *(int*) ((char*) &t + 8);
			pkt[8] = 7;
			pkt[0x26] = 0xa0;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_14 = -1;
			pkt[0x30] = 2;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_38 = id;
			((CM_CUTSCENE_PACKET_07*) pkt)->game_time_tail_word.u16 = *(unsigned short*) ((char*) &t + 12);
			cm_BeginPacketFieldDelta((void*) handle, id);
			cm_AppendPacketFieldDelta(1, 1, 2, &mode);
			cm_RequestChangeAttribute();
			cm_EnqueueStagedPacket(pkt);
			gm_QueuedCommandCount++;
			return;
		}
	}

	if (ent != 0 && ent->health.c != 0 && *(unsigned short*) (entity + 0xa) <= 0x26) {
		count = 0;
		for (i = 3, p = entity + 0x68; i < 8; i++, p += 4) {
			if (*(int*) p != -1) {
				e = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) p);
				if (e->entity_state.c == 6 || e->entity_state.c == 7 || e->entity_state.c == 5) {
					return;
				}
				if (e->entity_state.c != 0xf) {
					count++;
				}
			}
		}
		if (count == 4) {
			return;
		}
		if (ent->entity_state.c == 6 || ent->entity_state.c == 7) {
			extra = 0;
			for (i = 3, p = ((char*) ent) + 0x68; i < 8; i++, p += 4) {
				if (*(int*) p != -1) {
					e = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) p);
					if (e->entity_state.c == 6 || e->entity_state.c == 7 || e->entity_state.c == 5) {
						return;
					}
					if (e->entity_state.c != 0xf) {
						extra++;
					}
				}
			}
			if (extra == 5) {
				return;
			}
		}
		f = (gm_RandomFloat01() + 1.0f) * gm_PregnancyAgeWeights[count];
		cm_RequestChangeFloat(*(unsigned int*) (entity + 4), 0x7c, f);
		gm_QueuedCommandCount++;
		return;
	}
}

/* --- gm_IsEntityOrphaned.c --- */
typedef struct {
	unsigned short id;
	unsigned char x2;
	char pad3;
	int x4;
	char pad8[0x54];
	int x5c;
	int x60;
	int x64;
	int x68[5];
	char pad7c[0x1a0];
} Ent21c;
/* SIZE 0x21c */

/* ADDRESS: GOLDTL 0x004ff860 */
/* ADDRESS: GOLDDETL 0x004eb270 */
/* ADDRESS: GOLDDE 0x004fd090 */
/* ADDRESS: GOLD 0x004fd090 */
int gm_IsEntityOrphaned(unsigned char* p)
{
	int id;
	int i;
	int j;
	int found;
	int cnt;

	if (p[2] == 6 || p[2] == 7) {
		return 0;
	}
	id = *(int*) (p + 4);
	for (i = 0; i < 768; i++) {
		found = 0;
		cnt = 0;
		if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x4 != id &&
			(((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x2 == 6 ||
			 ((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x2 == 7)) {
			if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x5c == id ||
				((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x60 == id ||
				((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x64 == id) {
				return 0;
			}
			for (j = 0; j < 5; j++) {
				if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x68[j] == id) {
					found |= 1;
					cnt++;
				}
				else if (((Ent21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].x68[j] != -1) {
					cnt++;
				}
			}
			if (found && cnt < 5) {
				return 0;
			}
		}
	}
	return 1;
}

/* --- gm_MaintainNpcPopulation.c --- */
int gm_GetRangeStatId(int, int);
int gm_IsNpcEntityState(char*);

/* ADDRESS: GOLDTL 0x004ff8f0 */
/* ADDRESS: GOLDDETL 0x004eb300 */
/* ADDRESS: GOLDDE 0x004fd120 */
/* ADDRESS: GOLD 0x004fd120 */
void gm_MaintainNpcPopulation(void)
{
	unsigned char* s;
	int p;
	int q;
	unsigned char* e;
	unsigned char fifteen;
	int active;
	int count;
	int top;
	int passes;
	int handle;
	int val;
	int pair[2];
	int i;

	count = 0;
	top = 0;
	active = 0;
	s = spiel_ActorSlots.gm_EntitySlotTable;
	do {
		if (*(unsigned short*) s != 0xffff && s[8]) {
			active++;
		}
		s += 0x21c;
	} while ((int) s < (int) spiel_ActorSlots.g_entity_base);
	s = spiel_ActorSlots.gm_EntitySlotTable + 2;
	do {
		e = s - 2;
		if (*(unsigned short*) e == 0xffff || !e[8] || e[2] != 3) {
			goto cont2;
		}
		if (*(unsigned short*) (e + 10) < ((gm_RandomMod(4) & 0xffff) + 0x2c) && (float) active < 0x300 * 0.85f) {
			goto cont2;
		}
		if (!e[0x166] && !e[0x168] && !e[0x169] && gm_IsEntityOrphaned(e)) {
			val = (-(*(float*) (e + 0x1c) + 1.0f));
			gm_ApplyEntityHealthDelta(*(unsigned short*) e, val);
			active--;
		}
	cont2:
		s += 0x21c;
	} while ((int) s < (int) ((unsigned char*) ((char*) spiel_ActorSlots.g_entity_base + 0x2)));
	fifteen = 0x0f;
	s = spiel_ActorSlots.gm_EntitySlotTable + 2;
	do {
		e = s - 2;
		if (*(unsigned short*) e == 0xffff || e[8] <= 1) {
			goto cont3;
		}
		if ((float) active > 0x300 * 0.85f) {
			if (e[2] == 8) {
				p = (int) gm_LookupEntityRecordById(*(int*) (e + 0x60));
				q = (int) gm_LookupEntityRecordById(*(int*) (e + 0x64));
				if ((!p || *(unsigned char*) ((char*) p + 2) == fifteen) &&
					(!q || *(unsigned char*) ((char*) q + 2) == fifteen)) {
					if (gm_IsEntityOrphaned(e)) {
						val = (-(*(float*) (e + 0x1c) + 1.0f));
						gm_ApplyEntityHealthDelta(*(unsigned short*) e, val);
						active--;
					}
					goto cont3;
				}
			}
		}
		if (e[2] == 8 && !gm_CheckEntityAgeLimit(*(short*) e)) {
			p = (int) gm_LookupEntityRecordById(*(int*) (e + 0x60));
			q = (int) gm_LookupEntityRecordById(*(int*) (e + 0x64));
			if ((p && *(unsigned char*) ((char*) p + 2) != fifteen) ||
				(q && *(unsigned char*) ((char*) q + 2) != fifteen)) {
				goto cont3;
			}
			pair[1] = 3;
			pair[0] = 2;
			cm_BeginPacketFieldDelta((char*) e, *(int*) (e + 4));
			p = (int) (s - 2);
			cm_AppendCommandSyncField(1, 1, (short) (p - (int) cm_AttrDeltaBase + 2), (char*) &pair[1]);
			if (e[0xd] < 2) {
				cm_AppendCommandSyncField(1, 1, (short) (p - (int) cm_AttrDeltaBase + 0xd), (char*) &pair[0]);
			}
			cm_SendSetAttribute();
			cm_RequestTransferCurrencyNoKill(
				*(int*) (e + 4),
				-1,
				gm_ActiveTownIndex,
				((gm_RandomMod(0x800) & 0xffff) + 0x800) * pair[0] * 0x20
			);
			count++;
			goto cont3;
		}
		if (gm_IsNpcEntityState((char*) e)) {
			count++;
			if (*(int*) (e + 0x1f0)) {
				top++;
			}
		}
	cont3:
		s += 0x21c;
	} while ((int) s < (int) ((unsigned char*) ((char*) spiel_ActorSlots.g_entity_base + 0x2)));
	if (top < 6 && !(unsigned short) gm_RandomMod(4)) {
		handle = cm_RequestAllocSpieler(0x10, -1, -1, gm_RandomMod(4) + 0x10, -1, 0, 0, 0);
		while (handle != -1 && !cm_GetCommandStatus(handle)) {
			cm_StepCommandQueue();
		}
		if (cm_GetCommandStatus(handle) == 1) {
			count++;
			handle = cm_GetCommandResult(handle);
			val = ((gm_RandomMod(0x2000) & 0xffff) + 10000) * 0x40;
			cm_RequestTransferCurrencyNoKill(*(int*) (handle + 4), -1, gm_ActiveTownIndex, val);
		}
	}
	if (!((float) active > 0x300 * 0.85f)) {
		if (count < 30) {
			val = (0x28 - count) / 2;
		}
		else if (count < 0x28) {
			val = (gm_RandomMod(2) & 0xffff) + 1;
		}
		else {
			val = 0;
		}
		for (i = 0; i < val; i++) {
			handle = cm_RequestAllocSpieler(
				3,
				-1,
				-1,
				0x14,
				-1,
				gm_GetRangeStatId((gm_RandomMod(0xc) & 0xffff) + 1, (gm_RandomMod(2) & 0xffff) + 1),
				0,
				2
			);
			while (handle != -1 && !cm_GetCommandStatus(handle)) {
				cm_StepCommandQueue();
			}
			if (cm_GetCommandStatus(handle) == 1) {
				pair[1] = (gm_RandomMod(0xc) & 0xffff) + 10;
				handle = cm_GetCommandResult(handle);
				passes = gm_RandomMod(0x400);
				cm_RequestTransferCurrencyNoKill(
					*(int*) (handle + 4),
					-1,
					gm_ActiveTownIndex,
					((passes & 0xffff) + 0x400) * 0x40
				);
				cm_BeginPacketFieldDelta((char*) handle, *(int*) (handle + 4));
				cm_AppendCommandSyncField(1, 1, (short) (handle - (int) cm_AttrDeltaBase + 0x167), (char*) &pair[1]);
				cm_SendSetAttribute();
			}
		}
	}
}
#endif

/* Searches for matching parent entities by type and creates
 * family tree linkages. Used in citizen creation to find
 * compatible parents for stat inheritance. */
#if defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
#define SIM_PARENT_AGE_OK(a, b) !(a < b) /* NOLINT(bugprone-macro-parentheses) */
#else
#define SIM_PARENT_AGE_OK(a, b) a >= b
#endif
/* ADDRESS: SERVERDE 0x10013c60 */
unsigned short sim_FindAndMatchParents(unsigned int param)
{
	int weights[6];
	unsigned int off;
	unsigned int rnd;
	unsigned int count;
	unsigned short parentA;
	unsigned short parentB;
	int slot_limit;
	int attempt = 0;
	int child_index;
	float candidate_age_a;
	float candidate_age_b;
	weights[0] = 0x60;
	weights[1] = 0x4b;
	weights[2] = 0x28;
	weights[3] = 0x17;
	weights[4] = 9;
	weights[5] = 0;
	slot_limit = 0x300;
	for (; attempt < 0x10; attempt++) {
		rnd = gm_RandomMod(slot_limit);
		parentA = rnd;
		off = (((rnd) & 0xffff) * 0x21c);
		if (*(unsigned short*) &spiel_ActorSlots.gm_EntitySlotTable[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_a = (float) *(unsigned short*) &spiel_ActorSlots.gm_EntitySlotTable[off + 0xa];
		if (spiel_ActorSlots.gm_EntitySlotTable[off + 0x2] < 6 &&
			SIM_PARENT_AGE_OK(candidate_age_a, *(float*) &spiel_ActorSlots.gm_EntitySlotTable[off + 0x20]) &&
			spiel_ActorSlots.gm_EntitySlotTable[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if (((int*) &spiel_ActorSlots.gm_EntitySlotTable[off + 0x68])[child_index] != -1) {
					count++;
				}
			}
			if ((int) ((gm_RandomMod(0x100) & 0xffff) + 1) < weights[count]) {
				goto done1;
			}
		}
		else {
			parentA = 0xffff;
		}
	}
done1:
	if (parentA == 0xffff) {
		return 0;
	}
	for (attempt = 0; attempt < 0x10; attempt++) {
		rnd = gm_RandomMod(slot_limit);
		parentB = rnd;
		off = (((rnd) & 0xffff) * 0x21c);
		if (*(unsigned short*) &spiel_ActorSlots.gm_EntitySlotTable[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_b = (float) *(unsigned short*) &spiel_ActorSlots.gm_EntitySlotTable[off + 0xa];
		if (spiel_ActorSlots.gm_EntitySlotTable[off + 0x2] < 6 &&
			SIM_PARENT_AGE_OK(candidate_age_b, *(float*) &spiel_ActorSlots.gm_EntitySlotTable[off + 0x20]) &&
			spiel_ActorSlots.gm_EntitySlotTable[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if (((int*) &spiel_ActorSlots.gm_EntitySlotTable[off + 0x68])[child_index] != -1) {
					count++;
				}
			}
			if ((int) ((gm_RandomMod(0x100) & 0xffff) + 1) < weights[count]) {
				goto done2;
			}
		}
		else {
			parentB = 0xffff;
		}
	}
done2:
	if (parentB == 0xffff) {
		return 0;
	}
	return (unsigned short) gm_AllocSpieler(
		0,
		*(int*) &spiel_ActorSlots.gm_EntitySlotTable[(((parentA) & 0xffff) * 0x21c) + 0x4],
		*(int*) &spiel_ActorSlots.gm_EntitySlotTable[(((parentB) & 0xffff) * 0x21c) + 0x4],
		(int) param,
		0,
		0,
		0,
		2
	);
}
#else
/* The T&L build of sim_FindAndMatchParents (SERVER 0x100151e0). The
 * Processor Pack code generator needs the weight test spelled as
 * !(f < w) to emit the reference's test ah,5 / jnp. */
/* ADDRESS: GOLDTL 0x004ffd90 */
/* ADDRESS: GOLD 0x004fd5c0 */
/* ADDRESS: GOLDDETL 0x004eb7a0 */
/* ADDRESS: GOLDDE 0x004fd5c0 */
unsigned short sim_FindAndMatchParents(unsigned int param)
{
	int weights[6];
	unsigned int off;
	unsigned int count;
	unsigned short parentA;
	unsigned short parentB;
	int slot_limit;
	int attempt = 0;
	int child_index;
	float candidate_age_a;
	float candidate_age_b;

	weights[0] = 0x60;
	weights[1] = 0x4b;
	weights[2] = 0x28;
	weights[3] = 0x17;
	weights[4] = 9;
	weights[5] = 0;
	slot_limit = 0x300;
	for (; attempt < 0x10; attempt++) {
		parentA = gm_RandomMod((unsigned short) slot_limit);
		off = (unsigned int) parentA * 0x21c;
		if (*(unsigned short*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_a =
			(float) *(unsigned short*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0xa];
		if (((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x2] < 6 &&
			!(candidate_age_a <
			  *(float*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x20]) &&
			((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if ((
						(int*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x68]
					)[child_index] != -1) {
					count++;
				}
			}
			if ((int) (gm_RandomMod(0x100) + 1) < weights[count]) {
				goto done1;
			}
		}
		else {
			parentA = 0xffff;
		}
	}
done1:
	if (parentA == 0xffff) {
		return 0;
	}

	for (attempt = 0; attempt < 0x10; attempt++) {
		parentB = gm_RandomMod((unsigned short) slot_limit);
		off = (unsigned int) parentB * 0x21c;
		if (*(unsigned short*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off] == 0xffff) {
			slot_limit = slot_limit * 3 / 4;
			continue;
		}
		candidate_age_b =
			(float) *(unsigned short*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0xa];
		if (((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x2] < 6 &&
			!(candidate_age_b <
			  *(float*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x20]) &&
			((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x8] != 0) {
			count = 0;
			for (child_index = 0; child_index < 5; child_index++) {
				if ((
						(int*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[off + 0x68]
					)[child_index] != -1) {
					count++;
				}
			}
			if ((int) (gm_RandomMod(0x100) + 1) < weights[count]) {
				goto done2;
			}
		}
		else {
			parentB = 0xffff;
		}
	}
done2:
	if (parentB == 0xffff) {
		return 0;
	}

	return (unsigned short) gm_AllocClientSpieler(
		0,
		*(int*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(((parentA) & 0xffff) * 0x21c) + 0x4],
		*(int*) &((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[(((parentB) & 0xffff) * 0x21c) + 0x4],
		(int) param,
		0,
		0,
		0,
		2
	);
}

/* Client-only: whether an entity is younger than its adult age (discarded). */
#endif

#if defined(REBREW_SERVER)
int sim_IsUnderage(int slot)
{
	unsigned int i;

	i = (unsigned int) slot & 0xffff;
	return *(unsigned short*) (spiel_ActorSlots.gm_EntitySlotTable + 0xa + i * 0x21c) <
		   *(float*) (spiel_ActorSlots.gm_EntitySlotTable + 0x20 + i * 0x21c);
}
#else
/* ADDRESS: GOLD 0x004fd7e0 */
/* ADDRESS: GOLDTL 0x004fffb0 */
/* ADDRESS: GOLDDETL 0x004eb9c0 */
/* ADDRESS: GOLDDE 0x004fd7e0 */
int gm_CheckEntityAgeLimit(unsigned short index)
{
	unsigned short w;
	unsigned int slot;
	int v;

	slot = index;
	w = *(unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0xa) + slot * 540);
	v = w;
	return v < *(float*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x20) + slot * 540);
}

/* ADDRESS: GOLDTL 0x004ffff0 */
/* ADDRESS: GOLD 0x004fd820 */
/* ADDRESS: GOLDDETL 0x004eba00 */
/* ADDRESS: GOLDDE 0x004fd820 */
char* gm_FindAvailableResidence(int unused, int nearEntity)
{
	char* candidate_building;
	char* best;
	char* list[0x10];
	QUERY_LIMIT selected;
	float near_position[4];
	float building_position[4];
	float bestd;
	float distance;
	int count;

	best = 0;
	bestd = 1e8f;
	gm_GetBuildingSlotLimits(1, selected.word);
	candidate_building = gm_StartFilteredEntitySearch(1, 5, 1);
	if (candidate_building != 0) {
		do {
			QUERY_LIMIT current;

			gm_GetBuildingSlotLimits(*(unsigned char*) candidate_building, current.word);
			if ((unsigned short) *(unsigned char*) (candidate_building + 0x65) < (unsigned short) current.word[0] &&
				(*(unsigned char*) (candidate_building + 0x5a) & 1) == 0) {
				if (nearEntity != 0 && *(int*) (nearEntity + 0x61) != 0 && *(int*) (candidate_building + 0x61) != 0) {
					d3_TransformPoint(
						*(int*) (candidate_building + 0x61),
						*(int*) (candidate_building + 0x61) + 0x4c,
						building_position
					);
					d3_TransformPoint(*(int*) (nearEntity + 0x61), *(int*) (nearEntity + 0x61) + 0x4c, near_position);
					building_position[0] -= near_position[0];
					building_position[1] -= near_position[1];
					building_position[2] -= near_position[2];
					distance = sqrt(
						building_position[0] * building_position[0] + building_position[1] * building_position[1] +
						building_position[2] * building_position[2]
					);
					if (distance < bestd) {
						best = candidate_building;
						selected = current;
						bestd = distance;
					}
				}
				else if (best == 0) {
					best = candidate_building;
					selected = current;
				}
				else {
					if ((float) *(unsigned char*) (candidate_building + 0x65) / (float) (current.word[0] & 0xffff) <
						(float) *(unsigned char*) (best + 0x65) / (float) (selected.word[0] & 0xffff)) {
						best = candidate_building;
					}
				}
			}
			candidate_building = gm_FindNextFilteredEntity();
		} while (candidate_building != 0);
	}
	if (best == 0) {
		candidate_building = gm_StartFilteredEntitySearch(1, 5, 0x16);
		memset(list, 0, sizeof(list));
		count = 0;
		while (candidate_building != 0 && (*(unsigned char*) (candidate_building + 0x5a) & 1) == 0 && count < 0x10) {
			list[count] = candidate_building;
			candidate_building = gm_FindNextFilteredEntity();
			count++;
		}
		return list[gm_RandomMod((unsigned short) count) & 0xffff];
	}
	return best;
}
#endif

/* Updates entity priority/scheduling. Called during simulation
 * tick to adjust entity processing order based on game state. */

/* ADDRESS: GOLDDETL 0x004ebbf0 */
/* ADDRESS: SERVERDE 0x10013e80 */
/* ADDRESS: GOLDDE 0x004fda10 */
void sim_PriorityUpdate(char* ctx, char* entity)
{
	unsigned short tmp[4];
	char* old;

	gm_GetBuildingSlotLimits((unsigned char) entity[0], (int*) tmp);
	if ((unsigned short) (unsigned char) entity[0x65] < tmp[0]) {
		old = *(char**) (ctx + 0x170);
		if (old != 0) {
			if ((unsigned char) old[0x65] > 0) {
				old[0x65]--;
			}
		}
		*(char**) (ctx + 0x170) = entity;
		entity[0x65]++;
	}
}

#if defined(REBREW_SERVER)
/* Client-only: claims a free, adult resident of `kind` (or of `group`) that
 * gets on with `who`'s household (discarded). */
unsigned char* sim_ClaimResident(char* who, int kind, int group)
{
	int gm_GetRelationship(int a, int b);
	unsigned char* candidate;
	int slot_index;
	int class_code;

	if (kind != 0) {
		for (slot_index = 0; slot_index < 0x300; slot_index++) {
			candidate = spiel_ActorSlots.gm_EntitySlotTable + slot_index * 0x21c;
			if (*(unsigned short*) candidate != 0xffff && !(*(int*) (candidate + 0x1c8) & 0x2000) &&
				candidate[2] <= 1 && (candidate[0x165] == kind || candidate[0x165] == 0) &&
				*(int*) (candidate + 0x16c) == 0 &&
				(float) *(unsigned short*) (candidate + 0xa) >= *(float*) (candidate + 0x20) &&
				candidate[0x164] == group) {
				class_code = gm_EntityClassCheck(kind);
				if ((class_code == 2 || candidate[9] == class_code) &&
					(*(unsigned short*) (who + 0x27) == 0xffff ||
					 gm_GetRelationship(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
					goto found;
				}
			}
		}
		return 0;
	}
	if (group == 0) {
		return 0;
	}
	class_code = gm_IsInRange((unsigned char) group);
	for (slot_index = 0; slot_index < 0x300; slot_index++) {
		candidate = spiel_ActorSlots.gm_EntitySlotTable + slot_index * 0x21c;
		if (*(unsigned short*) candidate != 0xffff && !(*(int*) (candidate + 0x1c8) & 0x2000) && candidate[2] <= 1 &&
			candidate[0x164] == group && *(int*) (candidate + 0x16c) == 0 &&
			(class_code == 2 || candidate[9] == class_code) &&
			(*(unsigned short*) (who + 0x27) == 0xffff ||
			 gm_GetRelationship(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
			goto found;
		}
	}
	return 0;
found:
	candidate = spiel_ActorSlots.gm_EntitySlotTable + slot_index * 0x21c;
	*(int*) (candidate + 0x1c8) |= 0x2000;
	return candidate;
}
#else
/* ADDRESS: GOLDTL 0x00500240 */
/* ADDRESS: GOLD 0x004fda70 */
/* ADDRESS: GOLDDETL 0x004ebc50 */
/* ADDRESS: GOLDDE 0x004fda70 */
Obj* gm_FindAndReserveEntity(char* who, int kind, int group)
{
	int slot_index;
	int class_code;

	if (kind != 0) {
		for (slot_index = 0; slot_index < 768; slot_index++) {
			if (((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].id != 0xffff &&
				!(((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].flags & 0x2000) &&
				((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].type <= 1 &&
				(((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].kind == kind ||
				 ((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].kind == 0) &&
				((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].home == 0 &&
				(float) ((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].age >=
					((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].years &&
				((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].group == group) {
				class_code = gm_EntityClassCheck(kind);
				if ((class_code == 2 ||
					 ((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].cls == class_code) &&
					(*(unsigned short*) (who + 0x27) == 0xffff ||
					 gm_GetEntityRelation(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
					goto found;
				}
			}
		}
		return 0;
	}
	if (group == 0) {
		return 0;
	}
	class_code = gm_IsInRange((unsigned char) group);
	for (slot_index = 0; slot_index < 768; slot_index++) {
		if (((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].id != 0xffff &&
			!(((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].flags & 0x2000) &&
			((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].type <= 1 &&
			((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].group == group &&
			((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].home == 0 &&
			(class_code == 2 || ((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].cls == class_code) &&
			(*(unsigned short*) (who + 0x27) == 0xffff ||
			 gm_GetEntityRelation(*(unsigned short*) (who + 0x27), slot_index) > -30)) {
			goto found;
		}
	}
	return 0;
found:
	((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index].flags |= 0x2000;
	return &((Obj*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[slot_index];
}
#endif

/* Starts an entity query filtered by the type byte from arg1, which
 * selects iteration across buildings, citizens, or other entity
 * categories. */

/* ADDRESS: GOLDDETL 0x004ebdf0 */
/* ADDRESS: SERVERDE 0x10013ee0 */
/* ADDRESS: GOLDDE 0x004fdc10 */
unsigned short* sim_StartEntityQueryByType(unsigned char* entity)
{
	unsigned short* result = 0;
	unsigned char cls;
	unsigned char* base;
	unsigned char* slot;
	unsigned int idx;
	unsigned int off;

	/* The function returns the query handle, which produced the `xor eax,eax`
	 * that ten earlier probing rounds chased as a constant-0 argument. eax
	 * holds the fall-through return value 0, materialised before the dispatch;
	 * the cls==1 arm reuses that still-live register for its third argument
	 * (`push eax`) while the three later arms, whose eax was clobbered by the
	 * preceding call, push the literal. The extra live value across all four
	 * calls also forces the second callee-saved register (edi) the target
	 * saves. Nothing about the argument spelling was ever reachable; the
	 * signature was wrong.
	 *
	 * Prior rounds measured a ceiling of 18/145 on the void signature, and
	 * logged the zero argument as unreachable, an artefact of the missing
	 * return value. Also confirmed: the volatile record read gives the
	 * target's `lea` + `mov cl,[ecx]` pair where a plain read folds into a
	 * scaled `mov cl,[edi+ecx*4]`, and the table must be read as a plain
	 * pointer, not through a volatile alias, or `mov ecx,[esp+4]` sinks below
	 * `push edi`. */
	idx = entity[0];
	base = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) + idx;
	off = idx * 588;
	slot = base + off;
	cls = *(volatile unsigned char*) slot;
	if (cls == 1) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0x12);
	}
	else if (cls == 2) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0x13);
	}
	else if (cls == 0x1d) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0xfd);
	}
	else if (cls == 0x16) {
		result = gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0x120);
	}
	return result;
}

/* Client-only: the entity's service building, else the next market, mill or
 * tavern after the last one handed out (cursor kept at TL 0x773d64, the last
 * dword of the server's unnamed 0x10035410 block).  Discarded. */
#if defined(REBREW_SERVER)
char* sim_NextServiceBuilding(char* entity, int* id, int* sub)
{
	extern char g_gap_10035410[28];
	unsigned short* query;
	unsigned char* type;
	int cursor;
	int attempts_remaining;

	attempts_remaining = 0xff;
	if (*(char**) (entity + 0x170) != 0) {
		query = sim_StartEntityQueryByType(*(unsigned char**) (entity + 0x170));
		*sub = query != 0 ? *(int*) ((char*) query + 2) : -1;
		*id = *(int*) (*(char**) (entity + 0x170) + 1);
		return *(char**) (entity + 0x170);
	}
	cursor = *(int*) (g_gap_10035410 + 0x18);
	do {
		if (spiel_BuildingStateData.lpGebaeudeINST[cursor * 0xa9] != 0) {
			type = (unsigned char*) ((char*) gm_QueryBaseRegistry.lpGebaeudePROT) +
				   spiel_BuildingStateData.lpGebaeudeINST[cursor * 0xa9] * 0x24d;
			if (*type == 3 || *type == 0x16 || *type == 0xf) {
				*(int*) (g_gap_10035410 + 0x18) = cursor + 1;
				*sub = -1;
				*id = *(int*) (spiel_BuildingStateData.lpGebaeudeINST + cursor * 0xa9 + 1);
				return (char*) spiel_BuildingStateData.lpGebaeudeINST + cursor * 0xa9;
			}
		}
		cursor = (cursor + 1) % 0x100;
	} while (--attempts_remaining != 0);
	return 0;
}
#else
/* ADDRESS: GOLDTL 0x00500480 */
/* ADDRESS: GOLD 0x004fdcb0 */
/* ADDRESS: GOLDDETL 0x004ebe90 */
/* ADDRESS: GOLDDE 0x004fdcb0 */
char* gm_FindFallbackPublicBuilding(char* entity, int* id, int* sub)
{
	char* found_ent;
	int idx;
	int rem;
	char* proto;

	rem = 255;
	if (*(char**) (entity + 0x170) != 0) {
		found_ent = (char*) sim_StartEntityQueryByType(*(unsigned char**) (entity + 0x170));
		if (found_ent != 0) {
			*sub = *(int*) (found_ent + 2);
		}
		else {
			*sub = -1;
		}
		*id = *(int*) (*(char**) (entity + 0x170) + 1);
		return *(char**) (entity + 0x170);
	}
	idx = gm_HeadIconAllocCursor;
	{
		char* inst = (char*) spiel_BuildingStateData.lpGebaeudeINST;
		BUILDING_PROTOTYPE* prot = (BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT;

		do {
			if (inst[idx * 169] != 0) {
				proto = (char*) &prot[(unsigned char) inst[idx * 169]];
				if (*proto == 3 || *proto == 0x16 || *proto == 0xf) {
					gm_HeadIconAllocCursor = idx + 1;
					*sub = -1;
					*id = *(int*) (((char*) spiel_BuildingStateData.lpGebaeudeINST) + idx * 169 + 1);
					return ((char*) spiel_BuildingStateData.lpGebaeudeINST) + idx * 169;
				}
			}
			idx = (idx + 1) % 256;
		} while (--rem != 0);
	}
	return 0;
}
#endif

/* Creates a new citizen entity with initial stats generated
 * from parent entities. Allocates entity memory, assigns random
 * stats via gm_AllocSpieler, and links to home. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x10013f80 */
char* sim_CreateCitizen(
	char flags,
	unsigned int citizen_type,
	int initial_age,
	unsigned char occupation_code,
	unsigned char worker_role_id,
	unsigned short* workplace
)
{
	unsigned int new_entity_slot;

	(void) workplace;

	if ((flags & 1) != 0) {
		new_entity_slot = sim_FindAndMatchParents(initial_age) & 0xffff;
		if (new_entity_slot == 0xffff) {
			goto error;
		}
		if ((flags & 2) != 0) {
			((unsigned char*) spiel_ActorSlots.gm_EntitySlotTable + 0x165)[new_entity_slot * 0x21c] = worker_role_id;
			((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x164))[new_entity_slot * 0x21c] =
				occupation_code;
		}
	}
	else {
		new_entity_slot = gm_AllocSpieler(
							  citizen_type,
							  -1,
							  -1,
							  initial_age,
							  0,
							  (unsigned int) occupation_code,
							  (unsigned int) worker_role_id,
							  2
						  ) &
						  0xffff;
	}
	if (new_entity_slot == 0xffff) {
		goto error;
	}
	return spiel_ActorSlots.gm_EntitySlotTable + new_entity_slot * 0x21c;
error:
	LogMessageInternal(
		"D:\\Develop\\DieGildeAddOn\\game\\sim.c",
		0x127d,
		"sim_CreateCitizen(): could not alloc spieler",
		1
	);
	return (void*) 0;
}
#else
/* ADDRESS: GOLDTL 0x00500580 */
/* ADDRESS: GOLDDETL 0x004ebf90 */
/* ADDRESS: GOLD 0x004fddb0 */
/* ADDRESS: GOLDDE 0x004fddb0 */
char* sim_CreateCitizen(
	char flags,
	unsigned int citizen_type,
	int initial_age,
	unsigned char occupation_code,
	unsigned char worker_role_id,
	unsigned short* workplace
)
{
	int new_entity_slot;
	char* citizen_record;
	char* query_result;

	if (flags & 1) {
		new_entity_slot = sim_FindAndMatchParents(initial_age) & 0xffff;
		if (new_entity_slot != 0xffff && (flags & 2)) {
			*(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[new_entity_slot].active =
				(char) worker_role_id;
			*(char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[new_entity_slot]
				 .stat_category = (char) occupation_code;
		}
	}
	else {
		new_entity_slot =
			gm_AllocClientSpieler(citizen_type, -1, -1, initial_age, 0, occupation_code, worker_role_id, 2) & 0xffff;
	}
	if (new_entity_slot == 0xffff) {
		return 0;
	}
	citizen_record = ((char*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[new_entity_slot]);
	if (!(flags & 4)) {
		return citizen_record;
	}
	{
		if (workplace != 0) {
			query_result = (char*) sim_StartEntityQueryByType((unsigned char*) workplace);
			if (query_result != 0) {
				init_SpawnBuildingCharacter(
					*(int*) (citizen_record + 4),
					*(int*) ((char*) workplace + 1),
					*(int*) (query_result + 2),
					0,
					0
				);
			}
		}
	}
	return citizen_record;
}
#endif

#if defined(REBREW_SERVER)
/* Client-only: calls `visit` for every file below `dir` (discarded). */
void sim_WalkDirectory(char* dir, int arg, void (*visit)(char* path))
{
	struct SIM_FINDDATA {
		unsigned attrib;
		long time_create;
		long time_access;
		long time_write;
		unsigned long size;
		char name[260];
	};
	long _findfirst(const char* spec, struct SIM_FINDDATA* data);
	int _findnext(long handle, struct SIM_FINDDATA* data);
	int _findclose(long handle);
	char* strcpy(char* dst, const char* src);
	char* strcat(char* dst, const char* src);
	int strcmp(const char* a, const char* b);
	char path[0x100];
	struct SIM_FINDDATA fd;
	long h;

	strcpy(path, dir);
	strcat(path, "*");
	h = _findfirst(path, &fd);
	if (h == -1) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		LogMessageInternal(
			"D:\\Develop\\DieGildeAddOn\\game\\sim.c",
			__LINE__,
			"sim_WalkDirectory(): Can't open directory",
			1
		);
		return;
	}
	do {
		if (strcmp(fd.name, ".") != 0 && strcmp(fd.name, "..") != 0) {
			if (fd.attrib & 0x10) {
				strcpy(path, dir);
				strcat(path, fd.name);
				strcat(path, "\\");
				sim_WalkDirectory(path, arg, visit);
			}
			else {
				strcpy(path, dir);
				strcat(path, fd.name);
				if (visit != 0) {
					visit(path);
				}
			}
		}
	} while (_findnext(h, &fd) == 0);
	_findclose(h);
}
#else

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00500660 */
void sim_WalkDirectoryClient(char* dir, int arg, void (*visit)(char*))
{
	char path[0x100];
	struct _finddata_t fd;
	long h;

	strcpy(path, dir);
	strcat(path, "*");
	h = _findfirst(path, &fd);
	if (h == -1) {
		return;
	}
	do {
		if (strcmp(fd.name, ".") != 0 && strcmp(fd.name, "..") != 0) {
			if (fd.attrib & _A_SUBDIR) {
				strcpy(path, dir);
				strcat(path, fd.name);
				strcat(path, "\\");
				sim_WalkDirectoryClient(path, arg, visit);
			}
			else {
				strcpy(path, dir);
				strcat(path, fd.name);
				if (visit != 0) {
					visit(path);
				}
			}
		}
	} while (_findnext(h, &fd) == 0);
	_findclose(h);
}

/* ADDRESS: GOLDTL 0x005007f0 */
void sim_CountBmpFiles(char* path)
{
	if (strstr(path, ".BMP") != 0 || strstr(path, ".bmp") != 0) {
		gm_HeadIconCount++;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00500830 */
void sim_LoadBmpShape(char* path)
{
	int packed_dimensions;
	int surface;
	int sprite;
	char* extension;

	packed_dimensions = d2_ReadBmp24Dimensions(path);
	if (packed_dimensions == -1) {
		return;
	}
	surface = d2_LoadBmp24Surface(path);
	if (surface == 0) {
		return;
	}
	sprite = shp_CreateSpriteFromSurface(0, 0, packed_dimensions & 0xffff, packed_dimensions >> 16, surface, 0, 1);
	if (sprite != 0) {
		d2_AppendShapeToBank((Shape*) sprite, (Bank*) gm_ShapeBankIndex);
		m_FreeTracked((void*) sprite);
		strcpy(gm_HeadIconEntries + gm_HeadIconCount * 0x30, strrchr(path, '\\') + 1);
		extension = strrchr(gm_HeadIconEntries + gm_HeadIconCount * 0x30, '.');
		if (extension != 0) {
			*extension = 0;
		}
		gm_HeadIconCount++;
	}
	d2_ReleaseSurface(surface);
}
#endif

/* ADDRESS: GOLDTL 0x00500900 */
/* ADDRESS: GOLD 0x004fde90 */
/* ADDRESS: GOLDDETL 0x004ec070 */
/* ADDRESS: GOLDDE 0x004fde90 */
void init_LoadCharacterNames(void)
{
	char path[260];
	char line[260];
	FILE* file;

	SHP_KEY_COLOR.g = 0xff;
	SHP_KEY_COLOR.r = 0;
	SHP_KEY_COLOR.b = 0;
	gm_HeadIconCount = 0;
	sprintf(path, "%sCharacter_Names.dat", d2_PathTables.d2_ResourceBaseDir);
	file = fopen(path, "rb");
	if (file != 0) {
		do {
			fread(line, 0x80, 1, file);
			gm_HeadIconCount++;
		} while (!feof(file));
		fclose(file);
	}
	gm_HeadIconEntries = m_alloc(gm_HeadIconCount * 48, "tmp");
	gm_HeadIconCount = 0;
	file = fopen(path, "rb");
	if (file != 0) {
		do {
			fread(line, 0x80, 1, file);
			strcpy(gm_HeadIconEntries + gm_HeadIconCount++ * 48, line);
		} while (!feof(file));
		fclose(file);
	}
}
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00500a20 */
/* ADDRESS: GOLDDETL 0x004ec190 */
void gm_FreeHeadIconTable(void)
{
	if (*(int*) &gm_HeadIconEntries != 0) {
		m_FreeTracked((void*) *(int*) &gm_HeadIconEntries);
		*(int*) &gm_HeadIconEntries = 0;
	}
}
#else
/* ADDRESS: GOLD 0x004fdfb0 */
/* ADDRESS: GOLDDE 0x004fdfb0 */
void gm_FreeHeadIconTable(void)
{
	int h;
	h = *(int*) &gm_HeadIconEntries;
	if (h != 0) {
		m_FreeTracked((void*) h);
		*(int*) &gm_HeadIconEntries = 0;
	}
}
#endif
/* gm_SimCityStatsRecord fields. */
typedef struct {
	int count;
	int age_count[8];
	float over_age_pct;
	float health[8];
	float max_health[8];
} SIM_CITY_STATS;
/* SIZE 0x68 */

/* ADDRESS: GOLDTL 0x00500a40 */
/* ADDRESS: GOLD 0x004fdfd0 */
/* ADDRESS: GOLDDETL 0x004ec1b0 */
/* ADDRESS: GOLDDE 0x004fdfd0 */
void gm_CollectPopulationStats(void)
{
	char* entity_record;
	int slot_index;
	int idx;
	float* max_health_cursor;
	const int entityTableEnd = ((int) spiel_ActorSlots.g_entity_base);

	entity_record = ((char*) spiel_ActorSlots.gm_EntitySlotTable);
	memset(sim_Globals.gm_SimCityStatsRecord, 0, 0x68);
	slot_index = 0;
	do {
		if (*(unsigned short*) entity_record != 0xffff && *(unsigned char*) (entity_record + 8) > 0 &&
			*(unsigned char*) (entity_record + 2) < 0xa) {
			((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->count += 1;
			idx = (int) MAX(MIN(gm_GetEntityAge(slot_index) * 0.1f, 7.0f), 0.0f);
			((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->age_count[idx] += 1;
			if (gm_CheckEntityAgeLimit(slot_index) != 0) {
				((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->over_age_pct += 1.0f;
			}
			((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->health[idx] +=
				gm_GetEntityHealth((ENTITY_HEALTH_OBJ*) entity_record);
			((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->max_health[idx] +=
				gm_GetEntityMaxHealth((ENTITY_HEALTH_VIEW*) entity_record);
		}
		entity_record += 0x21c;
		slot_index++;
	} while ((int) entity_record < entityTableEnd);
	max_health_cursor = ((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->max_health;
	do {
		*(max_health_cursor - 8) = (*(max_health_cursor - 8) / *max_health_cursor) * 100.0f;
		*max_health_cursor = *max_health_cursor / (float) *(int*) ((char*) max_health_cursor - 0x44);
		max_health_cursor++;
	} while ((int) max_health_cursor < (int) (((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->max_health + 8));
	((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->over_age_pct =
		(((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->over_age_pct /
		 (float) ((SIM_CITY_STATS*) sim_Globals.gm_SimCityStatsRecord)->count) *
		100.0f;
}
#endif

/* Advance the packed game clock and carry elapsed time into the day count. */

#pragma pack(push, 1)
/* SIZE 0xe */
typedef struct {
	int day;             /* +0x00 */
	unsigned short hour; /* +0x04 */
	int minute;          /* +0x06 */
	int second;          /* +0x0a */
} SIM_CLOCK;
#pragma pack(pop)

#if defined(REBREW_SERVER) || defined(REBREW_GOLDDETL)
#pragma optimize("a", on)
/* ADDRESS: SERVERDE 0x10014020 */
void sim_AdvanceGameClock(SIM_CLOCK* clock, int hours_to_add, int minutes_to_add, int seconds_to_add)
{
	unsigned short* hour_field = &clock->hour;
	int hours;
	int day_carry;

	/* Each of the three carries takes its own argument: the target reads
	 * [esp+0x10] before `push esi` (seconds_to_add), [esp+0x10] after the push
	 * (minutes_to_add) and [esp+0xc] after it (hours_to_add).
	 *
	 * Three shapes are load-bearing for the byte match:
	 *   - `#pragma optimize("a", on)` (assume no aliasing) lets msvc6 hoist
	 *     the hour read above the minute store at 0x64, matching the target's
	 *     `xor esi,esi; mov si,[ecx+4]; mov [ecx+6],edx` order.  Without it
	 *     the two are transposed and the body scores 187/197.
	 *   - Both base-60 carries are written without temporaries: each
	 *     sum appears twice, once under `/ 60` and once under `% 60`, and
	 *     msvc6 CSEs the pair into one imul/idiv chain.  Naming a sum in a
	 *     local costs 5 bytes (192 against the 197-byte target).
	 *   - Both `hours < 0` and the fallthrough exit through one tail store
	 *     to hour.  With a `return` inside the branch and a duplicated store,
	 *     loop 2's `mov [ecx],esi` schedules ahead of `dec edx` (194/197);
	 *     merged, the store sinks below the decrement as the target has it.
	 *
	 * `hours += *(volatile int*) &hours_to_add` is required: read plain, msvc6
	 * folds the load into `add esi,[esp+0xc]` and the tail loses 76 bytes.
	 * `hour_field`, a plain `unsigned short*` alias of hour, gives the target's
	 * `xor esi,esi` + `mov si,word[ecx+4]`; a volatile ushort read emits a
	 * 6-byte `and esi,0xffff` instead. */
#if defined(REBREW_SERVERDE)
	clock->minute = clock->minute + (seconds_to_add + clock->second) / 60;
	clock->second = (seconds_to_add + clock->second) % 60;
	clock->hour = (unsigned short) (clock->hour + (minutes_to_add + clock->minute) / 60);
	hours = *hour_field;
	clock->minute = (minutes_to_add + clock->minute) % 60;
	hours += *(volatile int*) &hours_to_add;
	while (hours >= 24) {
		clock->day++;
		hours -= 24;
	}
	if (hours < 0) {
		int previous_day = *(volatile int*) &clock->day;
		unsigned int day_borrow = (unsigned int) (-1 - hours) / 24 + 1;
		clock->day = previous_day - day_borrow;
		hours += day_borrow * 24;
	}
	clock->hour = (unsigned short) hours;
#else
	clock->minute = clock->minute + (seconds_to_add + clock->second) / 60;
	clock->second = (seconds_to_add + clock->second) % 60;
	clock->hour = (unsigned short) (clock->hour + (minutes_to_add + clock->minute) / 60);
	clock->minute = (minutes_to_add + clock->minute) % 60;
	hours = *hour_field;
	hours += *(volatile int*) &hours_to_add;
	if (hours >= 24) {
		day_carry = (unsigned int) hours / 24;
		hours = hours - day_carry * 24;
		do {
			clock->day++;
		} while (--day_carry != 0);
	}
	if (hours < 0) {
		day_carry = (unsigned int) (23 - hours) / 24;
		hours = hours + day_carry * 24;
		do {
			clock->day--;
		} while (--day_carry != 0);
	}
	clock->hour = (unsigned short) hours;
#endif
}
#pragma optimize("", on)
#endif

/* Stores the target, type, and field values of the
 * entity query for later use by the query
 * dispatcher. */

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100140c0 */
void sim_SetSyncParams(int target, unsigned char hour, unsigned int minute, unsigned int second)
{
	*(unsigned int*) (target + 10) = second & 0xff;
	*(unsigned short*) (target + 4) = (unsigned short) hour;
	*(unsigned int*) (target + 6) = minute & 0xff;
}
#endif
