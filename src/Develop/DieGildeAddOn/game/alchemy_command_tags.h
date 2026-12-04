#ifndef AHM_COMMAND_TAG_H
#define AHM_COMMAND_TAG_H

/* Inferred names; evidence: ahm_DispatchCommand case handlers and matching request tag assignments. */
typedef enum AHM_COMMAND_TAG {
    ahm_SET_MATCHING_SLOT_VALUE = 0x61535263,
    ahm_APPLY_COLOR_COMPONENT = 0x61437353,
    ahm_FIRE = 0x46697245,
    ahm_ACCUMULATE_CLAMPED_VALUE = 0x61536d53,
    ahm_SLOT_CLEAR_MATCH = 0x61736452,
    ahm_ALLOCATE_ENTITY_SLOT = 0x61616452
} AHM_COMMAND_TAG;

#endif
