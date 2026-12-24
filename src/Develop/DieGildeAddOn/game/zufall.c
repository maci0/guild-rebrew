/* Random-number helpers: their own object, the last game object of the link.
 * Both clients place these functions together, in this order, between the
 * trace unit (tr_*) and a vfs unit, apart from spiel.c. gm_RandomRange and
 * gm_RandomFloat01Squared are the clients' functions the server never calls;
 * /OPT:REF discards them. The file name is not attested; it sorts after
 * spiel.c, where the object links. */

#include "Develop/DieGildeAddOn/game/game_data.h"
extern float gm_RandUnitScale;

extern int rand(void);
extern void srand(unsigned int);
__declspec(dllimport) unsigned int __stdcall timeGetTime(void);
extern const float g_const_neg_1_0;

/* The servers link these constants by name; the clients hold them as literals. */
#if !defined(REBREW_SERVER)
#define g_const_neg_1_0 (-1.0f)
#define gm_RandUnitScale 3.051851e-5f
#endif

/* Returns a random integer in [0, n), or 0 for n == 0. */
/* ADDRESS: GOLDDETL 0x00427ef0 */
/* ADDRESS: SERVERDE 0x10008640 */
/* ADDRESS: GOLDDE 0x0042ec00 */
int gm_RandomMod(unsigned short n)
{
	if (n) {
		return rand() % n;
	}
	return 0;
}

/* Returns a random integer in [-n, n]. */
/* ADDRESS: GOLDTL 0x0042e430 */
int gm_RandomRange(int n)
{
	return gm_RandomMod((unsigned short) (n + n + 1)) - n;
}

/* Returns a random float in [0, 1): rand() scaled by 1/32767. */
/* ADDRESS: GOLDDETL 0x00427f10 */
/* ADDRESS: SERVERDE 0x10008660 */
/* ADDRESS: GOLDDE 0x0042ec20 */
double gm_RandomFloat01(void)
{
	return (float) rand() * gm_RandUnitScale;
}

/* ADDRESS: GOLDDETL 0x00427f30 */
/* ADDRESS: SERVERDE 0x10008680 */
/* ADDRESS: GOLDDE 0x0042ec40 */
float gm_RandomQuadratic(void)
{
	float rand_val;

	rand_val = (float) gm_RandomFloat01();
	rand_val = (rand_val + rand_val) - 1.0f;
	return (rand_val < g_const_0_0 ? g_const_neg_1_0 : 1.0f) * rand_val * rand_val;
}

/* Returns gm_RandomFloat01() squared. */
/* ADDRESS: GOLDDETL 0x00427f60 */
/* ADDRESS: GOLDDE 0x0042ec70 */
double gm_RandomFloat01Squared(void)
{
	double v;

	v = gm_RandomFloat01();
	return v * v;
}

/* ADDRESS: GOLDDETL 0x00427f70 */
/* ADDRESS: SERVERDE 0x100086b0 */
/* ADDRESS: GOLDDE 0x0042ec80 */
void srv_SeedRandomWithTime(void)
{
	srand(timeGetTime());
}

/* ADDRESS: GOLDDETL 0x00427f80 */
/* ADDRESS: SERVERDE 0x100086c0 */
/* ADDRESS: GOLDDE 0x0042ec90 */
void srv_SeedRandom(unsigned int seed)
{
	srand(seed);
}
