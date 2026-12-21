#include <string.h>

#pragma intrinsic(strlen, strcpy, strcat)

/* ADDRESS: GOLDDETL 0x0040ebd0 */
/* ADDRESS: GOLDDE 0x0040eec0 */
int RenameObject(int* destinationNameRef, int* sourceNameRef)
{
	char* destinationName;

	destinationName = (char*) *destinationNameRef;
	if (destinationName == 0) {
		return 0;
	}
	strcpy(destinationName, (char*) *sourceNameRef);
	return 1;
}
