#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s command [arguments...]\n", argv[0]);
        return 2;
    }
    pid_t child = fork();
    if (child < 0) {
        perror("fork");
        return 1;
    }
    if (child == 0) {
        printf("Child %ld is starting %s\n", (long)getpid(), argv[1]);
        fflush(stdout);
        execvp(argv[1], &argv[1]);
        perror("execvp");
        _exit(127);
    }
    int status;
    while (waitpid(child, &status, 0) < 0) {
        if (errno == EINTR) continue;
        perror("waitpid");
        return 1;
    }
    if (WIFEXITED(status)) {
        printf("Parent %ld saw child exit with %d\n", (long)getpid(), WEXITSTATUS(status));
        return WEXITSTATUS(status);
    }
    printf("Child stopped by signal %d\n", WTERMSIG(status));
    return 128 + WTERMSIG(status);
}
