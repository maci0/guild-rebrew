int __cdecl vfs_ReadData(void* buf, int size, int count, void* stream);
int __cdecl vfs_ReadStreamToken(void* stream);
int __cdecl vfs_ReadDword(void* stream, void* dst);
int __cdecl fcn_0044eee0(void* stream, void* table, int kind, int extra);

/* ADDRESS: GOLD 0x0044f860 */
void __cdecl fcn_0044f860(void* stream, int value)
{
    void* saved;
    int field;

    saved = stream;
    vfs_ReadData(&stream, 4, 1, saved);
    if (vfs_ReadStreamToken(saved) == 0x2e) {
        vfs_ReadDword(saved, &field);
        fcn_0044eee0(saved, (char*)0x5fc890, 7, value);
    }
}
