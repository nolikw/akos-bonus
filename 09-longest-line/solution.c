#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 2) return 1;

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) return 1;

    struct stat st;
    if (fstat(fd, &st) == -1 || !S_ISREG(st.st_mode)) {
        close(fd);
        return 1;
    }

    size_t size = st.st_size;

    if (size == 0) {
        if (close(fd) == -1) return 1;
        puts("0 0");
        return 0;
    }

    char *data = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (close(fd) == -1 || data == MAP_FAILED) return 1;

    size_t line = 1, len = 0;
    size_t best_line = 1, max_len = 0;

    for (size_t i = 0; i < size; i++) {
        if (data[i] == '\n') {
            line++;
            len = 0;
        } else {
            len++;
            if (len > max_len) {
                max_len = len;
                best_line = line;
            }
        }
    }

    if (munmap(data, size) == -1) return 1;

    printf("%zu %zu\n", best_line, max_len);
    return 0;
}
