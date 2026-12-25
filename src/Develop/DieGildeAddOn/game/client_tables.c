#include "Develop/Units/Msx/id_group.h"
#include "character_stat_record.h"
#include "client_game_tables.h"
#include "client_table_names.h"
#include "gm_mission_spec.h"
#include "head_set.h"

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

/* Keep the byte modifiers readable while initializing the three-word ABI view. */
#define STAT_RECORD(a, b, c, d, e, f)                                                                                  \
	{                                                                                                                  \
		{                                                                                                              \
			(short) ((a) | ((b) << 8)), (short) ((c) | ((d) << 8)), (short) ((e) | ((f) << 8))                         \
		}                                                                                                              \
	}

/* ADDRESS: GOLDTL 0x00699398 */
/* ADDRESS: GOLD 0x0061a668 */
/* ADDRESS: GOLDDETL 0x00643918 */
CharacterStatRecord gm_CharacterStatRecords[95] = {
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00), STAT_RECORD(0x69, 0x69, 0xe7, 0xe7, 0x69, 0x04),
	STAT_RECORD(0x3f, 0x3f, 0xbd, 0xbd, 0x3f, 0x03), STAT_RECORD(0x3f, 0x3f, 0x7e, 0x7e, 0x2a, 0x02),
	STAT_RECORD(0x3f, 0x2a, 0x54, 0x54, 0x15, 0x02), STAT_RECORD(0x3f, 0x15, 0x54, 0x54, 0x15, 0x01),
	STAT_RECORD(0x2a, 0x15, 0x54, 0x54, 0x15, 0x01), STAT_RECORD(0x93, 0x69, 0x93, 0x69, 0xbd, 0x04),
	STAT_RECORD(0x69, 0x3f, 0x69, 0x3f, 0x93, 0x03), STAT_RECORD(0x69, 0x2a, 0x54, 0x3f, 0x69, 0x02),
	STAT_RECORD(0x69, 0x15, 0x3f, 0x2a, 0x3f, 0x02), STAT_RECORD(0x69, 0x15, 0x3f, 0x15, 0x3f, 0x01),
	STAT_RECORD(0x54, 0x15, 0x3f, 0x15, 0x3f, 0x01), STAT_RECORD(0x69, 0x7e, 0x93, 0x69, 0xd2, 0x04),
	STAT_RECORD(0x3f, 0x54, 0x69, 0x3f, 0xa8, 0x03), STAT_RECORD(0x3f, 0x3f, 0x54, 0x3f, 0x7e, 0x02),
	STAT_RECORD(0x3f, 0x3f, 0x3f, 0x15, 0x54, 0x02), STAT_RECORD(0x2a, 0x3f, 0x3f, 0x15, 0x54, 0x01),
	STAT_RECORD(0x15, 0x3f, 0x3f, 0x15, 0x54, 0x01), STAT_RECORD(0xd2, 0xa8, 0x69, 0x69, 0x69, 0x04),
	STAT_RECORD(0xa8, 0x7e, 0x3f, 0x3f, 0x3f, 0x03), STAT_RECORD(0x7e, 0x69, 0x3f, 0x2a, 0x3f, 0x02),
	STAT_RECORD(0x54, 0x54, 0x3f, 0x15, 0x2a, 0x02), STAT_RECORD(0x54, 0x54, 0x3f, 0x15, 0x15, 0x01),
	STAT_RECORD(0x54, 0x54, 0x2a, 0x15, 0x15, 0x01), STAT_RECORD(0xe7, 0x69, 0x69, 0x69, 0x93, 0x04),
	STAT_RECORD(0xbd, 0x3f, 0x3f, 0x3f, 0x69, 0x03), STAT_RECORD(0x93, 0x3f, 0x3f, 0x2a, 0x54, 0x02),
	STAT_RECORD(0x7e, 0x15, 0x2a, 0x2a, 0x3f, 0x02), STAT_RECORD(0x7e, 0x15, 0x2a, 0x2a, 0x2a, 0x01),
	STAT_RECORD(0x69, 0x15, 0x2a, 0x2a, 0x2a, 0x01), STAT_RECORD(0x54, 0x69, 0x3f, 0x54, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x69, 0x3f, 0x54, 0x2a, 0x02), STAT_RECORD(0x54, 0x69, 0x3f, 0x54, 0x2a, 0x02),
	STAT_RECORD(0xa8, 0xbd, 0x69, 0x69, 0x7e, 0x04), STAT_RECORD(0x7e, 0x93, 0x3f, 0x3f, 0x54, 0x03),
	STAT_RECORD(0x69, 0x69, 0x3f, 0x3f, 0x3f, 0x02), STAT_RECORD(0x54, 0x69, 0x2a, 0x15, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x2a, 0x01), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x69, 0x69, 0xa8, 0xd2, 0x69, 0x04), STAT_RECORD(0x3f, 0x3f, 0x7e, 0xa8, 0x3f, 0x03),
	STAT_RECORD(0x3f, 0x3f, 0x69, 0x7e, 0x2a, 0x02), STAT_RECORD(0x2a, 0x15, 0x54, 0x7e, 0x15, 0x02),
	STAT_RECORD(0x2a, 0x15, 0x54, 0x69, 0x15, 0x01), STAT_RECORD(0x2a, 0x15, 0x54, 0x54, 0x15, 0x01),
	STAT_RECORD(0xa8, 0xd2, 0x69, 0x69, 0x69, 0x04), STAT_RECORD(0x7e, 0xa8, 0x3f, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x69, 0x7e, 0x3f, 0x3f, 0x2a, 0x02), STAT_RECORD(0x54, 0x7e, 0x2a, 0x15, 0x15, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x15, 0x15, 0x15, 0x01), STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0x69, 0x69, 0xa8, 0xd2, 0x69, 0x04), STAT_RECORD(0x3f, 0x3f, 0x7e, 0xa8, 0x3f, 0x03),
	STAT_RECORD(0x3f, 0x3f, 0x69, 0x7e, 0x2a, 0x02), STAT_RECORD(0x3f, 0x15, 0x69, 0x54, 0x15, 0x02),
	STAT_RECORD(0x2a, 0x15, 0x69, 0x54, 0x15, 0x01), STAT_RECORD(0x2a, 0x15, 0x54, 0x54, 0x15, 0x01),
	STAT_RECORD(0xa8, 0xd2, 0x69, 0x69, 0x69, 0x04), STAT_RECORD(0x7e, 0xa8, 0x3f, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x69, 0x7e, 0x3f, 0x3f, 0x2a, 0x02), STAT_RECORD(0x54, 0x7e, 0x2a, 0x15, 0x15, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x15, 0x15, 0x15, 0x01), STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0xa8, 0xd2, 0x69, 0x69, 0x69, 0x04), STAT_RECORD(0x7e, 0xa8, 0x3f, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x69, 0x7e, 0x3f, 0x3f, 0x2a, 0x02), STAT_RECORD(0x54, 0x7e, 0x2a, 0x15, 0x15, 0x02),
	STAT_RECORD(0x54, 0x7e, 0x15, 0x15, 0x15, 0x01), STAT_RECORD(0x54, 0x69, 0x15, 0x15, 0x15, 0x01),
	STAT_RECORD(0xbd, 0xa8, 0x69, 0x69, 0x7e, 0x04), STAT_RECORD(0x93, 0x7e, 0x3f, 0x3f, 0x54, 0x03),
	STAT_RECORD(0x69, 0x69, 0x3f, 0x2a, 0x54, 0x02), STAT_RECORD(0x54, 0x69, 0x2a, 0x15, 0x2a, 0x02),
	STAT_RECORD(0x54, 0x54, 0x2a, 0x15, 0x2a, 0x01), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x93, 0x93, 0xbd, 0x69, 0x69, 0x04), STAT_RECORD(0x69, 0x69, 0x93, 0x3f, 0x3f, 0x03),
	STAT_RECORD(0x54, 0x54, 0x69, 0x2a, 0x3f, 0x02), STAT_RECORD(0x3f, 0x54, 0x54, 0x15, 0x15, 0x02),
	STAT_RECORD(0x3f, 0x3f, 0x54, 0x15, 0x15, 0x01), STAT_RECORD(0x3f, 0x3f, 0x54, 0x15, 0x15, 0x01),
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x01), STAT_RECORD(0xbd, 0x93, 0x93, 0x69, 0x69, 0x04),
	STAT_RECORD(0x93, 0x69, 0x69, 0x3f, 0x3f, 0x03), STAT_RECORD(0x69, 0x54, 0x54, 0x2a, 0x3f, 0x02),
	STAT_RECORD(0x54, 0x3f, 0x3f, 0x15, 0x15, 0x02), STAT_RECORD(0x54, 0x3f, 0x3f, 0x15, 0x15, 0x01),
	STAT_RECORD(0x54, 0x3f, 0x3f, 0x15, 0x15, 0x01), STAT_RECORD(0xa8, 0xbd, 0x69, 0x69, 0x7e, 0x04),
	STAT_RECORD(0x7e, 0x93, 0x3f, 0x3f, 0x54, 0x03), STAT_RECORD(0x69, 0x69, 0x3f, 0x2a, 0x54, 0x02),
	STAT_RECORD(0x69, 0x54, 0x2a, 0x15, 0x2a, 0x02), STAT_RECORD(0x54, 0x54, 0x2a, 0x15, 0x2a, 0x01),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x01),
};

