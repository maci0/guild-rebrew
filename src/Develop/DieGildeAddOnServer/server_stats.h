#ifndef SERVER_STATS_H
#define SERVER_STATS_H

void srv_FormatStatAttributes(char* entity, char* out);
void srv_FormatStatSkills(unsigned char* entity, char* out);
void srv_FormatStatTreasury(unsigned short* entity, char* out);
void srv_FormatStatAemter(unsigned char* entity, char* out);

void srv_FormatStatDumpBegin(void);
void srv_FormatStatDumpEnd(void);

extern char srv_EntityKindNames[][24];
extern char* txt_TextEntries_view_at_4644[];
extern char* txt_TextEntries_view_at_4632[];
extern char* txt_TextEntries_view_at_1104[];
extern char* txt_TextEntries_view_at_1216[];
extern char* txt_TextEntries_view_at_2100[];

void srv_FormatStatIdentity(unsigned char* entity, char* out);

#endif
