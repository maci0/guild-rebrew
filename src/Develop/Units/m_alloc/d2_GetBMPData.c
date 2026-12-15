#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
#include <string.h>
#include <windows.h>
extern char str_gfx_tGetBMPData[16];

/* ADDRESS: GOLDTL 0x004754b0 */
unsigned char d2_GetBMPData(void* bitmapPath, void* pixelBuffer, unsigned char flipRows)
{
	BITMAPINFOHEADER bitmapHeader;
	unsigned char rlePair[2];
	void* bitmapFile;
	int rowIndex;
	int rowOffset;

	bitmapFile = _wfopen(bitmapPath, (const wchar_t*) str_rb);
	if (bitmapFile) {
		fseek(bitmapFile, 0xe, 0);
		fread(&bitmapHeader, 1, 0x28, bitmapFile);
		if (!bitmapHeader.biClrUsed) {
			bitmapHeader.biClrUsed = 0x100;
		}
		fseek(bitmapFile, bitmapHeader.biClrUsed * 4 + 0x36, 0);
		if (bitmapHeader.biCompression == 1) {
			rowOffset = 0;
			rowIndex = 0;
			while (rowIndex < abs(bitmapHeader.biHeight)) {
				fread(rlePair, 1, 2, bitmapFile);
				if (!rlePair[0]) {
					switch (rlePair[1]) {
					case 0:
						rowOffset = 0;
						rowIndex++;
						break;
					case 1:
						rowIndex = bitmapHeader.biHeight;
						break;
					case 2:
						fread(rlePair, 1, 2, bitmapFile);
						rowOffset += rlePair[0];
						rowIndex += rlePair[1];
						break;
					default:
						if ((rlePair[1] & 1) == 1) {
							fread(
								(char*) pixelBuffer + bitmapHeader.biWidth * rowIndex + rowOffset,
								rlePair[1] + 1,
								1,
								bitmapFile
							);
						}
						else {
							fread(
								(char*) pixelBuffer + bitmapHeader.biWidth * rowIndex + rowOffset,
								rlePair[1],
								1,
								bitmapFile
							);
						}
						rowOffset += rlePair[1];
						break;
					}
				}
				else {
					memset((char*) pixelBuffer + bitmapHeader.biWidth * rowIndex + rowOffset, rlePair[1], rlePair[0]);
					rowOffset += rlePair[0];
				}
			}
		}
		else {
			fread(pixelBuffer, bitmapHeader.biHeight, bitmapHeader.biWidth, bitmapFile);
		}
		fclose(bitmapFile);
		if (flipRows && bitmapHeader.biHeight > 0) {
			void* temporaryRow;
			int row;
			int halfHeight;
			int lastRow;

			temporaryRow = m_alloc(bitmapHeader.biWidth, str_gfx_tGetBMPData);
			rowIndex = 0;
			halfHeight = bitmapHeader.biHeight / 2;
			if (rowIndex < halfHeight) {
				lastRow = bitmapHeader.biHeight - 1;
				for (; rowIndex < halfHeight; rowIndex++, lastRow--) {
					row = rowIndex;
					memcpy(temporaryRow, (char*) pixelBuffer + bitmapHeader.biWidth * row, bitmapHeader.biWidth);
					memcpy(
						(char*) pixelBuffer + bitmapHeader.biWidth * row,
						(char*) pixelBuffer + bitmapHeader.biWidth * lastRow,
						bitmapHeader.biWidth
					);
					memcpy((char*) pixelBuffer + bitmapHeader.biWidth * lastRow, temporaryRow, bitmapHeader.biWidth);
				}
			}
			m_FreeTracked(temporaryRow);
		}
		return 1;
	}
	return 0;
}
