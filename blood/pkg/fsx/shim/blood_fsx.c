// Headerless C23 shim for filesystem metadata, directory listing, statvfs and
// conservative no-overwrite rename. Uses only POSIX/Linux libc ABI declarations.
#define _GNU_SOURCE
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#ifndef AT_FDCWD
#define AT_FDCWD (-100)
#endif
#ifndef AT_SYMLINK_NOFOLLOW
#define AT_SYMLINK_NOFOLLOW 0x100
#endif
#ifndef RENAME_NOREPLACE
#define RENAME_NOREPLACE 1
#endif

typedef struct {
    uint64_t size;
    uint64_t blocks;
    uint64_t dev;
    uint64_t ino;
    int64_t mtime;
    uint32_t mode;
    int32_t is_dir;
    int32_t is_symlink;
} blood_fsx_stat;

int32_t blood_fsx_lstat(const char *path, blood_fsx_stat *out) {
    if (!path || !out) return 0;
    struct stat st;
    if (lstat(path, &st) != 0) return 0;
    out->size = (uint64_t)st.st_size;
    out->blocks = (uint64_t)st.st_blocks;
    out->dev = (uint64_t)st.st_dev;
    out->ino = (uint64_t)st.st_ino;
    out->mtime = (int64_t)st.st_mtime;
    out->mode = (uint32_t)st.st_mode;
    out->is_dir = S_ISDIR(st.st_mode) ? 1 : 0;
    out->is_symlink = S_ISLNK(st.st_mode) ? 1 : 0;
    return 1;
}

int32_t blood_fsx_statvfs(const char *path, uint64_t *total, uint64_t *avail) {
    if (!path || !total || !avail) return 0;
    struct statvfs v;
    if (statvfs(path, &v) != 0) return 0;
    *total = (uint64_t)v.f_blocks * (uint64_t)v.f_frsize;
    *avail = (uint64_t)v.f_bavail * (uint64_t)v.f_frsize;
    return 1;
}

int32_t blood_fsx_geteuid(void) {
    return (int32_t)geteuid();
}

int64_t blood_fsx_now_secs(void) {
    return (int64_t)time(NULL);
}

// Local calendar days since 1970-01-01 for a unix timestamp (Howard Hinnant's
// days_from_civil on localtime_r's civil fields).
int64_t blood_fsx_local_day(int64_t ts) {
    time_t t = (time_t)ts;
    struct tm tm_buf;
    struct tm *tm = localtime_r(&t, &tm_buf);
    if (!tm) return 0;
    int64_t y = (int64_t)tm->tm_year + 1900;
    int64_t m = (int64_t)tm->tm_mon + 1;
    int64_t d = (int64_t)tm->tm_mday;
    if (m <= 2) y -= 1;
    int64_t era = (y >= 0 ? y : y - 399) / 400;
    int64_t yoe = y - era * 400;
    int64_t mp = (m + 9) % 12;
    int64_t doy = (153 * mp + 2) / 5 + d - 1;
    int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

// Binary listing protocol: repeated records of
//   u32 name_len, u32 flags (bit0 dir, bit1 symlink),
//   u64 size, u64 blocks, u64 dev, i64 mtime, then name_len raw bytes.
// Returns total bytes written, or -1 on error / buffer overflow.
int64_t blood_fsx_list(const char *path, uint8_t *out, size_t cap) {
    if (!path || !out) return -1;
    DIR *d = opendir(path);
    if (!d) return -1;
    int fd = dirfd(d);
    size_t used = 0;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        const char *name = ent->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;
        struct stat st;
        if (fstatat(fd, name, &st, AT_SYMLINK_NOFOLLOW) != 0) continue;
        size_t nlen = strlen(name);
        size_t rec = 4u + 4u + 8u + 8u + 8u + 8u + nlen;
        if (used + rec > cap) { closedir(d); return -1; }
        uint32_t flags = 0u;
        if (S_ISDIR(st.st_mode)) flags |= 1u;
        if (S_ISLNK(st.st_mode)) flags |= 2u;
        uint32_t nl = (uint32_t)nlen;
        memcpy(out + used, &nl, 4); used += 4;
        memcpy(out + used, &flags, 4); used += 4;
        uint64_t size = (uint64_t)st.st_size;
        memcpy(out + used, &size, 8); used += 8;
        uint64_t blocks = (uint64_t)st.st_blocks;
        memcpy(out + used, &blocks, 8); used += 8;
        uint64_t dev = (uint64_t)st.st_dev;
        memcpy(out + used, &dev, 8); used += 8;
        int64_t mtime = (int64_t)st.st_mtime;
        memcpy(out + used, &mtime, 8); used += 8;
        memcpy(out + used, name, nlen); used += nlen;
    }
    closedir(d);
    return (int64_t)used;
}

// Conservative rename: fails if destination exists (RENAME_NOREPLACE).
int32_t blood_fsx_rename_noreplace(const char *from, const char *to) {
    if (!from || !to) return 0;
    struct stat st;
    if (lstat(to, &st) == 0) return 0;
#if defined(SYS_renameat2)
    long rc = syscall(SYS_renameat2, AT_FDCWD, from, AT_FDCWD, to, RENAME_NOREPLACE);
    return rc == 0 ? 1 : 0;
#else
    return rename(from, to) == 0 ? 1 : 0;
#endif
}

// Detached worker thread for background scanning: invokes the Blood-exported
// scan worker with the hot-box handle. The worker frees the handle itself.
extern int32_t blood_arbor_scan_worker(uint64_t handle);

static void *blood_fsx_worker_main(void *arg) {
    (void)blood_arbor_scan_worker((uint64_t)(uintptr_t)arg);
    return NULL;
}

int32_t blood_fsx_spawn_worker(uint64_t handle) {
    pthread_t thread;
    if (pthread_create(&thread, NULL, blood_fsx_worker_main, (void *)(uintptr_t)handle) != 0) return 0;
    pthread_detach(thread);
    return 1;
}
