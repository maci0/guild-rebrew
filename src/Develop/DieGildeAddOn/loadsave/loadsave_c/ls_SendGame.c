#include "Develop/DieGildeAddOn/command/command.h"

#include <windows.h>

extern char str_rbn[];
typedef struct VFS_DIR VFS_DIR;
#include "Develop/DieGildeAddOn/game/game_data.h"

void vfs_fseek(void*, int, int);
long vfs_TellStream(char*);
char* m_alloc(int, char*);
#include "Develop/Units/vfs/vfs.h"
int vfs_ReadData(char* buf, int size, int count, char* stream);
void m_FreeTracked(char*);
int cm_SendLoadChunk(char*);
void main_PumpWindowMessages(void);
void cm_StepCommandQueue(void);

#define SAVE_TRANSFER_CHUNK_BYTES 128

/* ADDRESS: GOLD 0x00520a60 */
/* ADDRESS: GOLDTL 0x005259f0 */
/* ADDRESS: GOLDDETL 0x0050ecc0 */
/* ADDRESS: GOLDDE 0x00520a30 */
int ls_SendGame(char* save_path)
{
	int chunks_queued;
	void* save_stream;
	int save_size;
	int transfer_size;
	char* save_buffer;
	char* chunk_cursor;
	int bytes_queued;

	chunks_queued = 0;
	save_stream = vfs_Tfopen(save_path, str_rbn, vfs_RootDir);
	if (save_stream == 0) {
		return 0;
	}
	vfs_fseek(save_stream, 0, 2);
	save_size = vfs_TellStream(save_stream);
	transfer_size = (save_size / SAVE_TRANSFER_CHUNK_BYTES + 1) * SAVE_TRANSFER_CHUNK_BYTES;
	vfs_fseek(save_stream, 0, 0);
	save_buffer = m_alloc(transfer_size, "ls_SendGame");
	if (save_buffer == 0) {
		CloseVfsStream(save_stream);
		return 0;
	}
	if (vfs_ReadData(save_buffer, save_size, 1, save_stream) == -1) {
		m_FreeTracked(save_buffer);
		CloseVfsStream(save_stream);
		return 0;
	}
	cm_RequestSendGameHeader(transfer_size);
	chunk_cursor = save_buffer;
	bytes_queued = 0;
	while (bytes_queued < transfer_size) {
		if (cm_SendLoadChunk(chunk_cursor) != -1) {
			chunk_cursor += SAVE_TRANSFER_CHUNK_BYTES;
			bytes_queued += SAVE_TRANSFER_CHUNK_BYTES;
			if (chunks_queued++ % 16 == 0) {
				Sleep(15);
			}
		}
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	while (cm_ClientPacketQueueHead != 0) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	m_FreeTracked(save_buffer);
	CloseVfsStream(save_stream);
	return 1;
}
