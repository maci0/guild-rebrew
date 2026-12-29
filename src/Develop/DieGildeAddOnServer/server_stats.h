#ifndef SERVER_STATS_H
#define SERVER_STATS_H

void srv_FormatStatAttributes(char* entity, char* out);
void srv_FormatStatSkills(unsigned char* entity, char* out);
void srv_FormatStatTreasury(unsigned short* entity, char* out);
void stt_DumpPlayerAemterTab(unsigned char* entity, char* out);

void srv_FormatStatDumpBegin(void);
void srv_FormatStatDumpEnd(void);

extern char srv_EntityKindNames[10][24];

void stt_DumpPlayerBaseInfoTab(unsigned char* entity, char* out);

#endif
