/*
 * Resolved:
 * - Kept the existing ENTITY_RECORD members and types in their original order, including
 *   entity_state, unk_165, unk_17c, entity_flags and object_list.
 * - Added ENTITY_RECORD_VIEW as a separate proposed layout; no rename macros or existing member
 *   changes enter current include contexts.
 * - Kept the original extern char g_7f4ca0[] declaration and its order; no target alias, extern
 *   type, allocation, or target guard is added.
 * - The existing header is used in GoldTL and Gold; the added view is unguarded for those client
 *   targets. SERVER compatibility remains unproven and must not be inferred from the identical
 *   extent.
 *
 * The proposed view can replace local views after individual caller review, including Ent21c in
 * GOLDTL.gm_IsEntityOrphaned.c, gm_ApplyEntityHealthDelta_Ent in
 * GOLDTL.gm_ApplyEntityHealthDelta.c, and struct house in GOLDTL.he_ApplyZigeunerBetrothal.c. Both
 * types are declarations, not new storage. This scratch text does not establish that arbitrary
 * casts between the views are safe or byte-identical. Preserve access widths for low-byte reads of
 * +0x54, +0x1b4, +0x1c8 and +0x1cc. Cross-boundary name operations need an appropriate whole-record
 * byte view and their current bounds/termination, not out-of-bounds array indexing. GoldTL and Gold
 * support a 0x21c stride; original names and signedness remain inferred. The server +0x178 byte
 * view is still an open target-context issue.
 */
#ifndef CLIENT_ENTITY_RECORD_H
#define CLIENT_ENTITY_RECORD_H

/* SIZE 0x21c: client records advance by 0x21c at 0x55073b. Unknown regions retain offsets. */
enum {
	ENTITY_DRIVE_COUNT = 13
};

typedef struct ENTITY_DRIVE_STATE {
	float increment;
	float damping;
	float score;
} ENTITY_DRIVE_STATE;

typedef struct ENTITY_RECORD {
	unsigned short entity_index;
	unsigned char entity_state;
	unsigned char unk_003;
	int entity_id;
	char health;
	char gender;
	unsigned short age;
	unsigned char side;
	unsigned char mode;
	unsigned char unk_00e[2];
	float pos_x;
	float pos_y;
	float pos_z;
	float scale;
	float rotation;
	int health_bonus;
	int death_year;
	unsigned char unk_02c[0x24];
	unsigned short max_hp;
	unsigned char unk_052[0x0a];
	int linked_ids[8];
	unsigned char unk_07c[0x0c];
	ENTITY_DRIVE_STATE drives[ENTITY_DRIVE_COUNT]; /* 0x088 */
	float drive_focus_decay_increment;             /* 0x124 */
	float drive_focus_decay_damping;               /* 0x128 */
	float drive_focus_decay;                       /* 0x12c */
	unsigned char current_drive_id;                /* 0x130 */
	unsigned char current_method;
	unsigned char saved_method;
	unsigned char unk_133[0x31];
	unsigned char stat_category;
	unsigned char role_flags[7];
	char* home_building_ptr;
	char* current_building_ptr;
	unsigned char unk_174[4];
	void* object_list;
	unsigned char unk_17c[0x10];
	int head_icon_id;
	int ai_state;
	int role_threshold;
	unsigned char unk_198[0x34];
	int entity_flags;
	unsigned char unk_1d0[0x14];
	float drive3_increment_scale;
	unsigned char unk_1e8[8];
	int quest_state;
	unsigned char unk_1f4[0x18];
	int active_cutscene_id;
	int relationship_id;
	unsigned char unk_214;
	unsigned char unk_215;
	unsigned char unk_216;
	unsigned char unk_217;
	unsigned char method_eligibility_mask;
	unsigned char unk_219[3];
} ENTITY_RECORD;

