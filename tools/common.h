#pragma once

#include <assert.h>
#include <err.h>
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
        err(1, "Error mmaping file");
    }

    return res;
}

void my_unmap(void *map, int fd, size_t size) {
    if (munmap(map, size) == -1) {
        close(fd);
        err(1, "Error unmaping file");
    }
}

int my_open(const char *path, int mode, int perms) {
    int fd = open(path, mode, perms);

    if (fd == -1) {
        err(1, "Could not open %s", path);
    }

    return fd;
}

void my_close(int fd) {
    if (close(fd) == -1) {
        err(1, "Error closing file");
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
