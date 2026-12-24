/* Flags of an object, and the four auxiliary slots of its draw data. */
#ifdef REBREW_GOLD
#define OBJECT_AUX_FLAGS_OFF 0x211
#define OBJECT_AUX_FLAG 4
#define AUX_SLOT_OBJECT_OFF 0x754
#define AUX_SLOT_SIZE 0x80
#define AUX_SLOT_STATE_OFF 0x18
#else
#define OBJECT_AUX_FLAGS_OFF 0x215
#define OBJECT_AUX_FLAG 1
#define AUX_SLOT_OBJECT_OFF 0x1384
#define AUX_SLOT_SIZE 0x9c
#define AUX_SLOT_STATE_OFF 0x1c
#endif

/* ADDRESS: GOLD 0x0045cdf0 */
/* ADDRESS: GOLDTL 0x00456df0 */
/* ADDRESS: GOLDDETL 0x0044c5b0 */
/* ADDRESS: GOLDDE 0x0045ce00 */
void d3_ClearAuxSlotState(char* object)
{
	int i;

	if ((object[OBJECT_AUX_FLAGS_OFF] & OBJECT_AUX_FLAG) != 0 && *(char**) (object + 0x1ec) != 0) {
		for (i = 0; i < 4; i++) {
			if (*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF) != 0) {
				*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF + AUX_SLOT_STATE_OFF) = 0;
				*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF + AUX_SLOT_STATE_OFF +
						 4) = 0;
				*(int*) (*(char**) (object + 0x1ec) + i * AUX_SLOT_SIZE + AUX_SLOT_OBJECT_OFF + AUX_SLOT_STATE_OFF +
						 8) = 0;
			}
		}
	}
}
