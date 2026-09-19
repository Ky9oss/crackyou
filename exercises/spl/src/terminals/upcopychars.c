#include "common_hdrs.h"
#include <ctype.h>

int main(int argc, char *argv[])
{
  char buf;
  while(read(STDIN_FILENO, &buf, 1) != -1){
    buf = toupper(buf);
    if (write(STDOUT_FILENO, &buf, 1) == -1){
      fatal_error(errno, "write");
    };
  };

}
