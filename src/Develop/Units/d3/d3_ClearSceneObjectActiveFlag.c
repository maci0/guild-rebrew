/* Visitor callback: clears the active flag of a scene object. */
#ifdef REBREW_GOLD
#define OBJECT_STATE_FLAGS 0x213
#define OBJECT_ACTIVE 4
#else
#define OBJECT_STATE_FLAGS 0x217
#define OBJECT_ACTIVE 1
#endif

/* ADDRESS: GOLDTL 0x005224f0 */
/* ADDRESS: GOLDDETL 0x0050b7c0 */
/* ADDRESS: GOLD 0x0051d560 */
/* ADDRESS: GOLDDE 0x0051d530 */
char d3_ClearSceneObjectActiveFlag(unsigned char* obj)
{
	obj[OBJECT_STATE_FLAGS] &= ~OBJECT_ACTIVE;
	return 1;
}
