char* vfs_ReadCString(void* stream, char* text);
char* strrchr(char*, int);

/* ADDRESS: GOLDDETL 0x004436a0 */
/* ADDRESS: GOLDDE 0x0044f090 */
void d3_ReadMatBumpMap(void* stream, int* material_context)
{
	char texture_path[0x100];
	char* extension;
	char* destination;
	char* source;
	char character;

	vfs_ReadCString(stream, texture_path);
	extension = strrchr(texture_path, '.');
	if (extension != 0) {
		*extension = 0;
	}
	source = texture_path;
	destination = (char*) material_context[4] + material_context[2] * 0xe0 + 0x40;
	do {
		character = *source++;
		*destination++ = character;
	} while (character != 0);
}
