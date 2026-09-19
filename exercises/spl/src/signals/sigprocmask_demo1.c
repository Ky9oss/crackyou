#include "common_hdrs.h"

void catch_sigint(int signum) /* Signal handler for SIGINT */
{
  printf(" Caught SIGINT\n"); /* UNSAFE */
}

int main(int argc, char *argv[]) {
  int i;
  sigset_t blocked_set;
  if (SIG_ERR == signal(SIGINT, catch_sigint))
    fatal_error(errno, "signal()");
  /* Create a signal set with just SIGINT, and block with it. */
  sigemptyset(&blocked_set);
  sigaddset(&blocked_set, SIGINT);
  if (-1 == sigprocmask(SIG_BLOCK, &blocked_set, NULL))
    fatal_error(errno, "sigprocmask()");
  printf("SIGINT is blocked; sleeping for 5 seconds."
         " Try entering a few CTRL-Cs.\n");
  for (i = 1; i <= 1000; i++)
    usleep(5000);
  if (-1 == sigprocmask(SIG_UNBLOCK, &blocked_set, NULL))
    fatal_error(errno, "sigprocmask()");
  printf("SIGINT is no longer blocked. Enter a few CTRL-Cs.\n");
  for (i = 1; i <= 5; i++)
    usleep(800000);
  return 0;
}
