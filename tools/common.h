#pragma once

#define MORROWIND_DATA_FILES                                                   \
  "/home/mael/.steam/debian-installation/steamapps/common/Morrowind/Data "     \
  "Files"

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

void *my_mmap(int fd, size_t size) {
  void *res = mmap(0, size, PROT_READ, MAP_SHARED, fd, 0);

  if (res == MAP_FAILED) {
    close(fd);
    perror("Error mmaping the file");
    exit(1);
  }

  return res;
}

void my_unmap(void *map, int fd, size_t size) {
  if (munmap(map, size) == -1) {
    close(fd);
    perror("Error unmapping the file");
    exit(1);
  }
}

int my_open(const char *path, int mode, int perms) {
  int fd = open(path, mode, perms);

  if (fd == -1) {
    perror("Could not open file");
    exit(1);
  }

  return fd;
}

void my_close(int fd) {
  if (close(fd) == -1) {
    perror("Error closing file");
    exit(1);
  }
}

void my_write(int fd, const void *data, size_t len) {

  if (write(fd, data, len) == -1) {
    perror("Error writing output");
    my_close(fd);
    exit(1);
  }
}

size_t get_file_size(int fd) {

  struct stat file_info = {0};

  if (fstat(fd, &file_info) == -1) {
    perror("Error getting file size");
    exit(1);
  }

  if (file_info.st_size == 0) {
    perror("File is empty");
    exit(1);
  }

  return file_info.st_size;
}
