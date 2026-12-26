/* Game constants in their original readonly order. */

/* 0x100256a0 and 0x100256ac..0x100256c8 are ahm_ExAllocAlchemist's float
 * literal pool (alchemistry_logic.c); readers spell the literals and
 * common-data-order.txt places the __real@4 COMDATs between these
 * definitions. The 1000/8/4 floats are gv_ExAllocGraveyardWorker's literals
 * (friedhof_logic.c), placed the same way. The double zero and one labels
 * are literal COMDATs too,
 * shared by game and stock CRT readers. */

#if defined(REBREW_SERVER)
__declspec(selectany) const double gm_InitialExtraTraitBias = 2.0;

__declspec(selectany) const float gm_CharacterStatScale = 252.0f;

__declspec(selectany) const float g_const_neg_1_0 = -1.0f;
#endif

__declspec(selectany) const float g_const_0_0 = 0.0f;

#if defined(REBREW_SERVER)
__declspec(selectany) const double gm_InitialAttributeScale = 0.001;

__declspec(selectany) const float gm_CannonShotParameters[5][3] = {
	{2000.0f, 3000.0f, 0.06f},
	{2450.0f, 3850.0f, 0.065f},
	{3600.0f, 5950.0f, 0.075f},
	{4200.0f, 7200.0f, 0.08f},
	{4800.0f, 8600.0f, 0.085f},
};

__declspec(selectany) const float gm_InitialPietyMinimum = 0.25f;

__declspec(selectany) const int cm_GameSpeedTickMs[5] = {1155, 937, 770, 577, 385};
#endif

#if defined(REBREW_SERVER)
__declspec(selectany) const float gv_GraveOwnerShare[4] = {0.8f, 0.7f, 0.6f, 0.5f};

__declspec(selectany) const float gv_GravePlotProgressDecayByType[4] = {15.0f, 12.5f, 10.0f, 7.5f};

__declspec(selectany) const int gm_PowerOfTwoMasks[4] = {1, 2, 4, 8};

__declspec(selectany) const int gv_FieldWorkerCapacity[4] = {0, 12, 20, 30};

__declspec(selectany) const int gv_FieldEntryCapacity[4] = {0, 16, 32, 64};

__declspec(selectany) const int g_field_worker_count_wt0[4] = {0, 8, 12, 16};

__declspec(selectany) const int g_field_worker_count_wt1[4] = {0, 4, 6, 8};

__declspec(selectany) const int g_field_worker_count_wt2[4] = {0, 0, 2, 4};

__declspec(selectany) const int g_field_worker_count_wt3[4] = {0, 0, 0, 2};

__declspec(selectany) const float g_const_42_0 = 42.0f;

__declspec(selectany) const float gv_WorkerStatSeedStep = 21.0f;

__declspec(selectany) const double g_const_half = 0.5;

__declspec(selectany) const int gm_TitleWealthThresholds[10] =
	{0, 160000, 320000, 640000, 1600000, 3200000, 6400000, 8000000, 16000000, 32000000};

__declspec(selectany) const float gm_DynastyInitialAttributeBase = 210.0f;

__declspec(selectany) const double g_const_0_2 = 0.2;

typedef struct {
	float min;
	float max;
} TraitRange;

/* The 14 desires in amt_GetDesireByName (ai_objekte.c), matching the 14-step
 * loop in gm_AllocSpieler writing slot + 0x88 (stride 0xc: increment, damping,
 * score). traegheit (+0x124) has its increment and damping overwritten right
 * after the loop. */
typedef struct {
	TraitRange aps;               /* 0: slot +0x088 */
	TraitRange unversehrtheit;    /* 1: slot +0x094 */
	TraitRange wohnung;           /* 2: slot +0x0a0 */
	TraitRange geld;              /* 3: slot +0x0ac */
	TraitRange beruf;             /* 4: slot +0x0b8 */
	TraitRange vergnuegen;        /* 5: slot +0x0c4 */
	TraitRange ansehen;           /* 6: slot +0x0d0 */
	TraitRange amt;               /* 7: slot +0x0dc */
	TraitRange bildung;           /* 8: slot +0x0e8 */
	TraitRange rechtschaffenheit; /* 9: slot +0x0f4 */
	TraitRange gemeinheit;        /* 10: slot +0x100 */
	TraitRange sicherheit;        /* 11: slot +0x10c */
	TraitRange fortpflanzung;     /* 12: slot +0x118 */
	TraitRange traegheit;         /* 13: slot +0x124 */
} InitialTraitProfile;

