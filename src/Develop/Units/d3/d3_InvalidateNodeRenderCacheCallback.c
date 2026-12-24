/* Flag bytes of an object: the cache is stale, and the two flags of a valid cache. */
#ifdef REBREW_GOLD
#define OBJECT_FLAGS_OFF 0x210
#define OBJECT_CACHE_FLAG_OFF 0x212
#define OBJECT_CACHE_FLAG 0x80
#define OBJECT_CACHE_FLAG2_OFF 0x213
#define OBJECT_CACHE_FLAG2 0x01
#else
#define OBJECT_FLAGS_OFF 0x214
#define OBJECT_CACHE_FLAG_OFF 0x216
#define OBJECT_CACHE_FLAG 0x20
#define OBJECT_CACHE_FLAG2_OFF 0x216
#define OBJECT_CACHE_FLAG2 0x40
#endif

/* ADDRESS: GOLD 0x0043b670 */
/* ADDRESS: GOLDTL 0x00438a80 */
/* ADDRESS: GOLDDETL 0x00431c60 */
/* ADDRESS: GOLDDE 0x0043b670 */
char d3_InvalidateNodeRenderCacheCallback(char* object, char clearBit)
{
	*(unsigned char*) (object + OBJECT_FLAGS_OFF) |= 4;
	if (clearBit != 0) {
		*(unsigned char*) (object + OBJECT_CACHE_FLAG_OFF) &= ~OBJECT_CACHE_FLAG;
	}
	*(unsigned char*) (object + OBJECT_CACHE_FLAG2_OFF) &= ~OBJECT_CACHE_FLAG2;
	return 1;
}
