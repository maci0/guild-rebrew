extern char str_fmt_s[];
void io_FormatTextBuffer(void*, int, int);
int d2_ShowIncitingHatredDialog(char*, char*);

/* player: entity record (kind +2, office +0x166, flags +0x1c8); msg: request
 * (state +0, text +0x14, target entity +0x21c). */
/* ADDRESS: GOLDTL 0x004f9300 */
/* ADDRESS: GOLD 0x004f6f10 */
/* ADDRESS: GOLDDETL 0x004e50e0 */
/* ADDRESS: GOLDDE 0x004f6f10 */
int gm_HandleIncitingHatredPrivilege(unsigned int* player, unsigned char* msg)
{
	int state;
	int ent;

	state = *(int*) msg;
	if (state == 3 || state == 1) {
		if (*((char*) player + 2) == 6) {
			io_FormatTextBuffer((char*) msg + 0x14, (int) str_fmt_s, 0x1dce);
		}
		if (*((char*) player + 0x166) != 0x18) {
			return 1;
		}
		if (*(int*) ((char*) player + 0x1c8) & 0x200) {
			return 9;
		}
		if (*(int*) msg == 3) {
			d2_ShowIncitingHatredDialog((char*) player, (char*) msg);
		}
		return 2;
	}
	if (state == 4 || state == 2) {
		ent = 0;
		if (*(int*) ((char*) player + 0x1c8) & 0x100) {
			ent = *(int*) ((char*) msg + 0x21c);
			if (ent != 0) {
				if (*(unsigned char*) (ent + 0x166) != 0x18) {
					return 1;
				}
				if (state == 4) {
					d2_ShowIncitingHatredDialog((char*) player, (char*) msg);
					return 0xa;
				}
				if (*((char*) player + 2) == 6) {
					io_FormatTextBuffer((char*) msg + 0x14, (int) str_fmt_s, 0x1dce);
				}
				return 0xa;
			}
		}
		return 1;
	}
	return 1;
}
