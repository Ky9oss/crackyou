#include "common_hdrs.h"
#include <fcntl.h>
#include <termios.h>

const char loginstr[] = "login: ";
const char passwdstr[] = "password: ";

int main(int argc, char *argv[]) {
  char login_buf[33];
  char passwd_buf[33];
  struct termios tm, tm_org;
  int n;

  if (-1 == write(STDOUT_FILENO, loginstr, sizeof(loginstr))) {
    fatal_error(errno, "write 1 failed");
  };

  memset(login_buf, 0, sizeof(login_buf));
  n = read(STDIN_FILENO, login_buf, sizeof(login_buf));
  if (n == -1) {
    fatal_error(errno, "read 1 failed");
  };
  if (login_buf[n - 1] == '\n') {
    login_buf[n - 1] = '\0';
  };
  if (-1 == tcflush(STDIN_FILENO, TCIFLUSH)){
    fatal_error(errno, "tcflush 1 failed");
  };

  if (-1 == write(STDOUT_FILENO, passwdstr, sizeof(passwdstr))) {
    fatal_error(errno, "write 2 failed");
  };

  if (-1 == tcgetattr(STDIN_FILENO, &tm)){
    fatal_error(errno, "tcgetattr");
  };

  tm_org = tm;
  tm.c_lflag &= ~ECHO;

  if (-1 == tcsetattr(STDIN_FILENO, TCSANOW, &tm)){
    fatal_error(errno, "tcsetattr");
  };

  memset(passwd_buf, 0, sizeof(passwd_buf));
  n = read(STDIN_FILENO, passwd_buf, sizeof(passwd_buf));
  if (n == -1) {
    fatal_error(errno, "read 2 failed");
  };
  if (passwd_buf[n - 1] == '\n') {
    passwd_buf[n - 1] = '\0';
  };

  if (-1 == tcflush(STDIN_FILENO, TCIFLUSH)){
    fatal_error(errno, "tcflush 1 failed");
  };

  if (-1 == tcsetattr(STDIN_FILENO, TCSANOW, &tm_org)){
    fatal_error(errno, "tcsetattr");
  };


  printf("\nGet Information: User: %s, Password: %s", login_buf, passwd_buf);
}