/* Initial drive increment {min, max} ranges for the 17 occupation classes
 * returned by gm_MapEntityStatRange (0..16). */
__declspec(selectany) const InitialTraitProfile gm_InitialTraitRanges[17] = {
	/* Class 0: default (occupation 0, 0x52, or unmapped) */
	{{2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 1: occupation 0x2e..0x33 */
	{{2.2f, 2.8f},
	 {2.4f, 3.0f},
	 {2.0f, 3.0f},
	 {2.3f, 2.9f},
	 {2.4f, 3.0f},
	 {2.0f, 2.7f},
	 {2.3f, 2.9f},
	 {2.5f, 3.0f},
	 {2.1f, 2.7f},
	 {2.5f, 3.0f},
	 {2.0f, 2.6f},
	 {2.4f, 3.0f},
	 {2.4f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 2: occupation 0x3a..0x3f */
	{{2.2f, 2.8f},
	 {2.4f, 3.0f},
	 {2.0f, 3.0f},
	 {2.3f, 2.9f},
	 {2.4f, 3.0f},
	 {2.0f, 2.7f},
	 {2.3f, 2.9f},
	 {2.5f, 3.0f},
	 {2.1f, 2.7f},
	 {2.5f, 3.0f},
	 {2.0f, 2.6f},
	 {2.4f, 3.0f},
	 {2.4f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 3: occupation 0x40..0x45 */
	{{2.2f, 2.8f},
	 {2.4f, 3.0f},
	 {2.0f, 3.0f},
	 {2.3f, 2.9f},
	 {2.4f, 3.0f},
	 {2.0f, 2.7f},
	 {2.3f, 2.9f},
	 {2.5f, 3.0f},
	 {2.1f, 2.7f},
	 {2.5f, 3.0f},
	 {2.0f, 2.6f},
	 {2.4f, 3.0f},
	 {2.4f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 4: occupation 0x46..0x4b */
	{{2.3f, 2.8f},
	 {2.3f, 2.8f},
	 {2.0f, 3.0f},
	 {2.3f, 2.8f},
	 {2.4f, 3.0f},
	 {2.2f, 2.9f},
	 {2.3f, 2.9f},
	 {2.5f, 3.0f},
	 {2.0f, 2.6f},
	 {2.4f, 2.8f},
	 {2.2f, 2.8f},
	 {2.4f, 3.0f},
	 {2.2f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 5: occupation 0x22..0x27 */
	{{2.3f, 2.8f},
	 {2.3f, 2.8f},
	 {2.0f, 3.0f},
	 {2.3f, 2.8f},
	 {2.4f, 3.0f},
	 {2.2f, 2.9f},
	 {2.3f, 2.9f},
	 {2.5f, 3.0f},
	 {2.3f, 2.8f},
	 {2.4f, 2.8f},
	 {2.2f, 2.8f},
	 {2.3f, 2.8f},
	 {2.4f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 6: occupation 0x13..0x18 */
	{{2.3f, 2.8f},
	 {2.3f, 2.8f},
	 {2.0f, 3.0f},
	 {2.3f, 2.8f},
	 {2.4f, 3.0f},
	 {2.2f, 2.9f},
	 {2.2f, 2.7f},
	 {2.5f, 3.0f},
	 {2.5f, 3.0f},
	 {2.4f, 2.7f},
	 {2.3f, 2.9f},
	 {2.2f, 2.8f},
	 {2.0f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 7: occupation 0x0d..0x12 */
	{{2.4f, 3.0f},
	 {2.5f, 3.0f},
	 {2.0f, 3.0f},
	 {2.1f, 2.9f},
	 {2.5f, 3.0f},
	 {2.0f, 2.5f},
	 {2.5f, 3.0f},
	 {2.5f, 3.0f},
	 {2.5f, 3.0f},
	 {2.2f, 3.0f},
	 {2.0f, 2.6f},
	 {2.4f, 3.0f},
	 {2.2f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 8: occupation 0x19..0x1e */
	{{2.3f, 2.8f},
	 {2.3f, 2.9f},
	 {2.0f, 3.0f},
	 {2.1f, 2.9f},
	 {2.2f, 2.7f},
	 {2.0f, 2.8f},
	 {2.1f, 2.6f},
	 {2.2f, 2.7f},
	 {2.2f, 2.7f},
	 {2.2f, 2.7f},
	 {2.3f, 2.8f},
	 {2.5f, 3.0f},
	 {2.3f, 2.8f},
	 {16.0f, 24.0f}},
	/* Class 9: occupation 0x07..0x0c */
	{{2.5f, 2.9f},
	 {2.4f, 2.9f},
	 {2.0f, 3.0f},
	 {2.1f, 2.9f},
	 {2.0f, 2.9f},
	 {2.0f, 2.6f},
	 {2.6f, 2.9f},
	 {2.3f, 2.8f},
	 {2.4f, 2.8f},
	 {2.2f, 2.8f},
	 {2.3f, 2.8f},
	 {2.5f, 3.0f},
	 {2.3f, 2.8f},
	 {16.0f, 24.0f}},
	/* Class 10: occupation 0x34..0x39 */
	{{2.5f, 2.9f},
	 {2.3f, 2.8f},
	 {2.0f, 3.0f},
	 {2.4f, 2.9f},
	 {2.5f, 2.9f},
	 {2.1f, 2.9f},
	 {2.1f, 2.8f},
	 {2.1f, 2.9f},
	 {2.5f, 2.8f},
	 {2.6f, 2.9f},
	 {2.5f, 3.0f},
	 {2.3f, 2.8f},
	 {2.3f, 2.7f},
	 {16.0f, 24.0f}},
	/* Class 11: occupation 0x01..0x06 */
	{{2.3f, 2.9f},
	 {2.3f, 3.0f},
	 {2.0f, 3.0f},
	 {2.4f, 2.9f},
	 {2.5f, 3.0f},
	 {2.1f, 3.0f},
	 {2.0f, 2.7f},
	 {2.0f, 2.9f},
	 {2.3f, 2.8f},
	 {2.0f, 2.3f},
	 {2.6f, 3.0f},
	 {2.0f, 2.4f},
	 {2.3f, 2.7f},
	 {16.0f, 24.0f}},
	/* Class 12: occupation 0x28..0x2d */
	{{2.3f, 2.9f},
	 {2.1f, 2.7f},
	 {2.0f, 3.0f},
	 {2.4f, 2.9f},
	 {2.5f, 3.0f},
	 {2.1f, 3.0f},
	 {2.0f, 2.7f},
	 {2.3f, 2.9f},
	 {2.0f, 2.8f},
	 {2.1f, 2.3f},
	 {2.6f, 3.0f},
	 {2.0f, 2.4f},
	 {2.3f, 2.7f},
	 {16.0f, 24.0f}},
	/* Class 13: occupation 0x4c..0x51 */
	{{2.3f, 2.9f},
	 {2.1f, 2.7f},
	 {2.0f, 3.0f},
	 {2.4f, 2.9f},
	 {2.5f, 3.0f},
	 {2.1f, 3.0f},
	 {2.0f, 2.7f},
	 {2.3f, 2.9f},
	 {2.0f, 2.8f},
	 {2.1f, 2.3f},
	 {2.6f, 3.0f},
	 {2.0f, 2.4f},
	 {2.3f, 2.7f},
	 {16.0f, 24.0f}},
	/* Class 14: occupation 0x53..0x58 */
	{{2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {2.0f, 3.0f},
	 {16.0f, 24.0f}},
	/* Class 15: occupation 0x59..0x5e */
	{{0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f}},
	/* Class 16: occupation 0x1f..0x21 */
	{{0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f},
	 {0.0f, 0.0f}},
};

__declspec(selectany) const float gm_ChildBaselineDecayWeight = 0.6f;

__declspec(selectany) const double gm_InitialExtraTraitScale = 8.0;

__declspec(selectany) const double gm_InitialTraitThirdComponentBase = 900.0;

__declspec(selectany) const double gm_ItemMakerWeightReciprocal = 0.0013888888888888887;

__declspec(selectany) const float gm_ItemMakerWeightBase = 896.0f;

__declspec(selectany) const float gm_ItemPriceCacheWriteScale = 0.06875f;

__declspec(selectany) const float gm_ItemPriceResultMultiplier = 2.2f;

__declspec(selectany) const float gm_ItemPriceKind3CachedMultiplier = 1.5f;

__declspec(selectany) const float gm_ItemPricePercentToRatio = 0.01f;

__declspec(selectany) const float gm_RandUnitScale = 1.0f / 32767.0f;
#endif
