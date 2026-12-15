#ifndef AI_CREDIT_METHOD_RECORDS_H
#define AI_CREDIT_METHOD_RECORDS_H

typedef struct AI_CREDIT_SHORTFALL_REQUEST {
	unsigned char kind;
	char pad1[3];
	int unknown_04;
	int credit_shortfall;
	char unknown_0c[0xc];
} AI_CREDIT_SHORTFALL_REQUEST;

typedef struct AI_CREDIT_ACTION {
	unsigned char kind;
	char pad1[3];
	int lender_building_id;
	int loan_target_building_id;
	char unknown_0c[0xc];
} AI_CREDIT_ACTION;

typedef struct AI_CREDIT_TERMS {
	unsigned char kind;
	char pad1[3];
	int principal_amount;
	int term_days;
	char unknown_0c[4];
	int interest_rate_percent;
	char unknown_14[4];
} AI_CREDIT_TERMS;

#endif
