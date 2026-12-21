typedef struct Seq {
	int state;
	char pad4[0xb0 - 4];
	int xb0;
} Seq;
/* SIZE 0xb4 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00495950 */
/* ADDRESS: GOLDDE 0x004a74e0 */
short gm_StepCardGameRound(void)
{
	switch (((Seq*) gm_CardGameState)->state) {
	case 0:
		((Seq*) gm_CardGameState)->state = 1;
		return ((Seq*) gm_CardGameState)->xb0 ? 0x10 : 0x21;
	case 1:
		gm_CollectCardGameAnte();
		((Seq*) gm_CardGameState)->state++;
		gm_DealInitialCards();
		gm_EvaluateCardGameBoard();
		gm_PickCardGameBet();
		return 0;
	case 2:
		((Seq*) gm_CardGameState)->state = 3;
		return (((Seq*) gm_CardGameState)->xb0 ? 0 : 0x20) | 9;
	case 3:
		gm_EvaluateCardGameBoard();
		ai_EvaluateCardGameFold();
		((Seq*) gm_CardGameState)->state++;
		gm_DealFourthCard();
		gm_CollectCardGameBets();
		return 0;
	case 4:
		((Seq*) gm_CardGameState)->state = 5;
		gm_EvaluateCardGameBoard();
		gm_PickCardGameBet();
		return (((Seq*) gm_CardGameState)->xb0 ? 0 : 0x20) | 9;
	case 5:
		ai_EvaluateCardGameFold();
		gm_CollectCardGameBets();
		((Seq*) gm_CardGameState)->state++;
		return 0x1c;
	case 6:
		ai_PlayCardGameTurn();
		((Seq*) gm_CardGameState)->state++;
		return 0x10;
	case 7:
		gm_DealFifthCard();
		((Seq*) gm_CardGameState)->state++;
		break;
	case 8:
		gm_EvaluateCardGameBoard();
		((Seq*) gm_CardGameState)->state++;
		return (((Seq*) gm_CardGameState)->xb0 ? 0 : 0x20) | 9;
	case 9:
		ai_EvaluateCardGameFold();
		gm_CollectCardGameBets();
		((Seq*) gm_CardGameState)->state++;
		return 0;
	case 10:
		((Seq*) gm_CardGameState)->state = 11;
		gm_SettleCardGameRound();
		return 0x10;
	}
	return 0;
}
