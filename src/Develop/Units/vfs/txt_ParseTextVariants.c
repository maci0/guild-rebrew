#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdio.h>
extern char* txt_TextBuffer;
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/vfs/vfs.h"

#include <string.h>

#pragma intrinsic(memset, strlen, strcpy, strcat)

/* ADDRESS: GOLD 0x0042c4b0 */
/* ADDRESS: GOLDTL 0x0042b810 */
/* ADDRESS: GOLDDETL 0x004257a0 */
/* ADDRESS: GOLDDE 0x0042c4b0 */
int txt_ParseTextVariants(char* text, int index)
{
	char suffixText[128];
	char secondVariantText[128];
	char firstVariantText[128];
	char commonText[128];
	char tokenCopy[256];
	char firstVariantEntries[4][160];
	char secondVariantEntries[4][160];
	unsigned char count;
	unsigned char kind;
	char* currentToken;
	char* trimmedToken;
	char* openBracket;
	char* variantSeparator;
	char* closeBracket;
	int i;

	memset(firstVariantEntries, 0, sizeof(firstVariantEntries));
	memset(secondVariantEntries, 0, sizeof(secondVariantEntries));
	memset(firstVariantText, 0, sizeof(firstVariantText));
	memset(secondVariantText, 0, sizeof(secondVariantText));
	kind = 0;
	count = 0;
	suffixText[0] = 0;
	commonText[0] = 0;
	currentToken = strtok(text, ",\";\n");
	while (currentToken != 0) {
		if (count == 0) {
			strcpy(tokenCopy, currentToken);
			trimmedToken = txt_SkipLeadingSpaces(tokenCopy);
			txt_TrimTrailingSpaces(trimmedToken);
			if (strcmpi(trimmedToken, "(m)") == 0) {
				kind = 0;
			}
			else if (strcmpi(trimmedToken, "(w)") == 0) {
				kind = 1;
			}
			else if (strcmpi(trimmedToken, "(s)") == 0) {
				kind = 2;
			}
		}
		else {
			trimmedToken = txt_SkipLeadingSpaces(currentToken);
			if (trimmedToken != 0) {
				txt_TrimTrailingSpaces(trimmedToken);
				openBracket = strchr(trimmedToken, '[');
				if (openBracket == 0) {
					strcpy(commonText, trimmedToken);
				}
				else {
					if (openBracket != trimmedToken) {
						memset(commonText, 0, sizeof(commonText));
						strncpy(commonText, trimmedToken, (openBracket - trimmedToken));
					}
					variantSeparator = strchr(openBracket, '/');
					if (variantSeparator != 0) {
						openBracket++;
						memset(firstVariantText, 0, sizeof(firstVariantText));
						strncpy(firstVariantText, openBracket, (variantSeparator - openBracket) - 1);
						closeBracket = strchr(variantSeparator, ']');
						if (closeBracket == 0) {
							return 0;
						}
						variantSeparator++;
						memset(secondVariantText, 0, sizeof(secondVariantText));
						strncpy(secondVariantText, variantSeparator, (closeBracket - variantSeparator) - 1);
						currentToken = closeBracket + 1;
						if (strlen(currentToken) != 0) {
							memset(suffixText, 0, sizeof(suffixText));
							strcpy(suffixText, currentToken);
						}
					}
					else {
						closeBracket = strchr(openBracket, ']');
						if (closeBracket == 0) {
							return 0;
						}
						openBracket++;
						memset(firstVariantText, 0, sizeof(firstVariantText));
						strncpy(firstVariantText, openBracket, (closeBracket - openBracket) - 1);
						openBracket++;
						memset(secondVariantText, 0, sizeof(secondVariantText));
						strncpy(secondVariantText, openBracket, (closeBracket - openBracket) - 1);
						currentToken = closeBracket + 1;
						if (strlen(currentToken) != 0) {
							memset(suffixText, 0, sizeof(suffixText));
							strcpy(suffixText, currentToken);
						}
					}
				}
				sprintf(firstVariantEntries[count - 1], "%s%s%s", commonText, firstVariantText, suffixText);
				sprintf(secondVariantEntries[count - 1], "%s%s%s", commonText, secondVariantText, suffixText);
			}
		}
		currentToken = strtok(0, ",\";\n");
		count++;
	}
	for (i = 0; i < 4; i++) {
		strcat(firstVariantEntries[i], "|");
		strcat((char*) ((int) txt_TextBuffer + (txt_EntryCount << 12)), firstVariantEntries[i]);
		txt_TextBufferSize = txt_TextBufferSize + strlen(firstVariantEntries[i]);
	}
	for (i = 0; i < 4; i++) {
		strcat(secondVariantEntries[i], "|");
		strcat((char*) ((int) txt_TextBuffer + (txt_EntryCount << 12)), secondVariantEntries[i]);
		txt_TextBufferSize = txt_TextBufferSize + strlen(secondVariantEntries[i]);
	}
	txt_EntryVariantKinds[txt_EntryCount] = kind;
	sprintf(
		txt_TextRecords[txt_EntryCount],
		"%s+%i",
		txt_FullLabelNames[index - 1],
		txt_EntryCount - txt_LabelEntryIndices[index - 1]
	);
	txt_TextBufferSize = txt_TextBufferSize + 1;
	txt_EntryCount = txt_EntryCount + 1;
	return 1;
}
