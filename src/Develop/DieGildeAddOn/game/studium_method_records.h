#ifndef STUDIUM_METHOD_RECORDS_H
#define STUDIUM_METHOD_RECORDS_H

typedef struct STUDIUM_REQUEST {
	unsigned char kind;
	char pad1[3];
	int student_entity_id;
	char unknown_08[8];
	int tuition_cost;
	char unknown_14[4];
} STUDIUM_REQUEST;

typedef struct STUDIUM_DETAILS {
	unsigned char kind;
	char pad1[3];
	int stat_id;
	char unknown_08[8];
	int goal_stat_id;
	char unknown_14[4];
} STUDIUM_DETAILS;

#endif
