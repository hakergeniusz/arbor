// Headerless C23 shim for filesystem metadata, directory listing, statvfs and
// conservative no-overwrite rename. Uses only POSIX/Linux libc ABI declarations.
#define _GNU_SOURCE
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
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

// ---- Canonical absolute path (realpath) ----

int64_t blood_fsx_realpath(const char *path, uint8_t *out, size_t cap) {
    if (!path || !out || cap == 0) return -1;
    char *resolved = realpath(path, NULL);
    if (!resolved) return -1;
    size_t n = strlen(resolved);
    if (n >= cap) { free(resolved); return -1; }
    memcpy(out, resolved, n);
    out[n] = '\0';
    free(resolved);
    return (int64_t)n;
}

// ---- Conservative restore move with cross-device fallback ----
//
// The common case (a same-device topdir Trash) is an atomic RENAME_NOREPLACE.
// When the trash lives on another filesystem (e.g. a foreign mount fell back
// to the home Trash, or vice versa), rename(2) fails with EXDEV. We then copy
// the item into a unique staging name in the destination parent and publish it
// with an atomic no-replace rename, so an existing destination is never
// overwritten and a failed copy never leaves partial data at the final path.

static int fsx_copy_tree(const char *src, const char *dst);

static int fsx_copy_regular(const char *src, const char *dst, mode_t mode) {
    int in = open(src, O_RDONLY | O_NOFOLLOW);
    if (in < 0) return 0;
    int out = open(dst, O_WRONLY | O_CREAT | O_EXCL, mode & 07777);
    if (out < 0) { close(in); return 0; }
    char buf[65536];
    int ok = 1;
    for (;;) {
        ssize_t r = read(in, buf, sizeof(buf));
        if (r < 0) { ok = 0; break; }
        if (r == 0) break;
        size_t off = 0;
        while (off < (size_t)r) {
            ssize_t w = write(out, buf + off, (size_t)r - off);
            if (w <= 0) { ok = 0; break; }
            off += (size_t)w;
        }
        if (!ok) break;
    }
    if (ok && fchmod(out, mode & 07777) != 0) { /* mode is best-effort */ }
    if (close(in) != 0) ok = 0;
    if (close(out) != 0) ok = 0;
    if (!ok) (void)unlink(dst);
    return ok;
}

static int fsx_copy_tree(const char *src, const char *dst) {
    struct stat st;
    if (lstat(src, &st) != 0) return 0;
    if (S_ISLNK(st.st_mode)) {
        size_t cap = (size_t)st.st_size + 1;
        char *target = malloc(cap);
        if (!target) return 0;
        ssize_t n = readlink(src, target, cap);
        if (n < 0) { free(target); return 0; }
        target[n] = '\0';
        int rc = symlink(target, dst);
        free(target);
        return rc == 0;
    }
    if (S_ISDIR(st.st_mode)) {
        if (mkdir(dst, st.st_mode & 07777) != 0) return 0; // strict: never merge
        DIR *d = opendir(src);
        if (!d) return 0;
        int ok = 1;
        struct dirent *ent;
        while ((ent = readdir(d)) != NULL) {
            const char *name = ent->d_name;
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;
            char *cs = NULL;
            char *cd = NULL;
            if (asprintf(&cs, "%s/%s", src, name) < 0 ||
                asprintf(&cd, "%s/%s", dst, name) < 0) {
                free(cs);
                free(cd);
                ok = 0;
                break;
            }
            if (!fsx_copy_tree(cs, cd)) {
                free(cs);
                free(cd);
                ok = 0;
                break;
            }
            free(cs);
            free(cd);
        }
        closedir(d);
        return ok;
    }
    if (S_ISREG(st.st_mode)) return fsx_copy_regular(src, dst, st.st_mode);
    if (S_ISFIFO(st.st_mode)) return mkfifo(dst, st.st_mode & 07777) == 0;
    // Sockets and device nodes are not user-data trees Arbor restores.
    return 0;
}

// Recursively remove a tree without following symlinks. Used only on paths the
// restore flow itself created or on the trash copy being consumed.
int32_t blood_fsx_remove_tree(const char *path) {
    if (!path || !*path) return 0;
    struct stat st;
    if (lstat(path, &st) != 0) return 0;
    if (S_ISDIR(st.st_mode)) {
        DIR *d = opendir(path);
        if (!d) return 0;
        struct dirent *ent;
        while ((ent = readdir(d)) != NULL) {
            const char *name = ent->d_name;
            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;
            char *child = NULL;
            if (asprintf(&child, "%s/%s", path, name) < 0) continue;
            (void)blood_fsx_remove_tree(child);
            free(child);
        }
        closedir(d);
        return rmdir(path) == 0 ? 1 : 0;
    }
    return unlink(path) == 0 ? 1 : 0;
}

static char *fsx_parent_dir(const char *path) {
    const char *slash = strrchr(path, '/');
    if (!slash) return strdup(".");
    if (slash == path) return strdup("/");
    return strndup(path, (size_t)(slash - path));
}

// Returns 1 on same-filesystem rename, 2 after cross-device copy+remove,
// 0 when the destination exists or the restore could not be completed.
int32_t blood_fsx_restore_move(const char *from, const char *to) {
    if (!from || !to || !*from || !*to) return 0;
    struct stat st;
    if (lstat(to, &st) == 0) return 0; // conservative: never overwrite

    long rc = syscall(SYS_renameat2, AT_FDCWD, from, AT_FDCWD, to, RENAME_NOREPLACE);
    if (rc == 0) return 1;
    if (errno != EXDEV) return 0;

    // Cross-device: stage a copy next to the destination, then publish atomically.
    char *parent = fsx_parent_dir(to);
    if (!parent) return 0;
    const char *sep = (parent[0] == '/' && parent[1] == '\0') ? "" : "/";
    char *stage = NULL;
    for (int attempt = 0; attempt < 32; attempt++) {
        if (asprintf(&stage, "%s%s.arbor-restore-%ld-%d", parent, sep,
                     (long)getpid(), attempt) < 0) {
            stage = NULL;
            break;
        }
        struct stat sg;
        if (lstat(stage, &sg) != 0) break; // unique absent staging name
        free(stage);
        stage = NULL;
    }
    free(parent);
    if (!stage) return 0;

    if (!fsx_copy_tree(from, stage)) {
        (void)blood_fsx_remove_tree(stage);
        free(stage);
        return 0;
    }
    if (syscall(SYS_renameat2, AT_FDCWD, stage, AT_FDCWD, to, RENAME_NOREPLACE) != 0) {
        (void)blood_fsx_remove_tree(stage);
        free(stage);
        return 0;
    }
    free(stage);
    // The destination is now complete. Removing the trash copy is best effort:
    // a failure leaves an extra copy in the Trash but loses no user data.
    (void)blood_fsx_remove_tree(from);
    return 2;
}
