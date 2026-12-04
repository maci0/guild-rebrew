#ifndef EVT_TOKEN_KIND_H
#define EVT_TOKEN_KIND_H

/* Inferred names; evidence: evt_ReadToken producer branches: atoi/atof, quote scan and symbol/definition/command/type/child lookups; inferred names. */
typedef enum EVT_TOKEN_KIND {
    evt_TOKEN_TEXT = 0x0,
    evt_TOKEN_DELIMITER = 0x1,
    evt_TOKEN_SYMBOL = 0x2,
    evt_TOKEN_DEFINITION = 0x3,
    evt_TOKEN_COMMAND = 0x4,
    evt_TOKEN_INTEGER = 0x5,
    evt_TOKEN_FLOAT = 0x6,
    evt_TOKEN_STRING = 0x7,
    evt_TOKEN_SCRIPT_TYPE = 0x8,
    evt_TOKEN_KEYWORD = 0xa,
    evt_TOKEN_CHILD_SCRIPT = 0xb,
    evt_TOKEN_END = 0xc
} EVT_TOKEN_KIND;

#endif
