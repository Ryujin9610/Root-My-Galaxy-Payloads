#define _GNU_SOURCE

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define MAX_CHILDREN 256
#define MAX_HOLD_FDS 32
#define MAX_SECONDS 120

static volatile sig_atomic_t stop_requested;

struct cohort {
  pid_t pids[MAX_CHILDREN];
  size_t count;
  int release_fd;
};

static void on_stop(int signal_number) {
  (void)signal_number;
  stop_requested = 1;
}

static int install_signal_handlers(void) {
  struct sigaction action;
  memset(&action, 0, sizeof(action));
  action.sa_handler = on_stop;
  sigemptyset(&action.sa_mask);
  return sigaction(SIGINT, &action, NULL) == 0 &&
         sigaction(SIGTERM, &action, NULL) == 0;
}

static int sleep_bounded(unsigned seconds) {
  struct timespec remaining = {.tv_sec = 1, .tv_nsec = 0};
  for (unsigned elapsed = 0; elapsed < seconds && !stop_requested; elapsed++) {
    remaining.tv_sec = 1;
    remaining.tv_nsec = 0;
    while (nanosleep(&remaining, &remaining) < 0 && errno == EINTR &&
           !stop_requested) {
    }
  }
  return stop_requested ? -1 : 0;
}

static int write_byte(int fd, char value) {
  for (;;) {
    ssize_t written = write(fd, &value, 1);
    if (written == 1)
      return 0;
    if (written < 0 && errno == EINTR)
      continue;
    return -1;
  }
}

static int read_byte_timeout(int fd, unsigned timeout_ms) {
  struct pollfd descriptor = {.fd = fd, .events = POLLIN};
  int result;
  do {
    result = poll(&descriptor, 1, (int)timeout_ms);
  } while (result < 0 && errno == EINTR && !stop_requested);
  if (result <= 0 || !(descriptor.revents & POLLIN))
    return -1;

  char value;
  ssize_t received;
  do {
    received = read(fd, &value, 1);
  } while (received < 0 && errno == EINTR && !stop_requested);
  return received == 1 ? 0 : -1;
}

static void child_wait_for_release(int ready_fd, int release_fd,
                                   pid_t expected_parent,
                                   unsigned watchdog_seconds) {
  if (prctl(PR_SET_PDEATHSIG, SIGKILL) < 0 || getppid() != expected_parent)
    _exit(120);

  void *page = mmap(NULL, (size_t)sysconf(_SC_PAGESIZE), PROT_READ | PROT_WRITE,
                    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (page == MAP_FAILED)
    _exit(121);
  *((volatile unsigned char *)page) = 0x5a;

  if (write_byte(ready_fd, 'R') < 0)
    _exit(122);
  close(ready_fd);

  alarm(watchdog_seconds);
  char release_token;
  ssize_t result;
  do {
    result = read(release_fd, &release_token, 1);
  } while (result < 0 && errno == EINTR);
  close(release_fd);
  _exit(result == 1 ? 0 : 123);
}

static int start_cohort(size_t requested, unsigned watchdog_seconds,
                        struct cohort *cohort) {
  int ready_pipe[2] = {-1, -1};
  int release_pipe[2] = {-1, -1};
  memset(cohort, 0, sizeof(*cohort));
  cohort->release_fd = -1;

  if (pipe(ready_pipe) < 0 || pipe(release_pipe) < 0) {
    perror("pipe");
    goto fail;
  }

  pid_t expected_parent = getpid();
  for (size_t i = 0; i < requested; i++) {
    pid_t child = fork();
    if (child < 0) {
      perror("fork");
      break;
    }
    if (child == 0) {
      close(ready_pipe[0]);
      close(release_pipe[1]);
      child_wait_for_release(ready_pipe[1], release_pipe[0], expected_parent,
                             watchdog_seconds);
    }

    cohort->pids[cohort->count++] = child;
    if (read_byte_timeout(ready_pipe[0], 10000) < 0) {
      fprintf(stderr, "child readiness timeout at index %zu\n", i);
      break;
    }
  }

  close(ready_pipe[0]);
  close(ready_pipe[1]);
  close(release_pipe[0]);
  cohort->release_fd = release_pipe[1];
  return cohort->count == requested ? 0 : -1;

fail:
  if (ready_pipe[0] >= 0)
    close(ready_pipe[0]);
  if (ready_pipe[1] >= 0)
    close(ready_pipe[1]);
  if (release_pipe[0] >= 0)
    close(release_pipe[0]);
  if (release_pipe[1] >= 0)
    close(release_pipe[1]);
  return -1;
}

static size_t release_and_reap(struct cohort *cohort) {
  size_t reaped = 0;
  if (cohort->release_fd >= 0) {
    for (size_t i = 0; i < cohort->count; i++) {
      if (write_byte(cohort->release_fd, 'X') < 0)
        break;
    }
    close(cohort->release_fd);
    cohort->release_fd = -1;
  }

  for (size_t i = 0; i < cohort->count; i++) {
    int status = 0;
    pid_t result;
    do {
      result = waitpid(cohort->pids[i], &status, 0);
    } while (result < 0 && errno == EINTR);
    if (result == cohort->pids[i] && WIFEXITED(status) &&
        WEXITSTATUS(status) == 0)
      reaped++;
  }
  return reaped;
}

static int run_hold(size_t requested, unsigned hold_seconds) {
  struct cohort cohort;
  int mem_fds[MAX_HOLD_FDS];
  size_t opened = 0;
  size_t open_failures = 0;
  size_t reaped = 0;
  for (size_t i = 0; i < MAX_HOLD_FDS; i++)
    mem_fds[i] = -1;

  if (start_cohort(requested, MAX_SECONDS + 30, &cohort) < 0 &&
      cohort.count == 0)
    return 2;

  for (size_t i = 0; i < cohort.count; i++) {
    char path[64];
    snprintf(path, sizeof(path), "/proc/%ld/mem", (long)cohort.pids[i]);
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
      fprintf(stderr, "open %s failed: %s\n", path, strerror(errno));
      open_failures++;
      continue;
    }
    mem_fds[opened++] = fd;
  }

  reaped = release_and_reap(&cohort);
  printf("HOLD_READY uid=%ld children=%zu descriptors=%zu open_failures=%zu reaped=%zu duration_s=%u\n",
         (long)getuid(), cohort.count, opened, open_failures, reaped,
         hold_seconds);
  fflush(stdout);

  int sleep_result = sleep_bounded(hold_seconds);
  size_t closed = 0;
  for (size_t i = 0; i < opened; i++) {
    if (mem_fds[i] >= 0 && close(mem_fds[i]) == 0)
      closed++;
  }
  printf("HOLD_DONE descriptors=%zu closed=%zu interrupted=%d\n", opened,
         closed, sleep_result < 0);
  fflush(stdout);
  return opened == requested && open_failures == 0 && reaped == cohort.count &&
                 closed == opened
             ? 0
             : 3;
}

