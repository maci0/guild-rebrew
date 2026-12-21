#include "../../Units/Error/error.h"
#include "../../Units/m_alloc/m_alloc.h"
#include "zlib.h"

#include <stdio.h>
#include <stdlib.h>

void d3snd_PlaySource(char*, int, int, int);
int _crt_locked_call4a(void*, int, int, void*);
unsigned int vfs_GetByte(int*);
unsigned int vfs_FlushStream(int, int);
void SetSoundControlValue(int, unsigned int);
int vfs_CloseStream(void*);

int vfs_ReadUint32BE(int);

/* Stores a sound-object control value, resetting the object for a nonzero value.
 * The vfs file location is a legacy reconstruction label. */

/* ADDRESS: GOLDDETL 0x004170d0 */
/* ADDRESS: GOLDDE 0x00417dd0 */
void SetSoundControlValue(int stream, unsigned int value)
{
	if (value != 0) {
		d3snd_PlaySource((char*) stream, 0, 0, 0);
	}
	*(unsigned int*) (stream + 0x50) = value;
}
