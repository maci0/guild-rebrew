/* Readonly strings retained by the original shared modules. */

#if defined(REBREW_SERVER) || defined(REBREW_SERVERDE)
__declspec(selectany) const char vfs_ArchiveExtensions[] = ".BIN5\0.BIN4\0.BIN3\0.BIN2\0.BIN1\0.BIN0\0.BIN";
#endif
