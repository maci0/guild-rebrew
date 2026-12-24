#include "Develop/DieGildeAddOn/game/bard_event.h"

const BARD_EVENT gm_BardEventEntries[51] = {
	{0, 1, {0}, 1, 7776, "HANDWERKSKUNST"},
	{0, 2, {0}, 0, 7779, "NACHTUNDNEBEL"},
	{0, 3, {0}, 1, 7782, "KAMPF_1"},
	{0, 3, {0}, 0, 7785, "KAMPF_2"},
	{0, 3, {0}, 0, 7788, "KAMPF_3"},
	{0, 3, {0}, 0, 7791, "KAMPF_4"},
	{0, 4, {0}, 0, 7794, "RHETORIK"},
	{1, 1, {0}, 0, 7797, "SCHMIED_1"},
	{1, 1, {0}, 0, 7800, "SCHMIED_2"},
	{1, 1, {0}, 0, 7917, "SCHMIED_3"},
	{1, 2, {0}, 1, 7803, "STEINMETZ"},
	{1, 3, {0}, 1, 7806, "TISCHLER"},
	{1, 4, {0}, 1, 7809, "WIRT"},
	{1, 5, {0}, 0, 7812, "PARFUMEUR_1"},
	{1, 5, {0}, 0, 7815, "PARFUMEUR_2"},
	{1, 6, {0}, 0, 7818, "KRAEUTERHAENDLER_1"},
	{1, 6, {0}, 0, 7821, "KRAEUTERHAENDLER_2"},
	{1, 7, {0}, 0, 7824, "PRIESTER_1"},
	{1, 7, {0}, 0, 7827, "PRIESTER_2"},
	{1, 8, {0}, 1, 7830, "FERNHAENDLER"},
	{1, 9, {0}, 0, 7833, "BANKIER"},
	{1, 10, {0}, 0, 7836, "GARDIST"},
	{1, 11, {0}, 1, 7839, "DIEB_1"},
	{1, 11, {0}, 0, 7842, "DIEB_2"},
	{1, 12, {0}, 1, 7845, "RAEUBER_1"},
	{1, 12, {0}, 1, 7848, "RAEUBER_2"},
	{1, 12, {0}, 0, 7851, "RAEUBER_3"},
	{1, 12, {0}, 0, 7854, "RAEUBER_4"},
	{2, 0, {0}, 0, 7857, "BUERGERMEISTER"},
	{2, 0, {0}, 0, 7860, "RICHTER"},
	{2, 0, {0}, 0, 7863, "KAEMMERER"},
	{2, 0, {0}, 0, 7866, "SCHILFLIEDER"},
	{2, 0, {0}, 1, 7869, "EDELSTEINE"},
	{2, 0, {0}, 1, 7872, "NOVEMBERLAND"},
	{2, 0, {0}, 0, 7875, "BUERGER_FRIEDBERT"},
	{2, 0, {0}, 0, 7878, "DIE_LETZTE_WACHT"},
	{2, 0, {0}, 0, 7881, "DIE_GUTEN_ALTEN_ZEITEN"},
	{2, 0, {0}, 0, 7884, "NEBELKRAEHE"},
	{2, 0, {0}, 0, 7887, "PEST"},
	{2, 0, {0}, 0, 7890, "HERBSTBESUCH"},
	{2, 0, {0}, 0, 7893, "SONNENUNTERGANG"},
	{2, 0, {0}, 0, 7896, "HUHNS_END"},
	{2, 0, {0}, 0, 7899, "SPION"},
	{2, 0, {0}, 0, 7902, "DON_IM_GRAS"},
	{2, 0, {0}, 0, 7905, "UEBERFALL"},
	{2, 0, {0}, 0, 7908, "GOPPOCKS_GESCHICHT"},
	{2, 0, {0}, 0, 7911, "BOKTORUS"},
	{2, 0, {0}, 0, 7914, "ABLASSBRIEF"},
	{2, 0, {0}, 0, 7920, "DIE_LETZTE_KERZE"},
	{2, 0, {0}, 0, 7923, "GRAF_ADALBERT"},
	{2, 0, {0}, 0, 7926, "LEBENSLAUF"},
};

/* Return the selected bard-event record, or zero for an invalid index. */

/* ADDRESS: GOLD 0x004ac1e0 */
/* ADDRESS: GOLDTL 0x004ac300 */
/* ADDRESS: GOLDDETL 0x0049a640 */
/* ADDRESS: GOLDDE 0x004ac1e0 */
int gm_GetBardEventEntry(int a)
{
	unsigned short i;
	i = a;
	if (i >= 0x33) {
		return 0;
	}
	return (int) gm_BardEventEntries + (int) i * 0x30;
}
