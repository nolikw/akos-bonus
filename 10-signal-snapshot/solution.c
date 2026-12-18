#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <sys/signalfd.h>
#include <unistd.h>

int main(void) {
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    sigaddset(&mask, SIGTERM);

    if (sigprocmask(SIG_BLOCK, &mask, NULL) == -1) {
        return 1;
    }

    int fd = signalfd(-1, &mask, 0);

    if (fd == -1) {
        return 1;
    }

    printf("%d\n", getpid());
    fflush(stdout);

    int count = 0;
    struct signalfd_siginfo info;

    while (1) {
        ssize_t n = read(fd, &info, sizeof(info));

        if (n == -1 && errno == EINTR) continue;

        if (n != sizeof(info)) {
            close(fd);
            return 1;
        }

        if (info.ssi_signo == SIGTERM) break;

        if (info.ssi_signo == SIGUSR1) {
            count++;
            printf("%d\n", count);
            fflush(stdout);
        }
    }

    close(fd);
    return 0;
}
