#define _GNU_SOURCE
#include "common_hdrs.h"
#include <dirent.h>
#include <errno.h>

static int file_count = 0;
static int dir_count = 0;

int print_tree(char *name, int *level_hide, int count) {

  char *vprefix = "    ";
  char *prefix = "│   ";
  if (count != 0) {
    for (int i = 0; i < count; i++) {
      if (level_hide[i] == 1) {
        printf("%s", prefix);
      } else {
        printf("%s", vprefix);
      }
    }
  }
  printf("├── %s\n", name);
  return 0;
}

int print_tree_end(char *name, int *level_hide, int count) {
  char *vprefix = "    ";
  char *prefix = "│   ";
  if (count != 0) {
    for (int i = 0; i < count; i++) {
      if (level_hide[i] == 1) {
        printf("%s", prefix);
      } else {
        printf("%s", vprefix);
      }
    }
  }
  printf("└── %s\n", name);
  return 0;
}

int reverse_alphasort(const struct dirent **a, const struct dirent **b) {
  return alphasort(b, a);
}
int print_dir(char *path, int *level_hide, int count) {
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
      print_tree_end(namelist[n]->d_name, level_hide, count);
    } else {
      print_tree(namelist[n]->d_name, level_hide, count);
    }
    snprintf(path_buf, sizeof(path_buf), "%s/%s", path, namelist[n]->d_name);
    if (lstat(path_buf, &sb) != 0) {
      perror("lstat");
      exit(EXIT_FAILURE);
    }

    switch (sb.st_mode & S_IFMT) {
    case S_IFDIR:
      dir_count++;
      int *level_hide_copy = malloc((count + 1) * sizeof(int));
      memcpy(level_hide_copy, level_hide, count * sizeof(int));
      if (n == 0) {
        level_hide_copy[count] = 0;
      } else {
        level_hide_copy[count] = 1;
      }
      print_dir(path_buf, level_hide_copy, count + 1);
      break;
    default:
      file_count++;
      break;
    }
    free(namelist[n]);
  }
  free(namelist);
  free(level_hide);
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

  int *level_hide = malloc(0);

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
    dir_count++;
    print_dir(argv[1], level_hide, 0);
    break;
  default:
    fprintf(stderr, "%s is not a directory path!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  printf("\n%d directories, %d files", dir_count, file_count);
  exit(EXIT_SUCCESS);
}
