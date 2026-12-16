#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"

#include <string.h>
extern char str_pct_lang[];
#include "Develop/DieGildeAddOn/game/game_data.h"

char* _wfopen(char* path, char* mode);
int msx_AllocateSampleHandle(int handle, void* out);
void msx_InitSample(int handle);
void msx_StartSample(int handle);
int msx_SetSampleData(int handle, char* flag, void* data, int size);
int sbs_GetFileSize(char* path);
int sbs_GetAudioFormat(char* name);
int sbs_CountSetEntries(char* name);
SBS_SET_RECORD* sbs_FindSet(char* name);
void* m_alloc(int size, char* tag);
void m_FreeTracked(void* pointer);

/* ADDRESS: GOLDTL 0x00425550 */
int sbs_PlaySample(char* name, char* ext)
{
	char path[0x104];
	volatile int result;
	char* found;
	char* file;
	SBS_SET_RECORD* data;
	int size;
	int index;

	result = 0;
	file = strstr(name, ".");
	if (file != 0) {
		if ((int) sbs_ActivePreviewSample == 0) {
			if (msx_AllocateSampleHandle(sb_WaveDriver, &sbs_ActivePreviewSample) == -1) {
				goto fail;
			}
		}
		msx_InitSample((int) sbs_ActivePreviewSample);
		if (sbs_PreviewSampleData != 0) {
			m_FreeTracked(sbs_PreviewSampleData);
			sbs_PreviewSampleData = 0;
		}
		strcpy(path, name);
		found = strstr(path, str_pct_lang);
		if (found != 0) {
			*found = 0;
			strcat(path, ext);
			strcat(path, name + (found - path) + 5);
		}
		size = sbs_GetFileSize(path);
		if (size == 0) {
			goto fail;
		}
		sbs_PreviewSampleData = m_alloc(size, "sbs_PlaySample");
		if (sbs_PreviewSampleData == 0) {
			goto fail;
		}
		file = _wfopen(path, str_rb);
		if (file != 0) {
			if (fread(sbs_PreviewSampleData, size, 1, file) == 1) {
				if (sbs_GetAudioFormat(name) == 1) {
					found = ".wav";
				}
				else {
					found = ".mp3";
				}
				if (msx_SetSampleData((int) sbs_ActivePreviewSample, found, sbs_PreviewSampleData, size) == 0) {
					msx_StartSample((int) sbs_ActivePreviewSample);
				}
				else {
					m_FreeTracked(sbs_PreviewSampleData);
					sbs_PreviewSampleData = 0;
					result = -1;
				}
			}
			else {
				m_FreeTracked(sbs_PreviewSampleData);
				sbs_PreviewSampleData = 0;
				result = -1;
			}
			fclose(file);
			return result;
		}
		m_FreeTracked(sbs_PreviewSampleData);
		sbs_PreviewSampleData = 0;
	fail:
		result = -1;
		return result;
	}
	else {
		size = sbs_CountSetEntries(name);
		index = rand() % size;
		data = sbs_FindSet(name);
		if (data != 0) {
			found = data->first_sample.p;
			while (found != 0 && index-- != 0) {
				found = ((SBS_SAMPLE_ENTRY*) found)->next_sample;
			}
			if (found != 0) {
				int child_result;

				child_result = sbs_PlaySample(found, ext);
				result = child_result;
				return child_result;
			}
			return result;
		}
		goto fail;
	}
}
