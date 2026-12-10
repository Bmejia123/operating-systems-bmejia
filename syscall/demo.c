#define _GNU_SOURCE
#include <stdio.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

int main(void) {
    const int calls = 100000;
    struct timespec start, end;
    long parent = 0;
    if (clock_gettime(CLOCK_MONOTONIC, &start) == -1) {
        perror("clock_gettime");
        return 1;
    }
    for (int i = 0; i < calls; i++) {
        parent = syscall(SYS_getppid);
        if (parent == -1) {
            perror("getppid");
            return 1;
        }
    }
    if (clock_gettime(CLOCK_MONOTONIC, &end) == -1) {
        perror("clock_gettime");
        return 1;
    }
    long long elapsed = (end.tv_sec - start.tv_sec) * 1000000000LL
                        + end.tv_nsec - start.tv_nsec;
    printf("Last parent PID: %ld\n", parent);
    printf("%d getppid calls in %lld ns\n", calls, elapsed);
    printf("Average including loop overhead: %.1f ns/call\n", (double)elapsed / calls);
    return 0;
}
