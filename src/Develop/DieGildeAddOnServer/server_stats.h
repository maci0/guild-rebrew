#ifndef SERVER_STATS_H
#define SERVER_STATS_H

void srv_FormatStatAttributes(char* entity, char* out);
void srv_FormatStatSkills(unsigned char* entity, char* out);
void srv_FormatStatTreasury(unsigned short* entity, char* out);
void srv_FormatStatAemter(unsigned char* entity, char* out);

void srv_FormatStatDumpBegin(void);
void srv_FormatStatDumpEnd(void);

extern char srv_EntityKindNames[][24];
extern char* g_14a6544[];
extern char* g_14a6538[];
extern char* g_14a5770[];
extern char* g_14a57e0[];
extern char* g_14a5b54[];

void srv_FormatStatIdentity(unsigned char* entity, char* out);

#endif
