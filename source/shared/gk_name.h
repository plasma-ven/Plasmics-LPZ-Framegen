/* Names this process in the console's process list and records its PID. */
#pragma once
#include <stdio.h>
#include <sys/syscall.h>
#include <unistd.h>

static inline void gk_set_name(const char *name, char *msg, size_t n) {
  syscall(SYS_thr_set_name, -1, name);
  snprintf(msg, n, "%s PID %d", name, (int)getpid());
  FILE *f = fopen("/data/lpz/pids.txt", "a");
  if (f) { fprintf(f, "%s\n", msg); fclose(f); }
}
