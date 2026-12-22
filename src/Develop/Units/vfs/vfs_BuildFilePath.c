#include <string.h>

/* Inferred name: builds a file or directory path up to a stop ancestor. */
/* ADDRESS: GOLDDE 0x0042fa10 */
char* vfs_FormatFilePath(unsigned int* file, char* rootDirectory, char* stopDirectory, char* outputPath)
{
	char buf[0x100];
	char* currentDirectory;
	char** directoryLink;
	char* stopCandidate;

	if (rootDirectory == 0) {
		return 0;
	}
	if (rootDirectory != stopDirectory) {
		strcpy(outputPath, rootDirectory);
		if (file != 0) {
			strcat(outputPath, (char*) *file);
			directoryLink = (char**) (rootDirectory + 0x110);
			if (*directoryLink == 0) {
				goto done;
			}
			do {
				currentDirectory = *directoryLink;
				stopCandidate = stopDirectory;
				if (currentDirectory == stopCandidate) {
					goto done;
				}
				strcpy(buf, currentDirectory);
				strcat(buf, outputPath);
				strcpy(outputPath, buf);
				directoryLink = (char**) (currentDirectory + 0x110);
			} while (*(char**) (currentDirectory + 0x110) != 0);
			return outputPath;
		}
		else {
			outputPath[strlen(outputPath) - 1] = '\0';
			directoryLink = (char**) (rootDirectory + 0x110);
			if (*directoryLink == 0) {
				goto done;
			}
			do {
				currentDirectory = *directoryLink;
				stopCandidate = stopDirectory;
				if (currentDirectory == stopCandidate) {
					goto done;
				}
				strcpy(buf, currentDirectory);
				strcat(buf, outputPath);
				strcpy(outputPath, buf);
				directoryLink = (char**) (currentDirectory + 0x110);
			} while (*(char**) (currentDirectory + 0x110) != 0);
			return outputPath;
		}
	}
	strcpy(outputPath, (char*) *file);
done:
	return outputPath;
}