/* Proposed separate field view; do not use as a second allocation. */
/* SIZE 0x21c */
typedef struct ENTITY_RECORD_VIEW {
	unsigned short entity_index;    /* 0x000, 2 bytes: self index; 0xffff is unused */
	unsigned char entity_type;      /* 0x002, 1 byte: entity state/type; equality tests 6 and 7 */
	unsigned char unk_003;          /* 0x003 */
	int entity_id;                  /* 0x004, 4 bytes: entity handle */
	unsigned char health;           /* 0x008, 1 byte: active/health byte */
	unsigned char gender;           /* 0x009, 1 byte: gender selector; signed char views also occur */
	unsigned short profession_type; /* 0x00a, 2 bytes: profession / type selector */
	unsigned char side;             /* 0x00c, 1 byte: side or state byte */
	unsigned char mode;             /* 0x00d, 1 byte: active/mode byte */
	unsigned char unk_00e[0x2];     /* 0x00e..0x00f */
	float pos_x;                    /* 0x010, 4 bytes: lower interpolated bound / pos_x */
	float pos_y;                    /* 0x014, 4 bytes */
	float pos_z;                    /* 0x018, 4 bytes */
	float scale;                    /* 0x01c, 4 bytes: upper interpolated bound / scale */
	float rotation;                 /* 0x020, 4 bytes: interpolation span / rotation */
	int health_bonus;               /* 0x024, 4 bytes: signed health modifier */
	int death_year;                 /* 0x028, retained existing field */
	unsigned char unk_02c[0x4];     /* 0x02c..0x02f */
	char first_name[16];            /* 0x030, 16 bytes: bounded string copy */
	char family_name[16];           /* 0x040, 16 bytes: bounded string copy */
	unsigned short max_hp;          /* 0x050, 2 bytes: copied short */
	unsigned char unk_052[0x2];     /* 0x052..0x053 */
	int value_054;                  /* 0x054, 4 bytes: district/UI value; byte view also reported */
	unsigned char unk_058[0x4];     /* 0x058..0x05b */
	int linked_ids[8];          /* 0x05c, 32 bytes: eight indexed identifiers, including views at 0x60, 0x64 and 0x68 */
	unsigned char unk_07c[0x4]; /* 0x07c..0x07f */
	unsigned char levels[5];    /* 0x080, 5 bytes: indexed bytes at 0x80 through 0x84; exact roles unproven */
	unsigned char unk_085[0x8f];           /* 0x085..0x113 */
	float value_114;                       /* 0x114, 4 bytes: threshold factor */
	unsigned char unk_118[0xc];            /* 0x118..0x123 */
	float drive_focus_decay_increment;     /* 0x124 */
	float drive_focus_decay_damping;       /* 0x128 */
	float drive_focus_decay;               /* 0x12c */
	unsigned char current_drive_id;        /* 0x130 */
	unsigned char current_method_id;       /* 0x131 */
	unsigned char saved_method_id;         /* 0x132 */
	unsigned char unk_133[0x31];           /* 0x133..0x163 */
	unsigned char stat_category;           /* 0x164, 1 byte: stat category */
	unsigned char active;                  /* 0x165, 1 byte: eligibility or alive flag */
	unsigned char office_type;             /* 0x166, 1 byte: office type */
	unsigned char class_167;               /* 0x167, 1 byte: type category */
	unsigned char applied_office_type;     /* 0x168, 1 byte: applied office type */
	unsigned char grade;                   /* 0x169, 1 byte: grade or text index */
	unsigned char unk_16a[0x2];            /* 0x16a..0x16b */
	void* home_building;                   /* 0x16c, 4 bytes: associated home building pointer */
	void* current_building;                /* 0x170, 4 bytes: associated current building pointer */
	int value_174;                         /* 0x174, 4 bytes: day or counter; role needs review */
	void* object_list;                     /* 0x178, 4 bytes: retained client pointer view; server type unresolved */
	void* assigned_action;                 /* 0x17c, 4 bytes: action assigned to this entity */
	unsigned char task_state;              /* 0x180, 1 byte: task exclusion state */
	unsigned char unk_181[0x3];            /* 0x181..0x183 */
	void* character_instance;              /* 0x184, 4 bytes: 3D character instance pointer */
	unsigned char selected;                /* 0x188, 1 byte: selection flag */
	unsigned char unk_189[0x3];            /* 0x189..0x18b */
	int head_icon_id;                      /* 0x18c, 4 bytes: head icon resource ID */
	int ai_state;                          /* 0x190, 4 bytes: AI state */
	int action_points;                     /* 0x194, 4 bytes: action points */
	int value_198;                         /* 0x198, 4 bytes: amount deducted and displayed */
	int value_19c;                         /* 0x19c, 4 bytes: running count */
	int value_1a0;                         /* 0x1a0, 4 bytes: component of balance */
	int value_1a4;                         /* 0x1a4, 4 bytes: component of balance */
	int value_1a8;                         /* 0x1a8, 4 bytes: count or quantity */
	int wealth;                            /* 0x1ac, 4 bytes: value used to rank entity wealth */
	unsigned char rank_1b0;                /* 0x1b0, 1 byte: rank byte */
	unsigned char blocked_turns;           /* 0x1b1, 1 byte: busy/jail turns remaining */
	unsigned char unk_1b2[0x2];            /* 0x1b2..0x1b3 */
	unsigned int flags_1b4;                /* 0x1b4, 4 bytes: flags; also accessed as a byte */
	int ai_spending_budget;                /* 0x1b8, 4 bytes: AI spending budget */
	unsigned char unk_1bc[0x9];            /* 0x1bc..0x1c4 */
	unsigned char level_1c5;               /* 0x1c5, 1 byte: level updated through packet helper */
	unsigned char unk_1c6[0x2];            /* 0x1c6..0x1c7 */
	unsigned int flags_1c8;                /* 0x1c8, 4 bytes: state flags; also accessed as a byte */
	unsigned int entity_flags;             /* 0x1cc, 4 bytes: eligibility/entity flags */
	float value_1d0;                       /* 0x1d0, 4 bytes: float compared with thresholds */
	unsigned char unk_1d4[0x10];           /* 0x1d4..0x1e3 */
	float drive3_increment_scale;          /* 0x1e4, retained existing field */
	unsigned char unk_1e8[0x4];            /* 0x1e8..0x1eb */
	int value_1ec;                         /* 0x1ec, 4 bytes: integer masked in item compatibility operation */
	int quest_state;                       /* 0x1f0, 4 bytes: quest/flag field */
	unsigned char unk_1f4[0x18];           /* 0x1f4..0x20b */
	int active_cutscene_id;                /* 0x20c, 4 bytes */
	int relationship_id;                   /* 0x210, 4 bytes: relationship-matrix identifier */
	unsigned char unk_214;                 /* 0x214, retained existing field */
	unsigned char unk_215;                 /* 0x215, retained existing field */
	unsigned char unk_216;                 /* 0x216, retained existing field */
	unsigned char unk_217;                 /* 0x217, retained existing field */
	unsigned char method_eligibility_mask; /* 0x218 */
	unsigned char unk_219[0x3];            /* 0x219..0x21b */
} ENTITY_RECORD_VIEW;

#endif