/* ADDRESS: GOLDTL 0x006995d8 */
/* ADDRESS: GOLD 0x0061a8a8 */
/* ADDRESS: GOLDDETL 0x00643b58 */
CharacterStatRecord gm_CategoryStatTemplates[35] = {
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00), STAT_RECORD(0x2a, 0x00, 0x7e, 0x7e, 0x15, 0x00),
	STAT_RECORD(0x15, 0x00, 0x54, 0x54, 0x00, 0x00), STAT_RECORD(0x54, 0x54, 0x00, 0x00, 0x54, 0x00),
	STAT_RECORD(0x15, 0x2a, 0x00, 0x00, 0x2a, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x2a, 0x00, 0x7e, 0x7e, 0x15, 0x00),
	STAT_RECORD(0x15, 0x00, 0x54, 0x54, 0x00, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x2a, 0x00, 0x7e, 0x7e, 0x15, 0x00),
	STAT_RECORD(0x15, 0x00, 0x54, 0x54, 0x00, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00), STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00), STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00), STAT_RECORD(0x2a, 0x2a, 0x00, 0x00, 0x15, 0x00),
	STAT_RECORD(0x54, 0x54, 0x15, 0x15, 0x2a, 0x00), STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
	STAT_RECORD(0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
};

#undef STAT_RECORD

