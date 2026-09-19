#include "common_hdrs.h"
#include <termios.h>

int main(int argc, char *argv[]) {
  struct termios tm;

  if (1 != isatty(STDIN_FILENO)) {
    fatal_error(errno, "It's not a terminal!");
  } else {
    printf("Of course it is a terminal!\nMake sure you are in a clean shell "
           "(bash --no-editing)\n");
  };

  if (-1 == tcgetattr(STDIN_FILENO, &tm)) {
    fatal_error(errno, "tcgetattr");
  };

  if (tm.c_lflag & ECHO) {
    tm.c_lflag = tm.c_lflag & ~ECHO;
    printf("Toggle off\n");
  } else {
    tm.c_lflag = tm.c_lflag | ECHO;
    printf("Toggle on\n");
  };

  if (-1 == tcsetattr(STDIN_FILENO, TCSANOW, &tm)) {
    fatal_error(errno, "tcsetattr");
  };

  return 0;
}
