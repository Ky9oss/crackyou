#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  //   struct stat {
  //     dev_t st_dev;         /* ID of device containing file */
  //     ino_t st_ino;         /* Inode number */
  //     mode_t st_mode;       /* File type and mode */
  //     nlink_t st_nlink;     /* Number of hard links */
  //     uid_t st_uid;         /* User ID of owner */
  //     gid_t st_gid;         /* Group ID of owner */
  //     dev_t st_rdev;        /* Device ID (if special file) */
  //     off_t st_size;        /* Total size, in bytes */
  //     blksize_t st_blksize; /* Block size for filesystem I/O */
  //     blkcnt_t st_blocks;   /* Number of 512 B blocks allocated */
  //
  //     /* Since POSIX.1-2008, this structure supports nanosecond
  //        precision for the following timestamp fields.
  //        For the details before POSIX.1-2008, see HISTORY.  */
  //
  //     struct timespec st_atim; /* Time of last access */
  //     struct timespec st_mtim; /* Time of last modification */
  //     struct timespec st_ctim; /* Time of last status change */
  //
  // #define st_atime st_atim.tv_sec /* Backward compatibility */
  // #define st_mtime st_mtim.tv_sec
  // #define st_ctime st_ctim.tv_sec
  //   };

  struct unique_dirid {
    dev_t st_dev; /* ID of device containing file */
    ino_t st_ino; /* Inode number */
  };

  int errno;
  DIR *dirp;
  struct dirent *dot_entry;
  struct stat sb;

  if (lstat(".", &sb) == -1) {
    perror("stat dot");
    exit(EXIT_FAILURE);
  };
  struct unique_dirid dot_uid = {.st_dev = sb.st_dev,
                                 .st_ino = sb.st_ino};

  if (chdir("..") == -1) {
    perror("chdir dotdot");
    exit(EXIT_FAILURE);
  };

  if ((dirp = opendir(".")) == NULL) {
    perror("opendir dot");
    exit(EXIT_FAILURE);
  };

  errno = 0;
  while (true) {
    if ((dot_entry = readdir(dirp)) == NULL) {
      if (errno != 0) {
        perror("readdir");
        exit(EXIT_FAILURE);
      } else {
        printf("Readdir has done");
        exit(EXIT_SUCCESS);
      };
    } else {
      if (stat(dot_entry->d_name, &sb) == -1) {
        perror("stat");
        exit(EXIT_FAILURE);
      };
      // printf("filename: %s\n", dot_entry->d_name);
      struct unique_dirid current_uid = {.st_dev = sb.st_dev,
                                         .st_ino = sb.st_ino};
      if (current_uid.st_dev == dot_uid.st_dev && current_uid.st_ino == dot_uid.st_ino) {
        printf("Found last dir name: %s\n", dot_entry->d_name);
        // TODO:Record pwd in reverse order: dynamic scaling buffer and static buffer
        exit(EXIT_SUCCESS);
      };
    };
  };
  return 0;
}
