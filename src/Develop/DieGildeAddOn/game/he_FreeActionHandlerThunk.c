/* Thunk: a tail jump to 0x546190. The twelve 0x90 bytes after it are the
 * reference's alignment fill and sit outside the repaired extent. */

void he_FreeAction(void);

/* ADDRESS: GOLDTL 0x00005756f0 */
/* ADDRESS: GOLDDETL 0x0055b650 */
void he_FreeActionHandlerThunk(void)
{
	he_FreeAction();
}
