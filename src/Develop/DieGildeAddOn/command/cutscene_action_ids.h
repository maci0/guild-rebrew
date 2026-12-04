#ifndef CM_CUTSCENE_ACTION_H
#define CM_CUTSCENE_ACTION_H

/* Inferred names; evidence: cm_ExDispatchCutsceneAction command[0x14] case handlers; inferred names. */
typedef enum CM_CUTSCENE_ACTION {
    cm_CUT_QUEUE_HIDE_CHARACTER = 0x1,
    cm_CUT_START_COMBAT_ATTACK = 0x2,
    cm_CUT_UPDATE_CONQUER_FLAG = 0x3,
    cm_CUT_START_GROUND_COLLECT_ACTION = 0x4,
    cm_CUT_START_GROUND_PICKUP_ANIMATION = 0x5,
    cm_CUT_CANCEL_ENTITY_ACTION_QUEUE = 0x6,
    cm_CUT_CANCEL_ACTOR_ACTIONS = 0x7
} CM_CUTSCENE_ACTION;

#endif
