#ifndef TRIAL_EVENT_VIEW_H
#define TRIAL_EVENT_VIEW_H

typedef struct TRIAL_EVENT_VIEW {
	int event_kind;
	float severity;
	int unknown_08;
	char unknown_0c[8];
	int accuser_id;
	int accused_id;
	int judge_id;
	char unknown_20[8];
	int torturer_id;
	char unknown_2c[0x18];
	int unknown_44;
	int unknown_48;
} TRIAL_EVENT_VIEW;

#endif
