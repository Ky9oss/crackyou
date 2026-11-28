#define _GNU_SOURCE
#include "common_hdrs.h"
#include <dirent.h>
#include <errno.h>

// TODO: malloc instead of `level` and `final_count`
// [1, 1, 0, 0, 0]
int print_tree(int level, char *name, int final_count) {

  char *fprefix = "    ";
  char *prefix = "│   ";
  int i = 0;
  int count;
  count = level - final_count;
  while (i < level) {
    if (i < count) {
      printf("%s", prefix);
    } else {
      printf("%s", fprefix);
    }
    i++;
  }
  printf("├── %s\n", name);
  return 0;
}

int print_tree_end(int level, char *name, int final_count) {
  char *fprefix = "    ";
  char *prefix = "│   ";
  int i = 0;
  int count;
  count = level - final_count;
  // while (i < level) {
  //   i++;
  //   if (i > count) {
  //     printf("%s", prefix);
  //   } else {
  //     printf("%s", fprefix);
  //   }
  // }
  while (i < level) {
    if (i < count) {
      printf("%s", prefix);
    } else {
      printf("%s", fprefix);
    }
    i++;
  }
  printf("└── %s\n", name);
  return 0;
}

int reverse_alphasort(const struct dirent **a, const struct dirent **b) {
  return alphasort(b, a);
}
int print_dir(int level, char *path, int final_count) {
  int n;
  struct stat sb;
  struct dirent **namelist;
  char path_buf[1000];
  char *dot = ".";
  char *dotdot = "..";

  n = scandir(path, &namelist, NULL, reverse_alphasort);
  if (n == -1) {
    perror("scandir");
    exit(EXIT_FAILURE);
  }
  while (n > 0) {
    n--;
    if (strcmp(namelist[n]->d_name, dot) == 0 ||
        strcmp(namelist[n]->d_name, dotdot) == 0) {
      continue;
    }

    if (n == 0) {
      print_tree_end(level, namelist[n]->d_name, final_count);
    } else {
      print_tree(level, namelist[n]->d_name, final_count);
    }
    snprintf(path_buf, sizeof(path_buf), "%s/%s", path, namelist[n]->d_name);
    if (lstat(path_buf, &sb) != 0) {
      perror("lstat");
      exit(EXIT_FAILURE);
    }

    switch (sb.st_mode & S_IFMT) {
    case S_IFDIR:
      if (n == 0) {
        final_count++;
      }
      print_dir(level + 1, path_buf, final_count);
      break;
    default:
      break;
    }
    free(namelist[n]);
  }
  free(namelist);
  return 0;
}

//    struct stat {
// dev_t	    st_dev;	 /* ID of device containing file */
// ino_t	    st_ino;	 /* Inode number */
// mode_t	    st_mode;	 /* File type and mode */
// nlink_t    st_nlink;	 /* Number of hard links */
// uid_t	    st_uid;	 /* User ID of owner */
// gid_t	    st_gid;	 /* Group ID of owner */
// dev_t	    st_rdev;	 /* Device ID (if special file) */
// off_t	    st_size;	 /* Total size, in bytes */
// blksize_t  st_blksize;	 /* Block size for filesystem I/O */
// blkcnt_t   st_blocks;	 /* Number of 512 B blocks allocated */
int main(int argc, char *argv[]) {
  struct stat sb;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <path>\n", argv[0]);
    exit(EXIT_FAILURE);
  }
  if (lstat(argv[1], &sb) != 0) {
    perror("lstat");
    exit(EXIT_FAILURE);
  }
  switch (sb.st_mode & S_IFMT) {
  case S_IFDIR:
    printf("%s\n", argv[1]);
    print_dir(0, argv[1], 0);
    break;
  default:
    fprintf(stderr, "%s is not a directory path!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  exit(EXIT_SUCCESS);
}
