#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <zlib.h>

#ifdef __cplusplus
extern "C"
{
#endif

static unsigned long oct(const char *s, size_t n) {
    unsigned long v = 0;
    for (size_t i = 0; i < n && s[i]; i++)
        if (s[i] >= '0' && s[i] <= '7') v = (v << 3) | (unsigned)(s[i] - '0');
    return v;
}

static void mkdirat_parents(int dir_fd, const char *path) {
    char tmp[4096];
    snprintf(tmp, sizeof(tmp), "%s", path);
    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            mkdirat(dir_fd, tmp, 0755);
            *p = '/';
        }
    }
}

int extract_targz_to_dirfd(const void *gz_buf, size_t gz_len, int dir_fd) {
    z_stream z = {0};
    if (inflateInit2(&z, 15 + 16) != Z_OK) return -1;

    size_t cap = gz_len * 2 + 4096;
    unsigned char *tar = malloc(cap);
    if (!tar) { inflateEnd(&z); return -1; }

    z.next_in = (Bytef *)gz_buf;
    z.avail_in = (uInt)gz_len;
    int ret;
    do {
        if (z.total_out == cap) {
            cap *= 2;
            unsigned char *t = realloc(tar, cap);
            if (!t) { free(tar); inflateEnd(&z); return -1; }
            tar = t;
        }
        z.next_out = tar + z.total_out;
        z.avail_out = (uInt)(cap - z.total_out);
        ret = inflate(&z, Z_NO_FLUSH);
    } while (ret == Z_OK);
    inflateEnd(&z);
    if (ret != Z_STREAM_END) { free(tar); return -1; }

    for (size_t i = 0; i + 512 <= z.total_out; ) {
        const unsigned char *h = tar + i;
        if (!h[0]) break;

        char name[256];
        snprintf(name, sizeof(name), "%.100s", (const char *)h);
        unsigned long sz = oct((const char *)(h + 124), 12);
        mode_t mode = (mode_t)oct((const char *)(h + 100), 8);
        char type = (char)h[156];
        i += 512;

        if (!strstr(name, "..") && name[0] != '/') {
            if (type == '5') {
                mkdirat(dir_fd, name, 0755);
                mkdirat_parents(dir_fd, name);
            } else if (type == '0' || type == '\0') {
                mkdirat_parents(dir_fd, name);
                int fd = openat(dir_fd, name, O_WRONLY | O_CREAT | O_TRUNC, mode ? mode : 0644);
                if (fd >= 0) {
                    write(fd, tar + i, sz);
                    close(fd);
                }
            }
        }
        i += ((sz + 511) / 512) * 512;
    }

    free(tar);
    return 0;
}

#ifdef __cplusplus
}
#endif