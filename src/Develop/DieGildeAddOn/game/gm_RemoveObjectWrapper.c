int gm_RemoveObjectByType(void*, int);

/* ADDRESS: GOLDDETL 0x004f1650 */
/* ADDRESS: GOLDDE 0x00503480 */
int gm_RemoveObjectWrapper(void* object, int type)
{
	return gm_RemoveObjectByType((char*) object + 0x5d, type) == -2 ? -3 : 0;
}
