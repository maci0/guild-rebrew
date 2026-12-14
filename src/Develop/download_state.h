#ifndef DOWNLOAD_STATE_H
#define DOWNLOAD_STATE_H

/* Bulk-transfer counters and eight per-player progress slots form one block. */
struct DOWNLOAD_STATE {
    unsigned int total_size;
    unsigned int received;
    unsigned int slots[8];
    unsigned int buffer;
};
extern struct DOWNLOAD_STATE srv_DownloadState;
/* Field views of srv_DownloadState; names match the alias rows in
 * rebrew-data.toml.  Do not also declare them as externs (see
 * rebrew_globals.h): the macros would rewrite those declarations. */
#define g_download_total_size srv_DownloadState.total_size
#define srv_DownloadReceivedBytes srv_DownloadState.received
#define g_download_slots srv_DownloadState.slots
#define g_download_buffer srv_DownloadState.buffer

#endif /* DOWNLOAD_STATE_H */
