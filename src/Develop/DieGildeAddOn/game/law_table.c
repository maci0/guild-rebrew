#include "Develop/DieGildeAddOn/game/game_law_record.h"

typedef int (*GM_LAW_CHECK)(int actor, int kind, int* out);

int ai_EvaluateLaw0x00(char*, int, int*);
int ai_EvaluateLaw0x01(char*, int, int*);
int ai_EvaluateConfessionLaw(char*, int, int*);
int ai_EvaluateLaw0x03(char*, int, int*);
int ai_EvaluateLaw0x04(char*, int, int*);
int ai_EvaluateLaw0x05(void*, int, int*);
int ai_EvaluateBuildingCostLaw(char*, int, int*);
int ai_CheckLaw0x07(void*, int, int*);
int ai_EvaluateLaw0x08(char*, int, int*);
int ai_EvaluateLaw0x09(char*, int, int*);
int ai_EvaluateLaw0x0a(char*, int, int*);
int ai_EvaluateLaw0x0b(void*, int, int*);
int ai_EvaluateLaw0x0c(void*, int, int*);
int ai_EvaluateLaw0x0d(void*, int, int*);
int ai_EvaluateLaw0x0e(void*, int, int*);
int ai_EvalSteuernLaw0f(char*, char*, int*);
int ai_EvaluateLaw0x10(char*, int, int*);
int ai_EvaluateLaw0x11(char*, int, int*);
int ai_EvaluateLaw0x12(char*, int, int*);
int ai_EvalStrafrechtLaw13(char*, int, int*);
int ai_EvaluateLaw0x14(char*, int, int*);
int ai_CheckLaw0x15(char*, int, int*);
int ai_EvaluateLaw0x16(char*, int, int*);
int ai_EvalStrafrechtLaw17(char*, int, int*);
int ai_EvaluateLaw0x18(char*, int, int*);
int ai_EvalStrafrechtLaw19(char*, int, int*);
int ai_CheckLaw0x1a(char*, int, int*);
int ai_EvalStrafrechtLaw1b(char*, int, int*);
int ai_EvaluateLaw0x1c(char*, int, int*);

/* ADDRESS: GOLDTL 0x0068ff68 */
/* ADDRESS: GOLDDETL 0x0063a4e8 */
/* ADDRESS: GOLD 0x00611238 */
/* ADDRESS: GOLDDE 0x00611258 */
GM_LAW_ENTRY gm_LawEntries[29] = {
	/* ID, category, minimum, maximum, severity, initial count, comparison, value, kind, sub, crime or -1, check. */
	{0, 1, {0}, 0, 4, 0, 0, 1, {0}, 2, 0x18, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x00},
	{1, 2, {0}, 0, 1, 0, 0, 0, {0}, 0, 0x18, 2, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x01},
	{2, 3, {0}, 0, 2, 2, 6, 7, {0}, 0, 0x1a, 1, {0}, (GM_LAW_CHECK) ai_EvaluateConfessionLaw},
	{3, 2, {0}, 0, 1, 2, 6, 1, {0}, 0, 0x12, 1, {1}, (GM_LAW_CHECK) ai_EvaluateLaw0x03},
	{4, 2, {0}, 0, 1, 4, 10, 1, {0}, 0, 0x16, 1, {2}, (GM_LAW_CHECK) ai_EvaluateLaw0x04},
	{5, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x0e, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x05},
	{6, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x0a, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateBuildingCostLaw},
	{7, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x0b, 1, {-1}, (GM_LAW_CHECK) ai_CheckLaw0x07},
	{8, 2, {0}, 0, 1, 4, 0, 1, {0}, 0, 0x1b, 1, {3}, (GM_LAW_CHECK) ai_EvaluateLaw0x08},
	{9, 0, {0}, 8, 18, 0, 0, 0, {0}, 10, 0x0f, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x09},
	{10, 0, {0}, 6, 18, 0, 0, 0, {0}, 10, 0x0f, 2, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0a},
	{11, 0, {0}, 6, 10, 0, 0, 0, {0}, 8, 0x15, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0b},
	{12, 0, {0}, 5, 11, 0, 0, 0, {0}, 8, 0x0c, 1, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0c},
	{13, 0, {0}, 10, 25, 0, 0, 0, {0}, 16, 0x0e, 2, {-1}, (GM_LAW_CHECK) ai_EvaluateLaw0x0d},
	{14, 0, {0}, 10, 25, 3, 10, 5, {0}, 16, 0x10, 1, {4}, (GM_LAW_CHECK) ai_EvaluateLaw0x0e},
	{15, 1, {0}, 0, 4, 0, 0, 0, {0}, 2, 0x19, 1, {-1}, (GM_LAW_CHECK) ai_EvalSteuernLaw0f},
	{16, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x0d, 1, {5}, (GM_LAW_CHECK) ai_EvaluateLaw0x10},
	{17, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x19, 2, {6}, (GM_LAW_CHECK) ai_EvaluateLaw0x11},
	{18, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x12, 1, {7}, (GM_LAW_CHECK) ai_EvaluateLaw0x12},
	{19, 2, {0}, 0, 1, 3, 12, 1, {0}, 0, 0x13, 1, {8}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw13},
	{20, 2, {0}, 0, 1, 2, 12, 1, {0}, 0, 0x13, 2, {9}, (GM_LAW_CHECK) ai_EvaluateLaw0x14},
	{21, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x11, 1, {10}, (GM_LAW_CHECK) ai_CheckLaw0x15},
	{22, 2, {0}, 0, 1, 4, 12, 1, {0}, 1, 0x14, 1, {11}, (GM_LAW_CHECK) ai_EvaluateLaw0x16},
	{23, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x17, 1, {12}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw17},
	{24, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x16, 2, {13}, (GM_LAW_CHECK) ai_EvaluateLaw0x18},
	{25, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x17, 2, {14}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw19},
	{26, 2, {0}, 0, 1, 5, 12, 1, {0}, 1, 0x14, 2, {15}, (GM_LAW_CHECK) ai_CheckLaw0x1a},
	{27, 2, {0}, 0, 1, 5, 12, 1, {0}, 0, 0x1a, 2, {16}, (GM_LAW_CHECK) ai_EvalStrafrechtLaw1b},
	{28, 2, {0}, 0, 1, 5, 12, 1, {0}, 0, 0x1b, 2, {17}, (GM_LAW_CHECK) ai_EvaluateLaw0x1c},
};
