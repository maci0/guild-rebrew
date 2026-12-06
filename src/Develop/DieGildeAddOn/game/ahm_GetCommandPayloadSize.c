/* Client twin of ahm_GetCommandPayloadSize (SERVER 0x1000c710): payload */
/* length by command byte. SIZE covers the 103-entry jump table stored after */
/* the code. */

#include "Develop/DieGildeAddOn/command/command_ids.h"
/* ADDRESS: GOLDTL 0x004c3a50 */
/* ADDRESS: GOLDDE 0x004b1500 */
int ahm_GetCommandPayloadSize(unsigned char* cmd_payload)
{
	int count;
	unsigned char* cursor;
	int total_size;
	int entry_size;

	switch (*cmd_payload) {
	case 0x3:
		return 0x1c;
	case cmdt_MOVE_OBJEKT:
		return 0x1c;
	case cmdt_CHANGE_FLOAT:
		return 0x1c;
	case 0x25:
		return 0x1c;
	case cmdt_REMOVE_LINKED_OBJECT:
		return 0x1c;
	case 0x34:
		return 0x1c;
	case 0x36:
		return 0x1c;
	case cmdt_SET_GEB_BESITZER:
		return 0x1c;
	case 0x47:
		return 0x1c;
	case 0x52:
		return 0x1c;
	case cmdt_JOIN_LEAVE_ELECTION:
		return 0x1c;
	case cmdt_MODIFY_STAMINA:
		return 0x1c;
	case cmdt_MODIFY_STAT:
		return 0x1c;
	case 0x4:
		return 0x11;
	case 0x8:
		return 0x14;
	case cmdt_SET_HE:
		return 0x14;
	case 0x28:
		return 0x14;
	case 0x31:
		return 0x14;
	case cmdt_DESTROY_BUILDING:
		return 0x14;
	case 0x42:
		return 0x14;
	case 0x43:
		return 0x14;
	case cmdt_KILL_TRANSPORTER:
		return 0x14;
	case 0x4d:
		return 0x14;
	case 0x57:
		return 0x14;
	case 0x58:
		return 0x14;
	case 0x69:
		return 0x14;
	case cmdt_ALLOC_RAUM:
		return 0x50;
	case cmdt_ALLOC_SPIELER:
		return 0x2a;
	case cmdt_ALLOC_CLIENT_SPIELER:
		return 0x49;
	case cmdt_MOVE_CREDITS:
		return 0x21;
	case 0x2c:
		return 0x21;
	case cmdt_SELL_OBJEKT:
		return 0x27;
	case cmdt_EMPLOY_WORKER:
		return 0x27;
	case cmdt_PROD_OBJEKT:
		return 0x1e;
	case 0x1e:
		return 0x1e;
	case cmdt_CLEAR_LAGERSLOT:
		return 0x16;
	case cmdt_ALLOC_OBJEKT:
		return 0x39;
	case cmdt_CHANGE_ATTRIBUTE:
	case cmdt_SET_ATTRIBUTE:
		cursor = (*cmd_payload == 0x16) ? (cmd_payload + 0x15) : (cmd_payload + 0x15);
		count = cmd_payload[0x14];
		total_size = 0x15;
		while (count > 0) {
			entry_size = cursor[1] * *cursor + 4;
			total_size = total_size + entry_size;
			cursor = cursor + entry_size;
			count = count - 1;
		}
		return total_size;
	case cmdt_CHANGE_DESIRE:
		return cmd_payload[0x14] * 5 + 0x15;
	case cmdt_CHANGE_BITS:
		return 0x24;
	case cmdt_ELECTION_OR_TRADE:
		return 0x24;
	case 0x1d:
		return 0x5f;
	case cmdt_SYS_MESSAGE:
		return ((cmd_payload[0x10] != 0xe ? -1 : 0) & 0x7c) + 0x11;
	case cmdt_ADD_STRAFTAT:
		return 0x3d;
	case cmdt_CHANGE_PLAYER_IDENTITY:
		return 0x18;
	case cmdt_KILL_SPIELER:
		return 0x18;
	case 0x23:
		return 0x18;
	case 0x24:
		return 0x18;
	case 0x26:
		return 0x18;
	case cmdt_ALLOC_CUTSCENE:
		return 0x18;
	case 0x29:
		return 0x18;
	case 0x2a:
		return 0x18;
	case 0x33:
		return 0x18;
	case cmdt_SET_WOHNSITZ:
		return 0x18;
	case cmdt_SET_GEB_UPGRADE:
		return 0x18;
	case cmdt_MODIFY_HEALTH:
		return 0x18;
	case 0x66:
		return 0x18;
	case 0x68:
		return 0x18;
	case cmdt_ALLOC_THEMA_PREDIGT:
		return 0x1f;
	case cmdt_EXECUTE_OFFICE:
		return 0x1f;
	case 0x2e:
		return 0x20;
	case 0x3c:
		return 0x20;
	case 0x2f:
		return 0x3c;
	case 0x30:
		return 0x3c;
	case 0x32:
		return 0x30;
	case 0x35:
		return 0x5d;
	case 0x37:
		return 0x45;
	case 0x3e:
		return 0x34;
	case 0x4f:
		return 0x34;
	case cmdt_ALLOC_WAR_EVENT:
		return 0x34;
	case cmdt_ALLOC_ALCHEMIST:
		return 0x34;
	case 0x40:
		return 0x2f;
	case cmdt_PRODUCTION:
		return 0x2f;
	case 0x41:
		return 0x4a;
	case cmdt_ASSIGN_OFFICE:
		return 0x17;
	case 0x46:
		return 0x19;
	case 0x48:
		return 0x15;
	case cmdt_ALLOC_CHARACTER:
		return 0x36;
	case 0x4b:
		return 0x90;
	case 0x67:
		return 0x90;
	case cmdt_CREATE_GEB:
		return 0x35;
	case 0x4e:
		return 0x40;
	case 0x50:
		return 0x44;
	case 0x51:
		return 0x44;
	case 0x55:
		return 0x61;
	case cmdt_COND_WRITE2:
		return 0x38;
	case cmdt_SIM_COMMAND:
		return 0x1a;
	case cmdt_MOVE_SLOT:
		return 0x29;
	case cmdt_ALLOC_GRAVEYARD_WORKER:
		return 0x29;
	case cmdt_COPY_ENTITY_DATA:
		return 0x28;
	case cmdt_SIM_SPECIAL_ACTION:
		return 0x28;
	case 0x5f:
		return 0x80;
	default:
		return 0x91;
	}
	return total_size;
}
