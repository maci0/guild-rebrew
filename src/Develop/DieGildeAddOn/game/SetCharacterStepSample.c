#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0040cd90 */
/* ADDRESS: GOLDDE 0x0040d060 */
int SetCharacterStepSample(char** sample_name)
{
	strcpy(ch_StepSampleName, *sample_name);
	return 1;
}