/* Groschen per unit of the currency objects, object type 61 first. */
/* ADDRESS: GOLDTL 0x006996b0 */
/* ADDRESS: GOLD 0x0061a980 */
/* ADDRESS: GOLDDETL 0x00643c30 */
int gm_CurrencyUnitValues[16] = {32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32};

/* ADDRESS: GOLDTL 0x0067fcb8 */
/* ADDRESS: GOLD 0x00601050 */
/* ADDRESS: GOLDDETL 0x0062a308 */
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
/* ADDRESS: GOLDDETL 0x0062a9c8 */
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

/* ADDRESS: GOLDTL 0x006960a8 */
/* ADDRESS: GOLD 0x00617378 */
/* ADDRESS: GOLDDETL 0x00640628 */
HEAD_SET gm_SpyHeadSets[3] = {
	{0, "spion_MEDIUM", {255, 255, 255, 255}},
	{0, "spion2_MEDIUM", {255, 255, 255, 255}},
	{0, "spion2_MEDIUM", {255, 255, 255, 255}},
};

/* ADDRESS: GOLDTL 0x00696540 */
/* ADDRESS: GOLD 0x00617810 */
/* ADDRESS: GOLDDETL 0x00640ac0 */
float gm_BuildingOpenHours[4] = {
	8.0f,
	7.0f,
	8.0f,
	9.0f,
};

/* ADDRESS: GOLDTL 0x00696550 */
/* ADDRESS: GOLD 0x00617820 */
/* ADDRESS: GOLDDETL 0x00640ad0 */
float gm_BuildingCloseHours[4] = {
	20.0f,
	21.0f,
	20.0f,
	19.0f,
};

/* ADDRESS: GOLDTL 0x00696560 */
/* ADDRESS: GOLD 0x00617830 */
/* ADDRESS: GOLDDETL 0x00640ae0 */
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
/* ADDRESS: GOLDDETL 0x0064ca60 */
CameraPreset d3_CameraPosPresets[3] = {
	{1200.0f, -0.9f},
	{650.0f, -0.4712389f},
	{190.0f, -0.10471976f},
};

/* ADDRESS: GOLDTL 0x006a2540 */
/* ADDRESS: GOLD 0x006237f0 */
/* ADDRESS: GOLDDETL 0x0064ca78 */
CameraPreset d3_CameraDirPresets[3] = {
	{1200.0f, -0.9f},
	{1800.0f, -1.0821041f},
	{2400.0f, -1.0471976f},
};
