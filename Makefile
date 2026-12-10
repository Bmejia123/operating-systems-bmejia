CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

.PHONY: all clean
all: fork-exec/demo syscall/demo threads/demo

fork-exec/demo syscall/demo: %: %.c
	$(CC) $(CFLAGS) $< -o $@

threads/demo: threads/demo.c
	$(CC) $(CFLAGS) -pthread $< -o $@

clean:
	$(RM) fork-exec/demo syscall/demo threads/demo
