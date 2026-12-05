#ifndef TXT_TEXT_ENTRIES_H
#define TXT_TEXT_ENTRIES_H

/* Native loaders clear 0x4800 four-byte pointers in each client. */
#define txt_TEXT_ENTRY_COUNT 18432
extern char* txt_TextEntries[txt_TEXT_ENTRY_COUNT];
extern char txt_LabelNames[txt_TEXT_ENTRY_COUNT][0x50];
extern char txt_FullLabelNames[txt_TEXT_ENTRY_COUNT][0x50];
extern int txt_LabelEntryIndices[txt_TEXT_ENTRY_COUNT];
extern unsigned char txt_LabelDepths[txt_TEXT_ENTRY_COUNT];

#endif
