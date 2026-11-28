#include "common_hdrs.h"
#include <fcntl.h>
#include <termios.h>

const char loginstr[] = "login: ";
const char passwdstr[] = "password: ";

int main(int argc, char *argv[]) {
  int ttyfd;
  char login_buf[33];
  char passwd_buf[33];
  struct termios tm, tm_org;
  int n;

  /*
   *
   * HACK: How dose open("/dev/tty", ...) avoid redirecting from stdin/stdout ?
   * LEARN about process, ipc, pipes
   * MORE VULN:
   * https://www.openwall.com/lists/oss-security/2013/04/29/1
   * https://github.com/uutils/coreutils/issues/10021
   *
   * $ echo 123 | fake_login_stdin
   * login: tcflush 1 failed: Inappropriate ioctl for device
   *
   * $ echo 123 | fake_login
   * login: 456
   * password:
   * Get Information: User: 456, Password:
   *
   * */

  ttyfd = open("/dev/tty", O_RDWR);
  if (ttyfd == -1) {
    fatal_error(errno, "open failed");
  };

  if (-1 == write(ttyfd, loginstr, sizeof(loginstr))) {
    fatal_error(errno, "write 1 failed");
  };

  memset(login_buf, 0, sizeof(login_buf));
  n = read(ttyfd, login_buf, sizeof(login_buf));
  if (n == -1) {
    fatal_error(errno, "read 1 failed");
  };
  if (login_buf[n - 1] == '\n') {
    login_buf[n - 1] = '\0';
  };
  if (-1 == tcflush(ttyfd, TCIFLUSH)) {
    fatal_error(errno, "tcflush 1 failed");
  };

  if (-1 == write(ttyfd, passwdstr, sizeof(passwdstr))) {
    fatal_error(errno, "write 2 failed");
  };

  if (-1 == tcgetattr(ttyfd, &tm)) {
    fatal_error(errno, "tcgetattr");
  };

  tm_org = tm;
  tm.c_lflag &= ~ECHO;

  if (-1 == tcsetattr(ttyfd, TCSANOW, &tm)) {
    fatal_error(errno, "tcsetattr");
  };

  memset(passwd_buf, 0, sizeof(passwd_buf));
  n = read(ttyfd, passwd_buf, sizeof(passwd_buf));
  if (n == -1) {
    fatal_error(errno, "read 2 failed");
  };
  if (passwd_buf[n - 1] == '\n') {
    passwd_buf[n - 1] = '\0';
  };

  if (-1 == tcflush(ttyfd, TCIFLUSH)) {
    fatal_error(errno, "tcflush 1 failed");
  };

  if (-1 == tcsetattr(ttyfd, TCSANOW, &tm_org)) {
    fatal_error(errno, "tcsetattr");
  };

  printf("\nGet Information: User: %s, Password: %s", login_buf, passwd_buf);
}
