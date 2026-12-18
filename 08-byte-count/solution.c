#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc < 2) return 1;

    int fd[2];
    if (pipe(fd) == -1) return 1;

    pid_t pid = fork();
    if (pid == -1) return 1;

    if (pid == 0) {
        close(fd[0]);

        if (dup2(fd[1], STDOUT_FILENO) == -1) _exit(127);
        close(fd[1]);

        execvp(argv[1], argv + 1);
        _exit(127);
    }

    close(fd[1]);

    char buf[4096];
    uint64_t bytes = 0;
    ssize_t n;

    while (1) {
        n = read(fd[0], buf, sizeof(buf));

        if (n == -1 && errno == EINTR) continue;
        if (n <= 0) break;

        bytes += n;
    }

    close(fd[0]);

    int status;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) return 1;
    }

    if (n == -1) return 1;

    int code;

    if (WIFEXITED(status)) {
        code = WEXITSTATUS(status);
    } else {
        code = 128 + WTERMSIG(status);
    }

    printf("%" PRIu64 " %d\n", bytes, code);
    return 0;
}
