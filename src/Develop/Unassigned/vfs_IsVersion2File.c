extern int vfs_RootDir;

int vfs_Tfopen(char *filename, char *mode, int flags);
int vfs_ReadData(void *buffer, int size, int count, int stream);
int vfs_ReadByte(int stream, void *buffer);
int vfs_ReadDword(int stream, void *buffer);
int CloseVfsStream(int stream);
/* ADDRESS: GOLD 0x004506e0 */
unsigned char vfs_IsVersion2File(char *filename)
{
    int header;
    int value;
    int fp;
    unsigned char ret;

    ret = 1;
    fp = vfs_Tfopen(filename, "rb", vfs_RootDir);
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
