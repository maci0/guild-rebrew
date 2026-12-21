int rand(void);

/* ADDRESS: GOLDDETL 0x0040b2b0 */
/* ADDRESS: GOLDDE 0x0040b580 */
int ecmd_Rnd(int* max_ptr)
{
	if (*max_ptr == 0) {
		return 0;
	}
	return rand() % *max_ptr;
}
