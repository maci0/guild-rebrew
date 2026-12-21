/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command_ids.h"
/* clang-format on */
#if defined(REBREW_SERVERDE)
/* g_alchemy_one/g_alchemy_half declared in game_data.h. */
#define ai_DifficultyRate g_alchemy_half
#define ai_DifficultyFactor g_alchemy_one
#else
extern float ai_DifficultyRate;
#endif
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/DieGildeAddOn/command/client_packet_queue.h"
/* clang-format on */

/* ADDRESS: GOLD 0x004c4b00 */
/* ADDRESS: GOLDTL 0x004c54c0 */
/* ADDRESS: GOLDDETL 0x004b2e80 */
/* ADDRESS: GOLDDE 0x004c4b00 */
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode)
{
	char buf[0x9c];

	buf[0] = cmdt_COPY_ENTITY_DATA;
	*(int*) (buf + 0x10) = targetId;
	*(int*) (buf + 0x14) = sourceId;
	*(int*) (buf + 0x18) = value;
	*(int*) (buf + 0x1c) = mode;
	*(int*) (buf + 0x20) = (*(int*) &ai_DifficultyRate);
	*(int*) (buf + 0x24) = ai_DifficultyFactor;
	cm_EnqueueClientPacket((CLIENT_QUEUED_PACKET*) buf);
}

#if defined(REBREW_SERVERDE)
#undef ai_DifficultyRate
#undef ai_DifficultyFactor
#endif
