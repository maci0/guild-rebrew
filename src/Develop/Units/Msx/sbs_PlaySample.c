#include <string.h>
#include "Develop/Units/Msx/sbs_set_record.h"
extern void* sbs_ActivePreviewSample;
extern void* sbs_PreviewSampleData;
extern int sb_WaveDriver;
extern char str_pct_lang[];
#include "Develop/DieGildeAddOn/game/game_data.h"

char* __cdecl _wfopen(char* path, char* mode);
int __cdecl msx_AllocateSampleHandle(int handle, void* out);
void __cdecl msx_InitSample(int handle);
void __cdecl msx_StartSample(int handle);
int __cdecl msx_SetSampleData(int handle, char* flag, void* data, int size);
int __cdecl sbs_GetFileSize(char* path);
int __cdecl sbs_GetAudioFormat(char* name);
int __cdecl sbs_CountSetEntries(char* name);
SBS_SET_RECORD* __cdecl sbs_FindSet(char* name);
void* __cdecl m_alloc(int size, char* tag);
void __cdecl m_FreeTracked(void* pointer);

/* ADDRESS: GOLDTL 0x00425550 */
int __cdecl sbs_PlaySample(char* name, char* ext)
{
	char path[0x104];
	int result;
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
		if (file == 0) {
			goto free_failed;
		}
		if (fread(sbs_PreviewSampleData, size, 1, file) != 1) {
			goto close_failed;
		}
		if (sbs_GetAudioFormat(name) == 1) {
			found = ".wav";
		} else {
			found = ".mp3";
		}
		result = msx_SetSampleData((int) sbs_ActivePreviewSample, found, sbs_PreviewSampleData, size);
		if (result == 0) {
			msx_StartSample((int) sbs_ActivePreviewSample);
			fclose(file);
			return result;
		}
close_failed:
		m_FreeTracked(sbs_PreviewSampleData);
		sbs_PreviewSampleData = 0;
		result = -1;
		fclose(file);
		return result;
free_failed:
		m_FreeTracked(sbs_PreviewSampleData);
		sbs_PreviewSampleData = 0;
fail:
		result = -1;
		return result;
	} else {
		size = sbs_CountSetEntries(name);
		index = rand() % size;
		data = sbs_FindSet(name);
		if (data == 0) {
			goto fail;
		}
		found = data->f_38.p;
		while (found != 0 && index-- != 0) {
			found = *(char**) (found + 0x104);
		}
		if (found != 0) {
			result = sbs_PlaySample(found, ext);
		}
		return result;
	}
}