static int run_immediate_close(size_t requested, unsigned watch_seconds) {
  struct cohort cohort;
  int mem_fds[MAX_HOLD_FDS];
  size_t opened = 0;
  size_t open_failures = 0;
  size_t closed = 0;
  size_t reaped = 0;
  for (size_t i = 0; i < MAX_HOLD_FDS; i++)
    mem_fds[i] = -1;

  if (start_cohort(requested, MAX_SECONDS + 30, &cohort) < 0 &&
      cohort.count == 0)
    return 2;

  for (size_t i = 0; i < cohort.count; i++) {
    char path[64];
    snprintf(path, sizeof(path), "/proc/%ld/mem", (long)cohort.pids[i]);
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
      fprintf(stderr, "open %s failed: %s\n", path, strerror(errno));
      open_failures++;
      continue;
    }
    mem_fds[opened++] = fd;
  }

  for (size_t i = 0; i < opened; i++) {
    if (close(mem_fds[i]) == 0)
      closed++;
    mem_fds[i] = -1;
  }
  reaped = release_and_reap(&cohort);

  printf("CLOSE_READY uid=%ld children=%zu descriptors_opened=%zu open_failures=%zu descriptors_closed=%zu reaped=%zu watch_s=%u\n",
         (long)getuid(), cohort.count, opened, open_failures, closed, reaped,
         watch_seconds);
  fflush(stdout);

  int sleep_result = sleep_bounded(watch_seconds);
  printf("CLOSE_DONE descriptors_opened=%zu descriptors_closed=%zu reaped=%zu interrupted=%d\n",
         opened, closed, reaped, sleep_result < 0);
  fflush(stdout);
  return opened == requested && open_failures == 0 && closed == opened &&
                 reaped == cohort.count
             ? 0
             : 3;
}

static int run_burst(size_t requested, unsigned hold_seconds) {
  struct cohort cohort;
  if (start_cohort(requested, MAX_SECONDS + 30, &cohort) < 0 &&
      cohort.count == 0)
    return 2;

  printf("BURST_READY uid=%ld children=%zu requested=%zu hold_s=%u\n",
         (long)getuid(), cohort.count, requested, hold_seconds);
  fflush(stdout);
  int sleep_result = sleep_bounded(hold_seconds);
  size_t reaped = release_and_reap(&cohort);
  printf("BURST_DONE children=%zu reaped=%zu interrupted=%d\n", cohort.count,
         reaped, sleep_result < 0);
  fflush(stdout);
  return cohort.count == requested && reaped == cohort.count ? 0 : 3;
}

static int parse_unsigned(const char *text, unsigned long *value) {
  char *end = NULL;
  errno = 0;
  unsigned long parsed = strtoul(text, &end, 10);
  if (errno || !text[0] || !end || *end)
    return -1;
  *value = parsed;
  return 0;
}

int main(int argc, char **argv) {
  unsigned long count = 0;
  unsigned long seconds = 0;
  if (!install_signal_handlers()) {
    perror("sigaction");
    return 1;
  }

  if (argc != 4 || parse_unsigned(argv[2], &count) < 0 ||
      parse_unsigned(argv[3], &seconds) < 0) {
    fprintf(stderr,
            "usage: %s hold|close <1..%d> <1..%d> | burst <1..%d> <1..%d>\n",
            argv[0], MAX_HOLD_FDS, MAX_SECONDS, MAX_CHILDREN, MAX_SECONDS);
    return 1;
  }
  if (seconds == 0 || seconds > MAX_SECONDS)
    return 1;

  if (strcmp(argv[1], "hold") == 0 && count > 0 && count <= MAX_HOLD_FDS)
    return run_hold((size_t)count, (unsigned)seconds);
  if (strcmp(argv[1], "close") == 0 && count > 0 && count <= MAX_HOLD_FDS)
    return run_immediate_close((size_t)count, (unsigned)seconds);
  if (strcmp(argv[1], "burst") == 0 && count > 0 && count <= MAX_CHILDREN)
    return run_burst((size_t)count, (unsigned)seconds);

  fprintf(stderr, "requested count exceeds the selected mode's bound\n");
  return 1;
}
