#ifndef CHARACTER_STAT_RECORD_H
#define CHARACTER_STAT_RECORD_H

typedef struct {
    short w[3];
} CharacterStatRecord;

extern CharacterStatRecord gm_CharacterStatRecords[95];
extern CharacterStatRecord gm_CategoryStatTemplates[35];

#endif
