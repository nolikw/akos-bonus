#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    char buf[4096];
    int prev_space = 0;

    while (1) {
        ssize_t n = read(0, buf, sizeof(buf));

        if (n == 0) return 0;

        if (n < 0) {
            if (errno == EINTR) continue;
            return 1;
        }

        ssize_t len = 0;

        for (ssize_t i = 0; i < n; i++) {
            if (buf[i] == ' ' && prev_space) continue;

            prev_space = (buf[i] == ' ');
            buf[len++] = buf[i];
        }

        ssize_t written = 0;

        while (written < len) {
            ssize_t k = write(1, buf + written, len - written);

            if (k < 0 && errno == EINTR) continue;
            if (k <= 0) return 1;

            written += k;
        }
    }
}
