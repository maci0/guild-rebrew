#ifndef EVT_VALUE_TYPE_H
#define EVT_VALUE_TYPE_H

/* Inferred names; evidence: evt_ClassifyScriptType strcmp keywords; evt_ParseVariableAssignment and evt_ExecuteCommand typed storage branches. */
typedef enum EVT_VALUE_TYPE {
    evt_TYPE_UNKNOWN = 0x0,
    evt_TYPE_INT = 0x1,
    evt_TYPE_BYTE = 0x2,
    evt_TYPE_VOID = 0x5,
    evt_TYPE_STRING = 0x6,
    evt_TYPE_FLOAT = 0x7,
    evt_TYPE_BLOCK_BEGIN = 0x8,
    evt_TYPE_BLOCK_END = 0x9
} EVT_VALUE_TYPE;

#endif
