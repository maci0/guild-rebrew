extern int g_6333fc;

int __cdecl vfs_Tfopen(char *filename, char *mode, int flags);
int __cdecl vfs_ReadData(void *buffer, int size, int count, int stream);
int __cdecl vfs_ReadByte(int stream, void *buffer);
int __cdecl vfs_ReadDword(int stream, void *buffer);
int __cdecl CloseVfsStream(int stream);
/* ADDRESS: GOLD 0x004506e0 */
unsigned char __cdecl vfs_IsVersion2File(char *filename)
{
    int header;
    int value;
    int fp;
    unsigned char ret;

    ret = 1;
    fp = vfs_Tfopen(filename, "rb", g_6333fc);
    if (fp) {
        vfs_ReadData(&header, 4, 1, fp);
        vfs_ReadByte(fp, (char *)&filename);
        vfs_ReadDword(fp, &value);
        vfs_ReadByte(fp, (char *)&filename);
        vfs_ReadDword(fp, &value);
        vfs_ReadByte(fp, (char *)&filename);
        if (*(char *)&filename == 2) {
            vfs_ReadByte(fp, (char *)&filename);
            if ((*(char *)&filename & 2) == 2)
                ret = 0;
        }
        CloseVfsStream(fp);
    }
    return ret;
}
