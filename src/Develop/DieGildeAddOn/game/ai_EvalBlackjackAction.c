float gm_RandomFloat01(void);

typedef struct {
	char pad0[0xc];
	void* first_player;
	unsigned char first_card_count;
	char pad11[3];
	int f14;
	unsigned char first_card_values[0x10];
	int first_strategy_mode;
	char pad2c[4];
	void* second_player;
	unsigned char second_card_count;
	char pad35[3];
	int f38;
	unsigned char second_card_values[0x10];
	int second_strategy_mode;
} BLACKJACK_STATE;
/* SIZE 0x50 */

/* ADDRESS: GOLDTL 0x00492e50 */
/* ADDRESS: GOLDDETL 0x00481d00 */
/* ADDRESS: GOLDDE 0x00493890 */
int ai_EvalBlackjackAction(BLACKJACK_STATE* blackjack_state, char* player)
{
	int hand_total;
	int count;
	unsigned char* self_card_values;
	int strategy_mode;
	unsigned char self_card_count;
	unsigned char other_card_count;
	int extra;
	int card_index;
	int points_to_seventeen;
	int count_below_six;
	float scaled_hand_total;
	float draw_threshold;

	if (*(unsigned char*) (player + 2) != '\n') {
		return 0;
	}
	if ((void*) player == blackjack_state->first_player) {
		strategy_mode = blackjack_state->first_strategy_mode;
		count = blackjack_state->f14 & 0xff;
		self_card_count = blackjack_state->first_card_count;
		self_card_values = blackjack_state->first_card_values;
		other_card_count = blackjack_state->second_card_count;
		extra = 0;
	}
	else if ((void*) player == blackjack_state->second_player) {
		strategy_mode = blackjack_state->second_strategy_mode;
		count = blackjack_state->f38 & 0xff;
		self_card_count = blackjack_state->second_card_count;
		self_card_values = blackjack_state->second_card_values;
		other_card_count = blackjack_state->first_card_count;
		extra = 1;
	}
	else {
		return 0;
	}
	for (card_index = 0, hand_total = 0; (int) self_card_count > card_index; card_index++) {
		hand_total += self_card_values[card_index];
	}
	switch (strategy_mode) {
	case 0:
		return 1;
	case 1:
	case 2:
		points_to_seventeen = 17 - hand_total;
		if (points_to_seventeen >= 6) {
			return 2;
		}
		if (points_to_seventeen == 0) {
			return 3;
		}
		draw_threshold = ((1.0f - (float) count * 0.2f) * 0.25f + 1.0f) * ((float) points_to_seventeen * 0.16666667f);
		if (draw_threshold > gm_RandomFloat01()) {
			return 2;
		}
		return 3;
	case 3:
		scaled_hand_total = (float) (hand_total + extra) * 0.05882353f;
		if (scaled_hand_total >= 1.0f) {
			return 3;
		}
		count_below_six = 6 - count;
		if ((float) count_below_six >= scaled_hand_total - (float) other_card_count * 3.5f) {
			return 3;
		}
		return 4;
	}
	return 0;
}
