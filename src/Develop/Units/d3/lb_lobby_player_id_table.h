#ifndef LB_LOBBY_PLAYER_ID_TABLE_H
#define LB_LOBBY_PLAYER_ID_TABLE_H

/* GOLDTL 0x9baa20: a count and 8 ids (0 = empty), copied whole from a
 * network record by d3_ApplyLobbySceneUpdate. */
typedef struct {
	unsigned int count;
	int ids[8];
} LB_LOBBY_PLAYER_ID_TABLE;

#endif
