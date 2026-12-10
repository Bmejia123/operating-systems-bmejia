#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { WORKERS = 4, ITEMS = 25000 };
static int completed = 0;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void check(int error, const char *operation) {
    if (error) {
        fprintf(stderr, "%s: %s\n", operation, strerror(error));
        exit(1);
    }
}

static void *worker(void *unused) {
    (void)unused;
    for (int i = 0; i < ITEMS; i++) {
        check(pthread_mutex_lock(&lock), "lock");
        completed++;
        check(pthread_mutex_unlock(&lock), "unlock");
    }
    return NULL;
}

int main(void) {
    pthread_t threads[WORKERS];
    for (int i = 0; i < WORKERS; i++)
        check(pthread_create(&threads[i], NULL, worker, NULL), "create");
    for (int i = 0; i < WORKERS; i++)
        check(pthread_join(threads[i], NULL), "join");
    check(pthread_mutex_destroy(&lock), "destroy");
    printf("%d threads x %d items = %d expected\n", WORKERS, ITEMS, WORKERS * ITEMS);
    printf("Completed: %d\n", completed);
    return completed == WORKERS * ITEMS ? 0 : 1;
}
